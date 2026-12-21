// Iterated local search in the space of LEGAL sets (no three collinear),
// in the style of Andrade-Resende-Werneck for maximum independent set,
// adapted to the 3-uniform "collinear triple" hypergraph.
//
//   ils n K seconds seed threads [out]
//
// A cell q outside S is blocked by every line through q holding two points of S.
// blk[q] counts those lines. Local search: add free cells; (1,2)-swaps remove one
// point p and add two cells whose only blocking lines pass through p and that are
// not collinear with any remaining point. Perturbation forces in a cell, removing
// one point from each of its blocking lines. Acceptance: worse by d with prob P^d.
// Env: P [0.25], PLATEAU [3] (1,1)-swaps tried per iteration, TABU [8],
//      ALL [0], INIT file, FORBID file, LOW [0.7] prob of forcing a low-blocked cell,
//      RESTART [0] iterations without walk improvement before a fresh start,
//      LOGMIN [K] report every distinct set of at least this size,
//      DATA prefix / DATARATE [0.05]: log forced-cell features and outcomes,
//      MODEL file / BETA [1]: choose forced cells by softmax(BETA * linear score),
//      NOVEL [0] prob of restarting on reaching an already-known class of size >= NOVELMIN [K-1];
//      KNOWN file: '#'-index lines to preload as known classes,
//      SYMG [0] case 1..6 (7: per-walk class from seed) / PSYM [0.5]: also force g(q).
#include <algorithm>
#include <atomic>
#include <chrono>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <numeric>
#include <random>
#include <set>
#include <thread>
#include <vector>
using namespace std;

int n, C, K, NL;
vector<vector<int>> cells, thru;
vector<int> pairLine;
vector<char> forbid;
int planeCap = 99;  // PLANECAP: every coordinate plane holds at most this many points
static double envd(const char* k, double d) { const char* v = getenv(k); return v ? atof(v) : d; }

void buildLines() {
    int r = (n - 1) / 2;
    auto in = [&](int x, int y, int z) { return x >= 0 && y >= 0 && z >= 0 && x < n && y < n && z < n; };
    for (int dx = -r; dx <= r; dx++) for (int dy = -r; dy <= r; dy++) for (int dz = -r; dz <= r; dz++) {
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
    FILE* f = fopen(path, "r"); if (!f) { perror(path); exit(1); }
    char buf[256]; vector<int> v; int nn = -1;
    while (fgets(buf, sizeof buf, f)) {
        if (buf[0] == '#') continue;
        int a, b, c, k = sscanf(buf, "%d %d %d", &a, &b, &c);
        if (k == 1 && nn < 0) nn = a; else if (k == 3) v.push_back(a * n * n + b * n + c);
    }
    fclose(f); return v;
}

int gimg[6][343];
void buildG() {
    int ords[6][3] = {{0, 1, 2}, {0, 1, 2}, {0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}};
    int sgs[6][3] = {{-1, -1, -1}, {-1, -1, 1}, {-1, 1, 1}, {-1, 1, 1}, {1, 1, 1}, {1, 1, 1}};
    for (int g = 0; g < 6; g++) for (int p = 0; p < C; p++) {
        int c[3] = {p / (n * n), p / n % n, p % n}, r[3];
        for (int i = 0; i < 3; i++) r[i] = sgs[g][i] == 1 ? c[ords[g][i]] : n - 1 - c[ords[g][i]];
        gimg[g][p] = r[0] * n * n + r[1] * n + r[2];
    }
}
int sym48[48][343];
void buildSym48() {
    int perms[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}}, k = 0;
    for (auto& pr : perms) for (int sg = 0; sg < 8; sg++, k++) for (int p = 0; p < C; p++) {
        int c[3] = {p / (n * n), p / n % n, p % n}, r[3];
        for (int i = 0; i < 3; i++) r[i] = (sg >> i & 1) ? n - 1 - c[pr[i]] : c[pr[i]];
        sym48[k][p] = r[0] * n * n + r[1] * n + r[2];
    }
}
vector<int> canonical(const vector<int>& S) {
    vector<int> best, t;
    for (int g = 0; g < 48; g++) {
        t.clear(); for (int p : S) t.push_back(sym48[g][p]);
        sort(t.begin(), t.end());
        if (best.empty() || t < best) best = t;
    }
    return best;
}
mutex knownM; set<vector<int>> known; atomic<long long> novelHits{0}, revisits{0};
vector<vector<int>> inits;  // INITS file: '#'-index lines; each restart loads one at random
atomic<bool> stopAll{false};
atomic<long long> totalIter{0};
mutex outM; FILE* outF = nullptr; set<vector<int>> found;
chrono::steady_clock::time_point t0; double limit;
int globalBest = 0;

