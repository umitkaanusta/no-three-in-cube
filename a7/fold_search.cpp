// Fold search: sets S in {0..n-1}^3 with no three collinear, organised by the
// orbits of one order-two cube symmetry g.
//
// Each two-cell orbit {a,b} (a<b, canonical endpoints) is empty, double (both
// cells in S) or singleton (exactly one cell in S).  Fixed cells are empty or
// selected.  Core = selected fixed cells and both cells of doubles.  A
// singleton orbit o carries a Boolean b_o: b_o = 0 selects a, b_o = 1 selects b.
//
// On a line L with k core points and m singleton sites, legality of S and of
// gS on L is exactly
//      k + sel <= 2   and   k + (m - sel) <= 2,
// where sel counts selected sites.  (gS on L picks the unselected site of
// every singleton.)  If both cells of one orbit lie on L they contribute one
// selected and one unselected site whatever b_o is, which the rule handles.
// Special cases: k=1,m=2 -> XOR; k=0,m=3 -> NAE; k=0,m=4 -> exactly two.
//
// Orientations live in a signed union-find with rollback.  Node T is the
// constant 0.  A line check enumerates the <= 4 component roots on the line,
// keeps the feasible assignments, and merges every forced unit and every
// forced pairwise relation (complete line-local deduction).  Repeat to a
// fixed point.  Global flip S <-> gS is broken by setting the first (lowest
// index) singleton to 0.
//
// EAGER=1 runs propagation at every node.  EAGER=0 runs the identical support
// search, checking only the orientation-free bound m <= 2(2-k) inside the
// tree, and solves orientations at the leaves with the same code.
//
// Input (stdin):
//   n
//   o0 o1 o2 s0 s1 s2        g: coordinate i of image = point[o_i], flipped if s_i=-1
//   mode target              mode: support | full | orient
//   C  then C cells x y z    core (support/orient); ignored in full mode
//   S  then S cells x y z    one cell per singleton orbit (orient mode only)
// Env: EAGER (1), PRINT (0), LIMIT (0 = none), PROBES (0), SEED (1), CHECK (0),
//      FIRST (0: stop at first solution), BRUTE (orient mode, 1)
#include <algorithm>
#include <array>
#include <chrono>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>
using namespace std;

static int n, N3;
static vector<array<int, 3>> co;
static vector<int> gimg;
static vector<vector<int>> lines, cellLines;
static vector<int> axisLines[3];
static int nOrb, T;
static vector<int> oa, ob, orbOf, sideOf;
static bool eager = true, fullMode = false, printSols = false, checkSols = false, firstOnly = false;
static long long limitNodes = 0;
static int target;

static int cid(int x, int y, int z) { return (x * n + y) * n + z; }

static void buildGeometry(array<int, 3> ord, array<int, 3> sg) {
    N3 = n * n * n;
    co.resize(N3);
    for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) for (int z = 0; z < n; z++) co[cid(x, y, z)] = {x, y, z};
    int reach = (n - 1) / 2;
    cellLines.assign(N3, {});
    for (int a = -reach; a <= reach; a++) for (int b = -reach; b <= reach; b++) for (int c = -reach; c <= reach; c++) {
        array<int, 3> st = {a, b, c};
        if (st <= array<int, 3>{0, 0, 0}) continue;
        if (std::gcd(std::gcd(abs(a), abs(b)), abs(c)) != 1) continue;
        int axis = -1;
        if (a == 0 && b == 0) axis = 2; else if (a == 0 && c == 0) axis = 1; else if (b == 0 && c == 0) axis = 0;
        for (int s = 0; s < N3; s++) {
            auto p = co[s];
            auto in = [&](int x, int y, int z) { return x >= 0 && y >= 0 && z >= 0 && x < n && y < n && z < n; };
            if (in(p[0] - a, p[1] - b, p[2] - c)) continue;
            vector<int> L;
            int x = p[0], y = p[1], z = p[2];
            while (in(x, y, z)) { L.push_back(cid(x, y, z)); x += a; y += b; z += c; }
            if ((int)L.size() >= 3) {
                int id = lines.size();
                lines.push_back(L);
                for (int q : L) cellLines[q].push_back(id);
                if (axis >= 0) axisLines[axis].push_back(id);
            }
        }
    }
    gimg.resize(N3);
    for (int c = 0; c < N3; c++) {
        array<int, 3> im;
        for (int i = 0; i < 3; i++) im[i] = sg[i] == 1 ? co[c][ord[i]] : n - 1 - co[c][ord[i]];
        gimg[c] = cid(im[0], im[1], im[2]);
    }
    orbOf.assign(N3, -1);
    sideOf.assign(N3, 0);
    for (int c = 0; c < N3; c++) {
        if (orbOf[c] >= 0) continue;
        int d = gimg[c];
        if (gimg[d] != c) { fprintf(stderr, "g is not an involution\n"); exit(2); }
        int o = oa.size();
        oa.push_back(min(c, d));
        ob.push_back(max(c, d));
        orbOf[c] = orbOf[d] = o;
        sideOf[max(c, d)] = (c != d);
        sideOf[min(c, d)] = 0;
    }
    nOrb = oa.size();
    T = nOrb;
}

