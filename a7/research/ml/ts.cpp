// Fixed-cardinality penalty tabu search for no-three-in-line in the n^3 grid.
//
//   ts n K seconds seed threads [out]
//
// Environment knobs (defaults in brackets):
//   TMIN [3] TMAX [12]   base tenure range; widened adaptively under stagnation
//   BUMP [1]             weight increase of violated lines at local minima
//   DECAY [2000]         every DECAY steps, w <- 1 + (w-1)/2
//   STALL [20000]        steps without walk-best improvement before a kick
//   KICK [6]             points replaced in a kick (random in [KICK/2, KICK])
//   ELITE [32]           archive size (distinct sets, lowest violation first)
//   NOISE [0.02]         probability of a random (non-greedy) swap on a violated line
//   INIT file            start every walk from this set (point file, verify.py format)
//   FORBID file          cells never used (same format, first line n)
//   ALL [0]              1: keep searching after success, write every new legal set
// Exit 0 and print "FOUND" lines when a legal K-set is found. Output sets are
// point indices x*n*n+y*n+z; the caller checks them with verify.py.
#include <algorithm>
#include <atomic>
#include <chrono>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <numeric>
#include <random>
#include <set>
#include <thread>
#include <vector>
using namespace std;

int n, C, K, NL;
vector<vector<int>> cells, thru;
vector<int> pairLine;  // C*C, line through both or -1
vector<char> forbid;

static double envd(const char* k, double d) { const char* v = getenv(k); return v ? atof(v) : d; }

void buildLines() {
    int r = (n - 1) / 2;
    auto in = [&](int x, int y, int z) { return x >= 0 && y >= 0 && z >= 0 && x < n && y < n && z < n; };
    for (int dx = -r; dx <= r; dx++) for (int dy = -r; dy <= r; dy++) for (int dz = -r; dz <= r; dz++) {
        // canonical: first nonzero component positive
        if (make_tuple(dx, dy, dz) <= make_tuple(0, 0, 0)) continue;
        if (std::gcd(std::gcd(abs(dx), abs(dy)), abs(dz)) != 1) continue;
        for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) for (int z = 0; z < n; z++) {
            if (in(x - dx, y - dy, z - dz)) continue;
            vector<int> L;
            for (int a = x, b = y, c = z; in(a, b, c); a += dx, b += dy, c += dz) L.push_back(a * n * n + b * n + c);
            if (L.size() >= 3) cells.push_back(L);
        }
    }
    NL = cells.size();
    thru.assign(C, {});
    pairLine.assign(C * C, -1);
    for (int l = 0; l < NL; l++) {
        for (int p : cells[l]) thru[p].push_back(l);
        for (int p : cells[l]) for (int q : cells[l]) if (p != q) pairLine[p * C + q] = l;
    }
}

vector<int> readSet(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) { perror(path); exit(1); }
    char buf[256]; vector<int> v; int nn = -1;
    while (fgets(buf, sizeof buf, f)) {
        if (buf[0] == '#') continue;
        int a, b, c, k = sscanf(buf, "%d %d %d", &a, &b, &c);
        if (k == 1 && nn < 0) nn = a;
        else if (k == 3) v.push_back(a * n * n + b * n + c);
    }
    fclose(f);
    return v;
}

struct Elite {
    mutex m;
    vector<pair<int, vector<int>>> sets;  // (violations, sorted points)
    size_t cap;
    void offer(int v, vector<int> s) {
        sort(s.begin(), s.end());
        lock_guard<mutex> g(m);
        for (auto& e : sets) if (e.second == s) return;
        if (sets.size() >= cap && v >= sets.back().first) return;
        sets.push_back({v, s});
        sort(sets.begin(), sets.end(), [](auto& a, auto& b) { return a.first < b.first; });
        if (sets.size() > cap) sets.pop_back();
    }
    bool pick(mt19937& rng, vector<int>& out) {
        lock_guard<mutex> g(m);
        if (sets.empty()) return false;
        // bias to the best: geometric over rank
        size_t i = 0;
        while (i + 1 < sets.size() && rng() % 3 == 0) i++;
        out = sets[i].second;
        return true;
    }
};

atomic<bool> stopAll{false};
atomic<long long> totalSteps{0};
mutex outM;
FILE* outF = nullptr;
set<vector<int>> found;
chrono::steady_clock::time_point t0;
double limit;