struct St {
    mt19937 rng;
    vector<int> occ, blk, pos, tabu, psize;
    vector<long long> lastOut, freq;
    vector<long long> blkSum;
    vector<char> in, keep;
    vector<int> S;
    long long it = 0;
    St(int seed) : rng(seed) { psize.assign(3 * n, 0); lastOut.assign(C, -100000); freq.assign(C, 0); occ.assign(NL, 0); blk.assign(C, 0); blkSum.assign(C, 0); pos.assign(C, -1); tabu.assign(C, 0); in.assign(C, 0); keep.assign(C, 0); }
    void add(int u) {
        psize[u / (n * n)]++; psize[n + u / n % n]++; psize[2 * n + u % n]++; freq[u]++;
        in[u] = 1; pos[u] = S.size(); S.push_back(u);
        for (int l : thru[u]) if (occ[l]++ == 1) for (int v : cells[l]) blk[v]++, blkSum[v] += l;
    }
    void rem(int u) {
        psize[u / (n * n)]--; psize[n + u / n % n]--; psize[2 * n + u % n]--; lastOut[u] = it;
        in[u] = 0; int i = pos[u]; S[i] = S.back(); pos[S[i]] = i; S.pop_back(); pos[u] = -1;
        for (int l : thru[u]) if (occ[l]-- == 2) for (int v : cells[l]) blk[v]--, blkSum[v] -= l;
    }
    bool ok(int q) const { return !in[q] && !forbid[q] && tabu[q] <= it; }
    int pl(int q, int a) const { return a == 0 ? q / (n * n) : a == 1 ? n + q / n % n : 2 * n + q % n; }
    // room for q (and optionally q2) after removing p (-1: none)
    bool room(int q, int p = -1, int q2 = -1) const {
        if (planeCap >= 99) return true;
        for (int a = 0; a < 3; a++) {
            int P = pl(q, a), c = psize[P] + 1 - (p >= 0 && pl(p, a) == P) + (q2 >= 0 && pl(q2, a) == P);
            if (c > planeCap) return false;
        }
        return true;
    }
    void addFree() {
        vector<int> fr;
        for (int q = 0; q < C; q++) if (ok(q) && blk[q] == 0) fr.push_back(q);
        shuffle(fr.begin(), fr.end(), rng);
        for (int q : fr) if (blk[q] == 0 && !in[q] && room(q)) add(q);
    }
    // points of S on line l (occ==2)
    void pairOn(int l, int& a, int& b) { a = b = -1; for (int v : cells[l]) if (in[v]) { if (a < 0) a = v; else b = v; } }
    bool twoImprove() {
        vector<vector<int>> cand(C);
        for (int q = 0; q < C; q++) if (ok(q) && blk[q] == 1) {
            int a, b; pairOn((int)blkSum[q], a, b);
            if (!keep[a]) cand[a].push_back(q);
            if (!keep[b]) cand[b].push_back(q);
        }
        vector<int> order(S);
        shuffle(order.begin(), order.end(), rng);
        for (int p : order) {
            auto& c = cand[p];
            if (c.size() < 2) continue;
            shuffle(c.begin(), c.end(), rng);
            for (size_t i = 0; i < c.size(); i++) for (size_t j = i + 1; j < c.size(); j++) {
                int q1 = c[i], q2 = c[j], l = pairLine[q1 * C + q2];
                // after removing p, line(q1,q2) must hold no point of S
                if (l >= 0 && occ[l] - (in[p] && pairLine[p * C + q1] == l ? 1 : 0) > 0) continue;
                if (!room(q1, p) || !room(q2, p, q1)) continue;
                rem(p); tabu[p] = it + 1; add(q1); add(q2);
                return true;
            }
        }
        return false;
    }
    void plateau(int tries) {
        for (int t = 0; t < tries; t++) {
            vector<int> c;
            for (int q = 0; q < C; q++) if (ok(q) && blk[q] == 1) c.push_back(q);
            if (c.empty()) return;
            int q = c[rng() % c.size()], a, b; pairOn((int)blkSum[q], a, b);
            int p = (rng() & 1) ? a : b;
            if (keep[p]) p = p == a ? b : a;
            if (keep[p]) continue;
            if (!room(q, p)) continue;
            rem(p); tabu[p] = it + 2; add(q);
            addFree();
        }
    }
    void localSearch() { do addFree(); while (twoImprove()); }
    void force(int q, int tenure) {
        for (int l : thru[q]) if (occ[l] == 2) {
            int a, b; pairOn(l, a, b);
            int p = (rng() & 1) ? a : b;
            rem(p); tabu[p] = it + tenure;
        }
        if (planeCap < 99) for (int a = 0; a < 3; a++) {  // make room in full planes
            int P = pl(q, a);
            while (psize[P] >= planeCap) {
                vector<int> c; for (int v : S) if (pl(v, a) == P && !keep[v]) c.push_back(v);
                if (c.empty()) break;
                int v = c[rng() % c.size()]; rem(v); tabu[v] = it + tenure;
            }
        }
        add(q);
    }
    static constexpr int F = 12;
    void features(int q, int deficit, float* f) {
        int x = q / (n * n), y = q / n % n, z = q % n, c = n / 2;
        int a = psize[x], b = psize[n + y], d = psize[2 * n + z];
        if (a > b) swap(a, b); if (b > d) swap(b, d); if (a > b) swap(a, b);
        int near = 0;
        for (int dx = -1; dx <= 1; dx++) for (int dy = -1; dy <= 1; dy++) for (int dz = -1; dz <= 1; dz++) {
            int X = x + dx, Y = y + dy, Z = z + dz;
            if (X >= 0 && Y >= 0 && Z >= 0 && X < n && Y < n && Z < n) near += in[X * n * n + Y * n + Z];
        }
        f[0] = blk[q]; f[1] = a; f[2] = b; f[3] = d;
        f[4] = (x & 1) + (y & 1) + (z & 1);
        f[5] = max(abs(x - c), max(abs(y - c), abs(z - c)));
        f[6] = (x == 0 || x == n - 1) + (y == 0 || y == n - 1) + (z == 0 || z == n - 1);
        f[7] = near;
        f[8] = min<long long>(it - lastOut[q], 1000);
        f[9] = (double)freq[q] / (1 + it);
        f[10] = deficit;
        f[11] = (int)S.size();
    }
    void load(const vector<int>& s) { while (!S.empty()) rem(S.back()); for (int p : s) add(p); }
};