// ---------------- state ----------------
static vector<int8_t> st;          // -1 undecided, 0 empty, 1 singleton, 2 core
static vector<int> K, M, OPEN;
static int selected = 0, singles = 0;

// ---------------- signed union-find with rollback ----------------
static vector<int> par, sz_, nx;
static vector<uint8_t> pp;
static vector<pair<int, int>> trail;
static vector<int> que;
static vector<char> inq;

static inline pair<int, int> findv(int v) {
    int p = 0;
    while (par[v] != v) { p ^= pp[v]; v = par[v]; }
    return {v, p};
}
static void enqueueComp(int r) {
    int v = r;
    do {
        if (v != T) {
            for (int c : {oa[v], ob[v]}) {
                for (int L : cellLines[c]) if (M[L] >= 2 && !inq[L]) { inq[L] = 1; que.push_back(L); }
                if (oa[v] == ob[v]) break;
            }
        }
        v = nx[v];
    } while (v != r);
}
// require b_u xor b_v == x
static bool unite(int u, int v, int x) {
    auto [ru, pu] = findv(u);
    auto [rv, pv] = findv(v);
    if (ru == rv) return ((pu ^ pv) == x);
    // child = rv. T's root always stays T.
    if (rv == T || (ru != T && sz_[ru] < sz_[rv])) { swap(ru, rv); swap(pu, pv); }
    enqueueComp(rv);
    par[rv] = ru;
    pp[rv] = x ^ pu ^ pv;
    sz_[ru] += sz_[rv];
    swap(nx[ru], nx[rv]);
    trail.push_back({ru, rv});
    return true;
}
static void rollback(size_t mark) {
    while (trail.size() > mark) {
        auto [ru, rv] = trail.back();
        trail.pop_back();
        swap(nx[ru], nx[rv]);
        sz_[ru] -= sz_[rv];
        par[rv] = rv;
        pp[rv] = 0;
    }
}
static void clearQueue() {
    for (int L : que) inq[L] = 0;
    que.clear();
}

// ---------------- statistics ----------------
static long long nodes = 0, leaves = 0, orientFailLeaves = 0, solutions = 0, lineChecks = 0;
static long long boundCuts = 0, mCuts = 0, propCuts = 0, leafNodes = 0;
static map<int, long long> propCutDepth, leafFreeComps, mCutDepth;
static bool aborted = false, stopAll = false;