struct Walk {
    mt19937 rng;
    vector<int> occ, w, addC, remC, addV, remV, tabuUntil, pos;
    vector<char> in;
    vector<int> S;
    long long E = 0; int V = 0;
    Walk(int seed) : rng(seed) {
        occ.assign(NL, 0); w.assign(NL, 1);
        addC.assign(C, 0); remC.assign(C, 0); addV.assign(C, 0); remV.assign(C, 0);
        tabuUntil.assign(C, 0); in.assign(C, 0); pos.assign(C, -1);
    }
    void change(int u, int d) {
        in[u] = d > 0;
        if (d > 0) { pos[u] = S.size(); S.push_back(u); }
        else { int i = pos[u]; S[i] = S.back(); pos[S[i]] = i; S.pop_back(); pos[u] = -1; }
        for (int l : thru[u]) {
            int o = occ[l], o2 = o + d;
            occ[l] = o2;
            // addC: w if occ>=2 ; remC: w if occ>=3
            if ((o >= 2) != (o2 >= 2)) { int s = o2 >= 2 ? 1 : -1; for (int v : cells[l]) addC[v] += s * w[l], addV[v] += s; }
            if ((o >= 3) != (o2 >= 3)) { int s = o2 >= 3 ? 1 : -1; for (int v : cells[l]) remC[v] += s * w[l], remV[v] += s; }
            E += (long long)w[l] * (max(0, o2 - 2) - max(0, o - 2));
            V += max(0, o2 - 2) - max(0, o - 2);
        }
    }
    void reweight(int l, int nw) {
        int dw = nw - w[l];
        if (!dw) return;
        if (occ[l] >= 2) for (int v : cells[l]) addC[v] += dw;
        if (occ[l] >= 3) for (int v : cells[l]) remC[v] += dw;
        E += (long long)dw * max(0, occ[l] - 2);
        w[l] = nw;
    }
    void resetWeights() { for (int l = 0; l < NL; l++) reweight(l, 1); }
    void load(const vector<int>& s) {
        while (!S.empty()) change(S.back(), -1);
        for (int p : s) change(p, 1);
    }
    void randomFill() {
        vector<int> free;
        for (int p = 0; p < C; p++) if (!in[p] && !forbid[p]) free.push_back(p);
        shuffle(free.begin(), free.end(), rng);
        for (int i = 0; (int)S.size() < K; i++) change(free[i], 1);
    }
    void kick(int r) {
        for (int i = 0; i < r && !S.empty(); i++) change(S[rng() % S.size()], -1);
        // refill greedily by lowest addV with random ties
        while ((int)S.size() < K) {
            int best = 1 << 30, pick = -1, ties = 0;
            for (int q = 0; q < C; q++) if (!in[q] && !forbid[q]) {
                int c = addV[q] * 4 + (int)(rng() % 3);
                if (c < best) best = c, pick = q, ties = 1;
            }
            change(pick, 1);
        }
    }
    void report(long long step) {
        vector<int> s = S; sort(s.begin(), s.end());
        lock_guard<mutex> g(outM);
        if (found.count(s)) return;
        found.insert(s);
        double t = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        printf("FOUND t=%.3f step=%lld size=%d:", t, step, K);
        for (int p : s) printf(" %d", p);
        printf("\n"); fflush(stdout);
        if (outF) { fprintf(outF, "#"); for (int p : s) fprintf(outF, " %d", p); fprintf(outF, "\n"); fflush(outF); }
    }
};

