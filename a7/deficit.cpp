// Exact search for legal sets in the n^3 grid by x-slice profile.
//
//   deficit N D KMAX CATDIR THREADS
//
// Enumerates every deficit vector (d_0..d_{n-1}), d_h = 2n - |slice h|,
// with sum exactly D and at most KMAX zero entries (KMAX = the proven
// maximum number of full slices; pass n for no restriction). For each it
// searches for legal boards at every height with no collinear triple across
// slices. Every line lies in one x slice or meets each x slice at most
// once, so a complete assignment is a legal set of size 2n^2 - D, and an
// empty search proves none exists. Since subsets of legal sets are legal,
// "no set of size 2n^2 - D" bounds a(n) by 2n^2 - D - 1.
//
// CATDIR/b{n}-{j} holds all legal n x n boards with 2n-j points (16-byte
// masks, cell = row*n + col), written by near_full.cpp.
//
// SYM=1 (default): vectors up to reversal, and the board at one fixed
// height (the one with smallest catalogue) restricted to minimal
// representatives under the 8 square symmetries applied to all slices.
// SYM=0 counts every labelled solution (for controls).
// PRINT=1 prints each solution as a point file block.
#include <algorithm>
#include <atomic>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
using namespace std;
using M = __uint128_t;
static int n, D, KMAX, SYM, PRINT;
static map<int, vector<M>> cat;
static map<int, vector<vector<int>>> cells;
static atomic<long long> nodes{0}, solutions{0};
static mutex io;

static vector<int> cellsof(M m) {
    vector<int> c;
    for (int i = 0; i < n * n; i++) if ((m >> i) & 1) c.push_back(i);
    return c;
}
static M image(M m, int op) {
    M r = 0;
    for (int i = 0; i < n * n; i++) if ((m >> i) & 1) {
        int x = i / n, y = i % n;
        if (op & 1) x = n - 1 - x;
        if (op & 2) y = n - 1 - y;
        if (op & 4) swap(x, y);
        r |= M(1) << (x * n + y);
    }
    return r;
}
static M project(const vector<int>& P, int a, const vector<int>& Q, int b, int h) {
    M r = 0; int d = b - a;
    for (int p : P) for (int q : Q) {
        long x = (long)(p / n) * (b - h) + (long)(q / n) * (h - a);
        long y = (long)(p % n) * (b - h) + (long)(q % n) * (h - a);
        if (x % d || y % d) continue;
        x /= d; y /= d;
        if (x >= 0 && y >= 0 && x < n && y < n) r |= M(1) << (x * n + y);
    }
    return r;
}

struct Search {
    vector<int> j;        // deficit per height
    vector<int> placed;   // board index per height or -1
    vector<int> order;
    vector<M> banAt;
    long long local = 0, found = 0;

    void place(int h, int i) {
        const auto& P = cells[j[h]][i];
        for (int g : order) {
            const auto& Q = cells[j[g]][placed[g]];
            for (int t = 0; t < n; t++)
                if (placed[t] < 0 && t != h) banAt[t] |= project(P, h, Q, g, t);
        }
        placed[h] = i; order.push_back(h);
    }
    void dfs() {
        local++;
        if ((int)order.size() == n) {
            found++;
            if (PRINT) {
                lock_guard<mutex> g(io);
                printf("SOLUTION %d\n", n);
                for (int h = 0; h < n; h++)
                    for (int c : cells[j[h]][placed[h]]) printf("%d %d %d\n", h, c / n, c % n);
                puts("END");
                fflush(stdout);
            }
            return;
        }
        int bh = -1; size_t bc = SIZE_MAX;
        vector<int> best, fit;
        for (int h = 0; h < n; h++) if (placed[h] < 0) {
            fit.clear();
            const auto& C = cat[j[h]];
            M ban = banAt[h];
            for (int i = 0; i < (int)C.size(); i++) if (!(C[i] & ban)) {
                fit.push_back(i);
                if (fit.size() >= bc) break;
            }
            if (fit.size() < bc) { bc = fit.size(); bh = h; best.swap(fit); }
            if (bc == 0) return;
        }
        vector<M> saved = banAt;
        for (int i : best) {
            place(bh, i);
            dfs();
            banAt = saved; placed[bh] = -1; order.pop_back();
        }
    }
};