// -1 conflict, 0 unchanged, 1 merged something
static int checkLine(int L) {
    lineChecks++;
    int k = 0, m = 0, constSel = 0, nl = 0, R = 0;
    int roots[8], litR[8], litQ[8];
    for (int c : lines[L]) {
        int o = orbOf[c];
        if (st[o] == 2) k++;
        else if (st[o] == 1) {
            m++;
            if (m > 4) return -1;
            auto [r, p] = findv(o);
            int q = 1 ^ p ^ sideOf[c];
            if (r == T) { constSel += q; continue; }
            int i = 0;
            while (i < R && roots[i] != r) i++;
            if (i == R) roots[R++] = r;
            litR[nl] = i; litQ[nl] = q; nl++;
        }
    }
    int cap = 2 - k;
    if (cap < 0 || m > 2 * cap) return -1;
    if (R == 0) return (constSel <= cap && m - constSel <= cap) ? 0 : -1;
    int all1 = (1 << R) - 1, all0 = (1 << R) - 1, feasible = 0;
    int eq[4][4], ne[4][4];
    for (int i = 0; i < R; i++) for (int j = 0; j < R; j++) eq[i][j] = ne[i][j] = 1;
    for (int mask = 0; mask < (1 << R); mask++) {
        int sel = constSel;
        for (int t = 0; t < nl; t++) sel += ((mask >> litR[t]) & 1) ^ litQ[t];
        if (sel > cap || m - sel > cap) continue;
        feasible++;
        all1 &= mask;
        all0 &= ~mask;
        for (int i = 0; i < R; i++) for (int j = i + 1; j < R; j++) {
            int bi = (mask >> i) & 1, bj = (mask >> j) & 1;
            if (bi == bj) ne[i][j] = 0; else eq[i][j] = 0;
        }
    }
    if (!feasible) return -1;
    bool changed = false;
    int unit = all1 | all0;
    for (int i = 0; i < R; i++) {
        if ((all1 >> i) & 1) { if (!unite(roots[i], T, 1)) return -1; changed = true; }
        else if ((all0 >> i) & 1) { if (!unite(roots[i], T, 0)) return -1; changed = true; }
    }
    for (int i = 0; i < R; i++) for (int j = i + 1; j < R; j++) {
        if (((unit >> i) & 1) || ((unit >> j) & 1)) continue;
        if (eq[i][j]) { if (!unite(roots[i], roots[j], 0)) return -1; changed = true; }
        else if (ne[i][j]) { if (!unite(roots[i], roots[j], 1)) return -1; changed = true; }
    }
    return changed ? 1 : 0;
}
static bool propagate() {
    while (!que.empty()) {
        int L = que.back();
        que.pop_back();
        inq[L] = 0;
        int r = checkLine(L);
        if (r < 0) { clearQueue(); return false; }
        if (r == 1 && !inq[L]) { inq[L] = 1; que.push_back(L); }
    }
    return true;
}

// ---------------- decisions ----------------
static int cellsOf(int o, int out[2]) {
    out[0] = oa[o];
    if (ob[o] == oa[o]) return 1;
    out[1] = ob[o];
    return 2;
}
// Each apply* returns false on an orientation-free violation; undo* must still be called.
static bool applySingle(int o) {
    st[o] = 1; singles++; selected++;
    int cs[2], nc = cellsOf(o, cs);
    bool ok = true;
    for (int i = 0; i < nc; i++) for (int L : cellLines[cs[i]]) { M[L]++; OPEN[L]--; }
    for (int i = 0; i < nc; i++) for (int L : cellLines[cs[i]]) if (M[L] > 2 * (2 - K[L])) ok = false;
    return ok;
}
static void undoSingle(int o) {
    int cs[2], nc = cellsOf(o, cs);
    for (int i = 0; i < nc; i++) for (int L : cellLines[cs[i]]) { M[L]--; OPEN[L]++; }
    st[o] = -1; singles--; selected--;
}
static bool applyCore(int o) {
    st[o] = 2;
    int cs[2], nc = cellsOf(o, cs);
    selected += nc;
    bool ok = true;
    for (int i = 0; i < nc; i++) for (int L : cellLines[cs[i]]) { K[L]++; OPEN[L]--; }
    for (int i = 0; i < nc; i++) for (int L : cellLines[cs[i]]) if (K[L] > 2 || M[L] > 2 * (2 - K[L])) ok = false;
    return ok;
}
static void undoCore(int o) {
    int cs[2], nc = cellsOf(o, cs);
    for (int i = 0; i < nc; i++) for (int L : cellLines[cs[i]]) { K[L]--; OPEN[L]++; }
    st[o] = -1;
    selected -= nc;
}
static void applyEmpty(int o) {
    st[o] = 0;
    int cs[2], nc = cellsOf(o, cs);
    for (int i = 0; i < nc; i++) for (int L : cellLines[cs[i]]) OPEN[L]--;
}
static void undoEmpty(int o) {
    int cs[2], nc = cellsOf(o, cs);
    for (int i = 0; i < nc; i++) for (int L : cellLines[cs[i]]) OPEN[L]++;
    st[o] = -1;
}
static void enqueueCells(int o) {
    int cs[2], nc = cellsOf(o, cs);
    for (int i = 0; i < nc; i++) for (int L : cellLines[cs[i]]) if (M[L] >= 2 && !inq[L]) { inq[L] = 1; que.push_back(L); }
}