void worker(int id, int seed, Elite* elite, const vector<int>* init, int* bestOut) {
    Walk W(seed);
    int tmin = envd("TMIN", 3), tmax = envd("TMAX", 12), bump = envd("BUMP", 1);
    int decay = envd("DECAY", 2000), stall = envd("STALL", 20000), kickN = envd("KICK", 6);
    double noise = envd("NOISE", 0.02);
    bool all = envd("ALL", 0);
    if (init && !init->empty()) { W.load(*init); if ((int)W.S.size() > K) { while ((int)W.S.size() > K) W.change(W.S[W.rng() % W.S.size()], -1); } }
    W.randomFill();
    int walkBest = W.V, globalBest = W.V; long long lastImp = 0;
    int extra = 0;  // adaptive tenure widening
    vector<int> cand;
    long long step = 0;
    while (!stopAll) {
        if ((step & 1023) == 0) {
            totalSteps += 1024;
            if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > limit) break;
        }
        step++;
        if (W.V == 0) {
            W.report(step);
            if (!all) { stopAll = true; break; }
            // continue: kick away
            elite->offer(0, W.S);
            W.kick(kickN); W.resetWeights(); walkBest = W.V; lastImp = step; continue;
        }
        cand.clear();
        for (int p : W.S) if (W.remV[p] > 0) cand.push_back(p);
        int bp = -1, bq = -1; long long bd = LLONG_MAX; int ties = 0;
        if (W.rng() % 1000000 < noise * 1e6) {
            bp = cand[W.rng() % cand.size()];
            for (int q = 0; q < C; q++) if (!W.in[q] && !forbid[q] && W.tabuUntil[q] <= step) {
                int l = pairLine[bp * C + q];
                long long d = W.addC[q] - W.remC[bp] - (l >= 0 && W.occ[l] == 2 ? W.w[l] : 0);
                if (d < bd) bd = d, bq = q, ties = 1; else if (d == bd && W.rng() % ++ties == 0) bq = q;
            }
        } else {
            for (int p : cand) {
                bool ptabu = W.tabuUntil[p] > step;
                for (int q = 0; q < C; q++) if (!W.in[q] && !forbid[q]) {
                    int l = pairLine[p * C + q];
                    bool sh = l >= 0;
                    long long d = W.addC[q] - W.remC[p] - (sh && W.occ[l] == 2 ? W.w[l] : 0);
                    if (d > bd) continue;
                    bool tabu = ptabu || W.tabuUntil[q] > step;
                    if (tabu) {
                        // aspiration: the true violation count after the move beats the walk best
                        int dv = W.addV[q] - W.remV[p] - (sh && W.occ[l] == 2 ? 1 : 0);
                        if (W.V + dv >= walkBest) continue;
                    }
                    if (d < bd) bd = d, bp = p, bq = q, ties = 1;
                    else if (W.rng() % ++ties == 0) bp = p, bq = q;
                }
            }
        }
        if (bp < 0) { W.kick(kickN); continue; }
        W.change(bp, -1); W.change(bq, 1);
        int ten = tmin + W.rng() % (tmax - tmin + 1 + extra);
        W.tabuUntil[bp] = step + ten;            // do not re-add p soon
        W.tabuUntil[bq] = step + ten / 2;        // do not drop q immediately
        if (bd >= 0) {  // local minimum of weighted energy: breakout
            for (int p : W.S) if (W.remV[p] > 0) for (int l : thru[p]) if (W.occ[l] >= 3) W.reweight(l, W.w[l] + bump);
        }
        if (decay && step % decay == 0) for (int l = 0; l < NL; l++) if (W.w[l] > 1) W.reweight(l, 1 + (W.w[l] - 1) / 2);
        if (W.V < walkBest) { walkBest = W.V; lastImp = step; extra = 0; elite->offer(W.V, W.S); if (W.V < globalBest) globalBest = W.V; }
        else if (step - lastImp > stall / 4) extra = min(extra + 1, 30);
        if (step - lastImp > stall) {
            vector<int> s;
            if (W.rng() % 4 && elite->pick(W.rng, s)) W.load(s);
            int r = kickN / 2 + W.rng() % (kickN - kickN / 2 + 1);
            W.kick(r); W.resetWeights();
            walkBest = W.V; lastImp = step; extra = 0;
        }
    }
    *bestOut = globalBest;
}

int main(int argc, char** argv) {
    if (argc < 6) { fprintf(stderr, "usage: ts n K seconds seed threads [out]\n"); return 2; }
    n = atoi(argv[1]); K = atoi(argv[2]); limit = atof(argv[3]);
    int seed = atoi(argv[4]), T = atoi(argv[5]);
    if (argc > 6) outF = fopen(argv[6], "a");
    C = n * n * n;
    buildLines();
    forbid.assign(C, 0);
    if (getenv("FORBID")) for (int p : readSet(getenv("FORBID"))) forbid[p] = 1;
    vector<int> init;
    if (getenv("INIT")) init = readSet(getenv("INIT"));
    Elite elite; elite.cap = envd("ELITE", 32);
    t0 = chrono::steady_clock::now();
    vector<thread> th; vector<int> best(T, 1 << 30);
    for (int i = 0; i < T; i++) th.emplace_back(worker, i, seed * 1000 + i, &elite, &init, &best[i]);
    for (auto& t : th) t.join();
    double el = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    int b = *min_element(best.begin(), best.end());
    printf("END n=%d K=%d lines=%d time=%.2f steps=%lld best=%d found=%zu\n", n, K, NL, el, (long long)totalSteps, b, found.size());
    return found.empty() ? 1 : 0;
}