void report(const vector<int>& S0, long long it) {
    vector<int> s = S0; sort(s.begin(), s.end());
    lock_guard<mutex> g(outM);
    if (found.count(s)) return;
    found.insert(s);
    double t = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("FOUND t=%.3f iter=%lld size=%zu:", t, it, s.size());
    for (int p : s) printf(" %d", p);
    printf("\n"); fflush(stdout);
    if (outF) { fprintf(outF, "#"); for (int p : s) fprintf(outF, " %d", p); fprintf(outF, "\n"); fflush(outF); }
}

void worker(int seed, const vector<int>* init, int* bestOut) {
    St s(seed);
    double P = envd("P", 0.25), low = envd("LOW", 0.7);
    int plat = envd("PLATEAU", 3), tenure = envd("TABU", 8);
    bool all = envd("ALL", 0);
    FILE* data = nullptr; double dataRate = envd("DATARATE", 0.05);
    if (getenv("DATA")) { char nm[512]; snprintf(nm, sizeof nm, "%s.%d", getenv("DATA"), seed); data = fopen(nm, "w"); }
    vector<float> wts; double beta = envd("BETA", 1.0);
    if (getenv("MODEL")) { FILE* mf = fopen(getenv("MODEL"), "r"); float v; while (fscanf(mf, "%f", &v) == 1) wts.push_back(v); fclose(mf); }
    float feat[St::F], logged[St::F]; bool logNow = false;
    // SYMG=1..6 (case representative; 7 = random involution class 1-5 per walk), PSYM prob.
    int symCase = envd("SYMG", 0); double psym = envd("PSYM", 0.5);
    int walkG = symCase == 7 ? 1 + (int)(seed % 1000) % 5 : symCase - 1;  // 7: cases 2..6 by thread
    long long restart = envd("RESTART", 0), lastImp = 0;
    int logmin = envd("LOGMIN", K);
    double novel = envd("NOVEL", 0); int novelMin = envd("NOVELMIN", K - 1);
    if (!inits.empty()) s.load(inits[s.rng() % inits.size()]);
    else if (init && !init->empty()) s.load(*init);
    s.localSearch();
    vector<int> cur = s.S, best = s.S;
    int walkBest = s.S.size();
    while (!stopAll) {
        s.it++;
        if ((s.it & 255) == 0) {
            totalIter += 256;
            if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > limit) break;
        }
        // perturb: k forced cells, k = 1 + geometric(1/2)
        int k = 1; while (k < 6 && s.rng() % 2 == 0 && s.rng() % 4 == 0) k++;
        vector<int> forced;
        for (int i = 0; i < k; i++) {
            vector<int> c;
            bool wantLow = (s.rng() % 1000) < low * 1000;
            for (int q = 0; q < C; q++) if (s.ok(q) && (!wantLow || s.blk[q] <= 2)) c.push_back(q);
            if (c.empty()) for (int q = 0; q < C; q++) if (s.ok(q)) c.push_back(q);
            int q;
            if (!wts.empty()) {
                // model-guided choice among all admissible cells: softmax(beta * w.f)
                c.clear(); for (int r = 0; r < C; r++) if (s.ok(r)) c.push_back(r);
                vector<double> sc(c.size()); double mx = -1e300;
                for (size_t r = 0; r < c.size(); r++) {
                    s.features(c[r], (int)best.size() - (int)s.S.size(), feat);
                    double v = wts[0]; for (int j = 0; j < St::F; j++) v += wts[1 + j] * feat[j];
                    sc[r] = beta * v; mx = max(mx, sc[r]);
                }
                double tot = 0; for (auto& v : sc) tot += (v = exp(v - mx));
                double u = (s.rng() / (double)s.rng.max()) * tot; size_t r = 0;
                while (r + 1 < c.size() && (u -= sc[r]) > 0) r++;
                q = c[r];
            } else q = c[s.rng() % c.size()];
            if (data && k == 1 && (s.rng() % 1000000) < dataRate * 1e6) { s.features(q, (int)best.size() - (int)s.S.size(), logged); logNow = true; }
            s.force(q, tenure); s.keep[q] = 1; forced.push_back(q);
            if (symCase && (s.rng() % 1000000) < psym * 1e6) {
                int gq = gimg[walkG][q];
                if (gq != q && s.ok(gq)) { s.force(gq, tenure); s.keep[gq] = 1; forced.push_back(gq); }
            }
        }
        s.localSearch();
        s.plateau(plat);
        s.localSearch();
        for (int q : forced) s.keep[q] = 0;
        int ns = s.S.size(), cs = cur.size();
        if (restart && s.it - lastImp > restart) {
            if (!inits.empty()) s.load(inits[s.rng() % inits.size()]); else
            s.load(init ? *init : vector<int>{}); s.localSearch(); cur = s.S; lastImp = s.it;
            if (getenv("VERBOSE")) fprintf(stderr, "restart walkbest=%d\n", walkBest);
            walkBest = 0; continue;
        }
        if (ns > walkBest) { walkBest = ns; lastImp = s.it; }
        if (ns >= logmin) report(s.S, s.it);
        if (novel && ns >= novelMin) {
            vector<int> cf = canonical(s.S); bool fresh;
            { lock_guard<mutex> g(knownM); fresh = known.insert(cf).second; }
            if (fresh) novelHits++;
            else {
                revisits++;
                if ((s.rng() % 1000000) < novel * 1e6) {  // known basin: restart elsewhere
                    if (!inits.empty()) s.load(inits[s.rng() % inits.size()]); else
                    s.load(init ? *init : vector<int>{}); s.localSearch(); cur = s.S; lastImp = s.it; walkBest = 0; continue;
                }
            }
        }
        if (ns > (int)best.size()) best = s.S;
        if (ns >= K && !all) { stopAll = true; break; }
        if (logNow) {
            logNow = false;
            for (int j = 0; j < St::F; j++) fprintf(data, "%g ", logged[j]);
            fprintf(data, "%d %lld\n", ns - cs, s.it);
        }
        if (ns >= cs) cur = s.S;
        else {
            double pr = 1; for (int d = 0; d < cs - ns; d++) pr *= P;
            if ((s.rng() % 1000000) < pr * 1e6) cur = s.S; else s.load(cur);
        }
    }
    if (data) fclose(data);
    *bestOut = best.size();
}