// Upper bound on further points: 2|S| = sum over a parallel class of (2k+m) <= 4 per line.
static int bound() {
    int w = fullMode ? 2 : 1, best = INT_MAX;
    for (int d = 0; d < 3; d++) {
        int s = 0;
        for (int L : axisLines[d]) s += min(4 - 2 * K[L] - M[L], w * OPEN[L]);
        best = min(best, s);
    }
    return best / 2;
}

// ---------------- leaves ----------------
static vector<int> curBits;
static void emitSolution() {
    solutions++;
    vector<int> S;
    for (int o = 0; o < nOrb; o++) {
        if (st[o] == 2) { S.push_back(oa[o]); if (ob[o] != oa[o]) S.push_back(ob[o]); }
        else if (st[o] == 1) { auto [r, p] = findv(o); S.push_back(p == 0 ? oa[o] : ob[o]); }
    }
    sort(S.begin(), S.end());
    if (checkSols) {
        for (auto &L : lines) {
            int c = 0;
            for (int q : L) c += binary_search(S.begin(), S.end(), q);
            if (c > 2) { fprintf(stderr, "ILLEGAL SOLUTION\n"); exit(3); }
        }
    }
    if (printSols) {
        printf("SET");
        sort(S.begin(), S.end());
        for (int c : S) printf(" %d%d%d", co[c][0], co[c][1], co[c][2]);
        printf("\n");
    }
    if (firstOnly) stopAll = true;
}
static void enumerate() {
    leafNodes++;
    if (stopAll) return;
    int free = -1;
    for (int o = 0; o < nOrb && free < 0; o++) if (st[o] == 1 && findv(o).first != T) free = o;
    if (free < 0) { emitSolution(); return; }
    for (int x = 0; x < 2 && !stopAll; x++) {
        size_t mk = trail.size();
        if (unite(free, T, x) && propagate()) enumerate();
        else clearQueue();
        rollback(mk);
    }
}
static int freeComps() {
    set<int> r;
    for (int o = 0; o < nOrb; o++) if (st[o] == 1) { int x = findv(o).first; if (x != T) r.insert(x); }
    return r.size();
}
static void leaf() {
    leaves++;
    size_t mk = trail.size();
    if (!eager) {
        int first = -1;
        for (int o = 0; o < nOrb && first < 0; o++) if (st[o] == 1) first = o;
        bool ok = true;
        if (first >= 0) ok = unite(first, T, 0);
        for (int L = 0; L < (int)lines.size(); L++) if (M[L] >= 2 && !inq[L]) { inq[L] = 1; que.push_back(L); }
        if (!ok || !propagate()) { clearQueue(); rollback(mk); orientFailLeaves++; return; }
    }
    leafFreeComps[freeComps()]++;
    long long before = solutions;
    enumerate();
    if (solutions == before) orientFailLeaves++;
    rollback(mk);
}

// ---------------- search ----------------
static vector<int> order;
// Try one choice at an undecided orbit: 0 empty, 1 single, 2 core. Returns true if viable;
// state stays applied (caller undoes via undoChoice + rollback).
static bool tryChoice(int o, int ch) {
    if (ch == 0) { applyEmpty(o); return true; }
    if (ch == 1) {
        bool firstSingle = singles == 0;
        if (!applySingle(o)) { mCuts++; mCutDepth[singles]++; return false; }
        if (!eager) return true;
        if (firstSingle && !unite(o, T, 0)) { clearQueue(); propCuts++; return false; }
        enqueueCells(o);
        if (!propagate()) { propCuts++; propCutDepth[singles]++; return false; }
        return true;
    }
    if (!applyCore(o)) { mCuts++; return false; }
    if (!eager) return true;
    enqueueCells(o);
    if (!propagate()) { propCuts++; propCutDepth[singles]++; return false; }
    return true;
}
static void undoChoice(int o, int ch) {
    if (ch == 0) undoEmpty(o); else if (ch == 1) undoSingle(o); else undoCore(o);
}
static int choicesAt(int o, int out[3]) {
    if (!fullMode) { out[0] = 1; out[1] = 0; return 2; }
    if (oa[o] == ob[o]) { out[0] = 2; out[1] = 0; return 2; }
    out[0] = 2; out[1] = 1; out[2] = 0; return 3;
}
static bool prunedHere(int pos) {
    if (selected + bound() < target) { boundCuts++; return true; }
    return false;
}
static void dfs(int pos) {
    if (stopAll) return;
    nodes++;
    if (limitNodes && nodes > limitNodes) { aborted = true; stopAll = true; return; }
    if (selected == target) { leaf(); return; }
    while (pos < (int)order.size() && st[order[pos]] != -1) pos++;
    if (pos == (int)order.size()) return;
    if (prunedHere(pos)) return;
    int o = order[pos], ch[3], nch = choicesAt(o, ch);
    for (int i = 0; i < nch && !stopAll; i++) {
        size_t mk = trail.size();
        if (tryChoice(o, ch[i])) dfs(pos + 1);
        undoChoice(o, ch[i]);
        rollback(mk);
    }
}

