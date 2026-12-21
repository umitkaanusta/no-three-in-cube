// Orbit-level iterated local search for legal sets invariant under one cube symmetry g.
//
//   symils CASE MINSIZE seconds seed threads out
//
// CASE 1..6 as in a7/test_dense.py (central inversion, face half turn, middle mirror,
// edge half turn, diagonal mirror, third turn). Units are orbits of <g>. Moves:
// add free orbits; (1,2)-swaps (remove one orbit, add two); forced insertion of an
// orbit, removing orbits of points on overfull lines. Acceptance as ils.cpp (P^d).
// Every distinct set of size >= MINSIZE is printed and appended to out ('#' indices).
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <numeric>
#include <random>
#include <set>
#include <thread>
#include <vector>
using namespace std;
const int n = 7, C = 343;
int NL;
vector<vector<int>> cells, thru;
vector<vector<int>> orbits;  // usable orbits
vector<int> orbitOf;         // cell -> orbit index or -1
static double envd(const char* k, double d) { const char* v = getenv(k); return v ? atof(v) : d; }

void buildLines() {
    auto in = [&](int x, int y, int z) { return x >= 0 && y >= 0 && z >= 0 && x < n && y < n && z < n; };
    for (int dx = -3; dx <= 3; dx++) for (int dy = -3; dy <= 3; dy++) for (int dz = -3; dz <= 3; dz++) {
        if (make_tuple(dx, dy, dz) <= make_tuple(0, 0, 0)) continue;
        if (std::gcd(std::gcd(abs(dx), abs(dy)), abs(dz)) != 1) continue;
        for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) for (int z = 0; z < n; z++) {
            if (in(x - dx, y - dy, z - dz)) continue;
            vector<int> L;
            for (int a = x, b = y, c = z; in(a, b, c); a += dx, b += dy, c += dz) L.push_back(a * 49 + b * 7 + c);
            if (L.size() >= 3) cells.push_back(L);
        }
    }
    NL = cells.size(); thru.assign(C, {});
    for (int l = 0; l < NL; l++) for (int p : cells[l]) thru[p].push_back(l);
}
int applyG(const array<int, 3>& ord, const array<int, 3>& sg, int p) {
    int c[3] = {p / 49, p / 7 % 7, p % 7}, r[3];
    for (int i = 0; i < 3; i++) r[i] = sg[i] == 1 ? c[ord[i]] : n - 1 - c[ord[i]];
    return r[0] * 49 + r[1] * 7 + r[2];
}

atomic<bool> stopAll{false};
mutex outM; FILE* outF; set<vector<int>> found;
chrono::steady_clock::time_point t0; double limit;

struct St {
    mt19937 rng;
    vector<int> occ; vector<char> inO, keep; vector<int> tabu; vector<int> S;  // S: orbit ids
    int size = 0; long long it = 0;
    St(int s) : rng(s) { occ.assign(NL, 0); inO.assign(orbits.size(), 0); keep.assign(orbits.size(), 0); tabu.assign(orbits.size(), 0); }
    void addO(int o) { inO[o] = 1; S.push_back(o); size += orbits[o].size(); for (int p : orbits[o]) for (int l : thru[p]) occ[l]++; }
    void remO(int o) { inO[o] = 0; S.erase(find(S.begin(), S.end(), o)); size -= orbits[o].size(); for (int p : orbits[o]) for (int l : thru[p]) occ[l]--; }
    bool legalAround(int o) { for (int p : orbits[o]) for (int l : thru[p]) if (occ[l] > 2) return false; return true; }
    bool tryAdd(int o) { addO(o); if (legalAround(o)) return true; remO(o); return false; }
    bool okO(int o) { return !inO[o] && tabu[o] <= it; }
    void addFree() {
        vector<int> c; for (int o = 0; o < (int)orbits.size(); o++) if (okO(o)) c.push_back(o);
        shuffle(c.begin(), c.end(), rng);
        for (int o : c) tryAdd(o);
    }
    bool twoImprove() {
        vector<int> order(S); shuffle(order.begin(), order.end(), rng);
        for (int p : order) {
            if (keep[p]) continue;
            remO(p);
            vector<int> fr;
            for (int o = 0; o < (int)orbits.size(); o++) if (okO(o) && o != p && tryAdd(o)) { fr.push_back(o); remO(o); }
            int gain = 0; shuffle(fr.begin(), fr.end(), rng);
            vector<int> added;
            for (int o : fr) if (tryAdd(o)) { added.push_back(o); gain += orbits[o].size(); }
            if (gain > (int)orbits[p].size()) { tabu[p] = it + 1; return true; }
            for (int o : added) remO(o);
            addO(p);
        }
        return false;
    }
    void localSearch() { do addFree(); while (twoImprove()); }
    void force(int o, int ten) {
        addO(o);
        for (;;) {
            int bad = -1;
            for (int p : orbits[o]) for (int l : thru[p]) if (occ[l] > 2) { bad = l; break; }
            if (bad < 0) break;
            vector<int> c; for (int q : cells[bad]) { int u = orbitOf[q]; if (u >= 0 && inO[u] && u != o) c.push_back(u); }
            if (c.empty()) { remO(o); return; }  // orbit conflicts with itself
            int u = c[rng() % c.size()]; remO(u); tabu[u] = it + ten;
        }
    }
    void load(const vector<int>& s) { while (!S.empty()) remO(S.back()); for (int o : s) addO(o); }
};