static void vectors(vector<int>& v, int h, int left, int zeros, vector<vector<int>>& out) {
    if (h == n) { if (!left) out.push_back(v); return; }
    for (int d = 0; d <= left; d++) {
        if (d == 0 && zeros == KMAX) continue;
        v[h] = d;
        vectors(v, h + 1, left - d, zeros + (d == 0), out);
    }
}

int main(int argc, char** argv) {
    if (argc != 6) {
        fprintf(stderr, "usage: deficit N D KMAX CATDIR THREADS\n");
        return 1;
    }
    n = atoi(argv[1]); D = atoi(argv[2]); KMAX = atoi(argv[3]);
    string dir = argv[4];
    int T = atoi(argv[5]);
    SYM = getenv("SYM") ? atoi(getenv("SYM")) : 1;
    PRINT = getenv("PRINT") ? atoi(getenv("PRINT")) : 0;
    vector<vector<int>> vs; vector<int> v(n);
    vectors(v, 0, D, 0, vs);
    if (SYM) {
        vector<vector<int>> keep;
        for (auto& x : vs) { auto r = x; reverse(r.begin(), r.end()); if (!(r < x)) keep.push_back(x); }
        vs.swap(keep);
    }
    for (auto& x : vs) for (int d : x) if (!cat.count(d)) {
        string f = dir + "/b" + to_string(n) + "-" + to_string(d);
        FILE* fp = fopen(f.c_str(), "rb");
        if (!fp) { fprintf(stderr, "missing catalogue %s\n", f.c_str()); return 1; }
        M m; auto& C = cat[d];
        while (fread(&m, 16, 1, fp) == 1) C.push_back(m);
        fclose(fp);
        for (M b : C) cells[d].push_back(cellsof(b));
    }
    fprintf(stderr, "n %d D %d KMAX %d: %zu deficit vectors, catalogues", n, D, KMAX, vs.size());
    for (auto& [d, C] : cat) fprintf(stderr, " j%d:%zu", d, C.size());
    fprintf(stderr, "\n");
    // Jobs: (vector, first board) with first board at the height whose
    // catalogue is smallest.
    struct Job { int v, h, i; };
    vector<Job> jobs;
    for (int k = 0; k < (int)vs.size(); k++) {
        int h0 = 0;
        for (int h = 1; h < n; h++) if (cat[vs[k][h]].size() < cat[vs[k][h0]].size()) h0 = h;
        const auto& C = cat[vs[k][h0]];
        for (int i = 0; i < (int)C.size(); i++) {
            if (SYM) {
                bool minimal = true;
                for (int op = 1; op < 8 && minimal; op++) if (image(C[i], op) < C[i]) minimal = false;
                if (!minimal) continue;
            }
            jobs.push_back({k, h0, i});
        }
    }
    atomic<size_t> next{0};
    vector<long long> perv(vs.size(), 0);
    mutex pm;
    vector<thread> th;
    for (int t = 0; t < T; t++)
        th.emplace_back([&] {
            for (size_t q; (q = next++) < jobs.size();) {
                Search S;
                S.j = vs[jobs[q].v];
                S.placed.assign(n, -1);
                S.banAt.assign(n, 0);
                S.place(jobs[q].h, jobs[q].i);
                S.dfs();
                nodes += S.local; solutions += S.found;
                if (S.found) { lock_guard<mutex> g(pm); perv[jobs[q].v] += S.found; }
            }
        });
    for (auto& x : th) x.join();
    for (size_t k = 0; k < vs.size(); k++) if (perv[k]) {
        fprintf(stderr, "vector");
        for (int d : vs[k]) fprintf(stderr, " %d", d);
        fprintf(stderr, ": %lld\n", perv[k]);
    }
    printf("n %d size %d (D %d, KMAX %d, SYM %d): %lld solutions, %lld nodes, %zu jobs\n", n,
           2 * n * n - D, D, KMAX, SYM, solutions.load(), nodes.load(), jobs.size());
}