// Knuth estimator for the same tree (nodes counted as in dfs).
static double probeOnce(mt19937_64 &rng, double &leafEst) {
    vector<pair<int, int>> path;   // (orbit, choice)
    vector<size_t> marks;
    double w = 1, est = 0;
    int pos = 0;
    while (true) {
        est += w;
        if (selected == target) { leafEst += w; break; }
        while (pos < (int)order.size() && st[order[pos]] != -1) pos++;
        if (pos == (int)order.size()) break;
        if (selected + bound() < target) break;
        int o = order[pos], ch[3], nch = choicesAt(o, ch), ok[3], nok = 0;
        for (int i = 0; i < nch; i++) {
            size_t mk = trail.size();
            if (tryChoice(o, ch[i])) ok[nok++] = ch[i];
            undoChoice(o, ch[i]);
            rollback(mk);
        }
        if (!nok) break;
        w *= nok;
        int pick = ok[rng() % nok];
        marks.push_back(trail.size());
        tryChoice(o, pick);
        path.push_back({o, pick});
        pos++;
    }
    while (!path.empty()) {
        undoChoice(path.back().first, path.back().second);
        rollback(marks.back());
        path.pop_back();
        marks.pop_back();
    }
    return est;
}

static vector<int> readCells(int cnt) {
    vector<int> v;
    for (int i = 0; i < cnt; i++) { int x, y, z; if (scanf("%d %d %d", &x, &y, &z) != 3) exit(2); v.push_back(cid(x, y, z)); }
    return v;
}
static long long envll(const char *k, long long d) { const char *s = getenv(k); return s ? atoll(s) : d; }