int main(int argc, char** argv) {
    if (argc < 6) { fprintf(stderr, "usage: ils n K seconds seed threads [out]\n"); return 2; }
    n = atoi(argv[1]); K = atoi(argv[2]); limit = atof(argv[3]);
    int seed = atoi(argv[4]), T = atoi(argv[5]);
    if (argc > 6) outF = fopen(argv[6], "a");
    if (getenv("PLANECAP")) planeCap = atoi(getenv("PLANECAP"));
    C = n * n * n; buildLines(); forbid.assign(C, 0); if (C <= 343) buildG(), buildSym48();
    if (getenv("INITS")) {
        FILE* f = fopen(getenv("INITS"), "r"); char buf[8192];
        while (f && fgets(buf, sizeof buf, f)) {
            if (buf[0] != '#') continue;
            vector<int> v; char* t = strtok(buf + 1, " \n");
            for (; t; t = strtok(nullptr, " \n")) v.push_back(atoi(t));
            if (!v.empty()) inits.push_back(v);
        }
        if (f) fclose(f);
        fprintf(stderr, "loaded %zu seed sets\n", inits.size());
    }
    if (getenv("KNOWN")) {  // '#' index lines or archive7 lines (size ov src xyz...)
        FILE* kf = fopen(getenv("KNOWN"), "r"); char buf[8192];
        while (kf && fgets(buf, sizeof buf, kf)) {
            vector<int> v; char* t = strtok(buf, " \n");
            int field = 0; bool arch = false;
            for (; t; t = strtok(nullptr, " \n"), field++) {
                if (field == 0 && t[0] == '#') continue;
                if (field == 2 && !isdigit(t[0])) { arch = true; v.clear(); continue; }
                if (arch && field < 3) continue;
                if (arch && strlen(t) == 3) v.push_back((t[0] - '0') * n * n + (t[1] - '0') * n + (t[2] - '0'));
                else if (!arch && field > 0 && isdigit(t[0])) v.push_back(atoi(t));
            }
            if (!v.empty()) known.insert(canonical(v));
        }
        if (kf) fclose(kf);
    }
    if (getenv("FORBID")) for (int p : readSet(getenv("FORBID"))) forbid[p] = 1;
    vector<int> init; if (getenv("INIT")) init = readSet(getenv("INIT"));
    t0 = chrono::steady_clock::now();
    vector<thread> th; vector<int> best(T, 0);
    for (int i = 0; i < T; i++) th.emplace_back(worker, seed * 1000 + i, &init, &best[i]);
    for (auto& t : th) t.join();
    double el = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("END n=%d K=%d time=%.2f iters=%lld best=%d found=%zu novel=%lld revisits=%lld\n", n, K, el, (long long)totalIter, *max_element(best.begin(), best.end()), found.size(), (long long)novelHits, (long long)revisits);
    return found.empty() ? 1 : 0;
}