void report(const St& s) {
    vector<int> pts; for (int o : s.S) for (int p : orbits[o]) pts.push_back(p);
    sort(pts.begin(), pts.end());
    lock_guard<mutex> g(outM);
    if (!found.insert(pts).second) return;
    printf("FOUND t=%.1f size=%zu\n", chrono::duration<double>(chrono::steady_clock::now() - t0).count(), pts.size()); fflush(stdout);
    fprintf(outF, "#"); for (int p : pts) fprintf(outF, " %d", p); fprintf(outF, "\n"); fflush(outF);
}

void worker(int seed, int minsize) {
    St s(seed);
    double P = envd("P", 0.01); int ten = envd("TABU", 8); long long restart = envd("RESTART", 20000);
    s.localSearch();
    vector<int> cur = s.S; int curSize = s.size, walkBest = s.size; long long lastImp = 0;
    while (!stopAll) {
        s.it++;
        if ((s.it & 63) == 0 && chrono::duration<double>(chrono::steady_clock::now() - t0).count() > limit) break;
        vector<int> c; for (int o = 0; o < (int)orbits.size(); o++) if (s.okO(o)) c.push_back(o);
        if (c.empty()) { s.load({}); s.localSearch(); cur = s.S; curSize = s.size; continue; }
        int o = c[s.rng() % c.size()];
        s.force(o, ten); s.keep[o] = 1; s.localSearch(); s.keep[o] = 0;
        if (s.size >= minsize) report(s);
        if (s.size > walkBest) walkBest = s.size, lastImp = s.it;
        if (s.size >= curSize) cur = s.S, curSize = s.size;
        else { double pr = 1; for (int d = 0; d < curSize - s.size; d++) pr *= P; if (s.rng() % 1000000 < pr * 1e6) cur = s.S, curSize = s.size; else s.load(cur); }
        if (s.it - lastImp > restart) { s.load({}); s.localSearch(); cur = s.S; curSize = s.size; walkBest = s.size; lastImp = s.it; }
    }
}

int main(int argc, char** argv) {
    if (argc < 7) { fprintf(stderr, "usage: symils CASE MINSIZE seconds seed threads out\n"); return 2; }
    int cs = atoi(argv[1]), minsize = atoi(argv[2]); limit = atof(argv[3]);
    int seed = atoi(argv[4]), T = atoi(argv[5]); outF = fopen(argv[6], "a");
    array<array<int, 3>, 6> ords = {{{0, 1, 2}, {0, 1, 2}, {0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}}};
    array<array<int, 3>, 6> sgs = {{{-1, -1, -1}, {-1, -1, 1}, {-1, 1, 1}, {-1, 1, 1}, {1, 1, 1}, {1, 1, 1}}};
    buildLines();
    orbitOf.assign(C, -1);
    vector<char> seen(C, 0);
    for (int p = 0; p < C; p++) if (!seen[p]) {
        vector<int> o; int q = p;
        do { o.push_back(q); seen[q] = 1; q = applyG(ords[cs - 1], sgs[cs - 1], q); } while (q != p);
        // usable unless three of its points are collinear
        bool ok = true;
        for (int l = 0; l < NL && ok; l++) { int k = 0; for (int v : cells[l]) k += count(o.begin(), o.end(), v); if (k > 2) ok = false; }
        if (ok) { for (int v : o) orbitOf[v] = orbits.size(); orbits.push_back(o); }
    }
    t0 = chrono::steady_clock::now();
    vector<thread> th; for (int i = 0; i < T; i++) th.emplace_back(worker, seed * 1000 + i, minsize);
    for (auto& t : th) t.join();
    printf("END case=%d orbits=%zu found=%zu\n", cs, orbits.size(), found.size());
}