int main() {
    array<int, 3> ord, sg;
    char mode[32];
    if (scanf("%d", &n) != 1) return 2;
    for (int i = 0; i < 3; i++) if (scanf("%d", &ord[i]) != 1) return 2;
    for (int i = 0; i < 3; i++) if (scanf("%d", &sg[i]) != 1) return 2;
    if (scanf("%31s %d", mode, &target) != 2) return 2;
    int C;
    if (scanf("%d", &C) != 1) return 2;
    buildGeometry(ord, sg);
    vector<int> core = readCells(C);
    string md = mode;
    fullMode = md == "full";
    eager = envll("EAGER", 1);
    printSols = envll("PRINT", 0);
    checkSols = envll("CHECK", 0);
    firstOnly = envll("FIRST", 0);
    limitNodes = envll("LIMIT", 0);

    st.assign(nOrb, -1);
    K.assign(lines.size(), 0); M.assign(lines.size(), 0); OPEN.assign(lines.size(), 0);
    for (int L = 0; L < (int)lines.size(); L++) OPEN[L] = lines[L].size();
    par.resize(nOrb + 1); sz_.assign(nOrb + 1, 1); nx.resize(nOrb + 1); pp.assign(nOrb + 1, 0);
    for (int i = 0; i <= nOrb; i++) par[i] = nx[i] = i;
    inq.assign(lines.size(), 0);

    if (!fullMode) {
        set<int> coreOrbs;
        set<int> coreSet(core.begin(), core.end());
        for (int c : core) coreOrbs.insert(orbOf[c]);
        for (int o : coreOrbs) {
            if (!coreSet.count(oa[o]) || !coreSet.count(ob[o])) { fprintf(stderr, "core not g-invariant\n"); return 2; }
            if (!applyCore(o)) { printf("CORE ILLEGAL\n"); return 0; }
        }
        // Exact core: remaining fixed cells are empty.
        for (int o = 0; o < nOrb; o++) if (st[o] == -1 && oa[o] == ob[o]) applyEmpty(o);
    }
    for (int o = 0; o < nOrb; o++) order.push_back(o);

    auto t0 = chrono::steady_clock::now();
    if (md == "orient") {
        int S;
        if (scanf("%d", &S) != 1) return 2;
        vector<int> sup = readCells(S);
        vector<int> so;
        for (int c : sup) so.push_back(orbOf[c]);
        sort(so.begin(), so.end());
        so.erase(unique(so.begin(), so.end()), so.end());
        bool ok = true;
        for (int o : so) if (st[o] != -1 || oa[o] == ob[o]) { fprintf(stderr, "bad support orbit\n"); return 2; }
        // propagation enumeration (eager or deferred path, as selected)
        printSols = true;
        target = selected + so.size();
        for (int o : so) {
            if (!ok) break;
            if (!tryChoice(o, 1)) ok = false;
        }
        long long propCount = 0;
        if (ok) { leaf(); propCount = solutions; }
        // brute force: direct legality of S over all orientations with b_first = 0
        long long brute = 0;
        if (envll("BRUTE", 1)) {
            vector<int> base;
            for (int o = 0; o < nOrb; o++) if (st[o] == 2) { base.push_back(oa[o]); if (ob[o] != oa[o]) base.push_back(ob[o]); }
            int s = so.size();
            vector<char> in(N3, 0);
            for (int c : base) in[c] = 1;
            for (long long mask = 0; mask < (s ? (1LL << (s - 1)) : 1); mask++) {
                for (int i = 0; i < s; i++) { int b = i ? (mask >> (i - 1)) & 1 : 0; in[oa[so[i]]] = !b; in[ob[so[i]]] = b; }
                bool legal = true;
                for (auto &L : lines) { int c = 0; for (int q : L) c += in[q]; if (c > 2) { legal = false; break; } }
                if (legal) {
                    brute++;
                    vector<int> Sv;
                    for (int c = 0; c < N3; c++) if (in[c]) Sv.push_back(c);
                    printf("BRUTE");
                    for (int c : Sv) printf(" %d%d%d", co[c][0], co[c][1], co[c][2]);
                    printf("\n");
                }
            }
        }
        printf("ORIENT singles %zu prop %lld brute %lld components %d\n", so.size(), propCount, brute, leafFreeComps.empty() ? -1 : (int)leafFreeComps.rbegin()->first);
        return 0;
    }

    long long probes = envll("PROBES", 0);
    if (probes) {
        mt19937_64 rng(envll("SEED", 1));
        double sum = 0, sum2 = 0, lsum = 0;
        for (long long i = 0; i < probes; i++) {
            double le = 0, e = probeOnce(rng, le);
            sum += e; sum2 += e * e; lsum += le;
        }
        double mean = sum / probes, var = sum2 / probes - mean * mean;
        double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        printf("ESTIMATE nodes %.4g se %.3g leaves %.4g probes %lld lineChecks %lld secs %.3f\n", mean,
               sqrt(max(0.0, var) / probes), lsum / probes, probes, lineChecks, secs);
        return 0;
    }

    dfs(0);
    double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("DONE %s eager %d target %d nodes %lld leaves %lld orientFail %lld solutions %lld leafNodes %lld "
           "boundCuts %lld mCuts %lld propCuts %lld lineChecks %lld secs %.3f %s\n",
           mode, (int)eager, target, nodes, leaves, orientFailLeaves, solutions, leafNodes, boundCuts, mCuts, propCuts,
           lineChecks, secs, aborted ? "ABORTED" : "COMPLETE");
    printf("PROPCUT_DEPTH");
    for (auto [d, c] : propCutDepth) printf(" %d:%lld", d, c);
    printf("\nLEAF_FREE_COMPONENTS");
    for (auto [d, c] : leafFreeComps) printf(" %d:%lld", d, c);
    printf("\n");
    return 0;
}
