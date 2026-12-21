// Ratio 1:2 exceptional profiles at target 75 (a7/yu80/README.md, CC handoff).
//
// Three 13-point layers sit at heights h, h+a, h+3a on an axis whose seven
// layers are all <= 13.  Stage 1 enumerates every compatible triple of
// 13-boards (X at h canonical under the square's dihedral group, Z at h+3a,
// Y at h+a), then for every placement and assigned profile tests:
//   L: each open layer size s_k <= U(F_k), its row/column capacity;
//   P: perpendicular sections: for each x (and each y) section, an upper
//      bound from its fixed points plus min(sum of z-line capacities,
//      sum of open-row capacities); the 14 bounds per direction must
//      reach 75.  With EXACT=1 the section bound is the exact maximum of a
//      legal 7x7 section with the fixed rows and open rows inside F.
// Survivors (triple + placement + profile) go to stage 2, exact completion.
//
// Usage: r12 PROFILES first_rep last_rep threads [survivors_out]
// Environment: EXACT=1 (exact section bounds), RATIO=a:b (default 1:2;
// 1:1 is the equal-gap control), COMPLETE=1 (run stage 2 inline).
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <climits>
#include <cstring>
#include <vector>
#include <array>
#include <map>
#include <string>
#include <fstream>
#include <sstream>
#include <functional>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <algorithm>
using namespace std;
using Mask = uint64_t;
static inline Mask one(int i) { return Mask(1) << i; }
static inline int low(Mask m) { return __builtin_ctzll(m); }
static inline int cnt(Mask m) { return __builtin_popcountll(m); }

int RA = 1, RB = 2;            // gap ratio small:large, heights 0, RA, RA+RB (scaled by a)
Mask inLine[49][49];           // planar: cells on the line through i,j (excl. i,j)
vector<Mask> boards[15];       // all legal 7x7 boards by size (sizes 13 only needed here)

void planar(int row, Mask used, Mask blocked, int missing, int size) {
    if (row == 7) { if (missing == 0) boards[size].push_back(used); return; }
    Mask left = (Mask(127) << (row * 7)) & ~blocked;
    if (missing >= 2) planar(row + 1, used, blocked, missing - 2, size);
    for (; left; left &= left - 1) {
        int a = low(left);
        Mask next = blocked;
        for (Mask k = used; k; k &= k - 1) next |= inLine[a][low(k)];
        if (missing) planar(row + 1, used | one(a), next, missing - 1, size);
        for (Mask q = left & (left - 1); q; q &= q - 1) {
            int b = low(q);
            Mask more = next;
            for (Mask k = used; k; k &= k - 1) more |= inLine[b][low(k)];
            planar(row + 1, used | one(a) | one(b), more | inLine[a][b], missing, size);
        }
    }
}
Mask transform(Mask m, int t) {
    Mask r = 0;
    for (; m; m &= m - 1) {
        int i = low(m), x = i / 7, y = i % 7;
        if (t & 1) swap(x, y);
        if (t & 2) x = 6 - x;
        if (t & 4) y = 6 - y;
        r |= one(x * 7 + y);
    }
    return r;
}

// Placement: fixed heights H[3], open heights O[4], profiles (sizes at O).
struct Placement {
    int H[3], O[4];
    vector<array<int, 4>> prof;
    vector<int> profLine;
    // pairBan[r][c1][c2][k]: cell at open height O[k] on the line through
    // cell c1 at H[pairRole[r].first] and c2 at H[pairRole[r].second].
    Mask pairBan[3][49][49][4];
};
const int ROLE[3][2] = {{0, 1}, {0, 2}, {1, 2}};

Mask lineAt(int c1, int h1, int c2, int h2, int h) {
    // point on the 3D line through (c1,h1),(c2,h2) at height h, if a lattice cell
    int x1 = c1 / 7, y1 = c1 % 7, x2 = c2 / 7, y2 = c2 % 7;
    int nx = (h2 - h) * x1 + (h - h1) * x2, ny = (h2 - h) * y1 + (h - h1) * y2, d = h2 - h1;
    if (nx % d || ny % d) return 0;
    nx /= d; ny /= d;
    if (nx < 0 || nx > 6 || ny < 0 || ny > 6) return 0;
    return one(nx * 7 + ny);
}

vector<Placement*> places;
void readProfiles(const char* path) {
    ifstream in(path);
    string line;
    map<pair<int, int>, Placement*> byHA;
    int ln = 0;
    while (getline(in, line)) {
        ++ln;
        if (line.empty() || line[0] == '#') continue;
        istringstream ss(line);
        int h, a, p[7];
        ss >> h >> a;
        for (int i = 0; i < 7; i++) ss >> p[i];
        int H0 = h, H1 = h + RA * a, H2 = h + (RA + RB) * a;
        assert(H2 <= 6 && p[H0] == 13 && p[H1] == 13 && p[H2] == 13);
        auto key = make_pair(h, a);
        if (!byHA.count(key)) {
            auto* P = new Placement();
            P->H[0] = H0; P->H[1] = H1; P->H[2] = H2;
            int k = 0;
            for (int z = 0; z < 7; z++) if (z != H0 && z != H1 && z != H2) P->O[k++] = z;
            for (int r = 0; r < 3; r++)
                for (int c1 = 0; c1 < 49; c1++)
                    for (int c2 = 0; c2 < 49; c2++)
                        for (int kk = 0; kk < 4; kk++)
                            P->pairBan[r][c1][c2][kk] =
                                lineAt(c1, P->H[ROLE[r][0]], c2, P->H[ROLE[r][1]], P->O[kk]);
            byHA[key] = P;
            places.push_back(P);
        }
        auto* P = byHA[key];
        array<int, 4> s;
        for (int k = 0; k < 4; k++) s[k] = p[P->O[k]];
        P->prof.push_back(s);
        P->profLine.push_back(ln);
    }
}

Mask ROWM[7], COLM[7];
static inline int cap2(Mask m) { int c = cnt(m); return c < 2 ? c : 2; }
int U(Mask F) {
    int r = 0, c = 0;
    for (int i = 0; i < 7; i++) { r += cap2(F & ROWM[i]); c += cap2(F & COLM[i]); }
    return min(r, c);
}

// Exact section bound: a section is a 7x7 board indexed (height, t).
// fixedRow[z] for fixed heights, avail[z] for open heights (7-bit masks).
// Returns the maximum legal size, early-exiting once >= want.
Mask secLine[49][49];
thread_local int bestSec, wantSec;
void secDFS(int z, Mask used, Mask blocked, int size, const int* rowCap, const Mask* rowAvail,
            const bool* isFixed, const Mask* fixedRow, int capLeft) {
    if (size + capLeft <= bestSec || bestSec >= wantSec) return;
    if (z == 7) { bestSec = max(bestSec, size); return; }
    if (isFixed[z]) {
        Mask r = fixedRow[z] << (7 * z);
        if (r & blocked) return;
        Mask nb = blocked;
        for (Mask q = r; q; q &= q - 1)
            for (Mask k = used; k; k &= k - 1) nb |= secLine[low(q)][low(k)];
        if (cnt(r) == 2) nb |= secLine[low(r)][low(r & (r - 1))];
        secDFS(z + 1, used | r, nb, size + cnt(r), rowCap, rowAvail, isFixed, fixedRow, capLeft - cnt(r));
        return;
    }
    Mask left = (rowAvail[z] << (7 * z)) & ~blocked;
    int cl = capLeft - rowCap[z];
    // two, one, zero points
    for (Mask a = left; a; a &= a - 1) {
        int i = low(a);
        Mask nb = blocked;
        for (Mask k = used; k; k &= k - 1) nb |= secLine[i][low(k)];
        for (Mask b = a & (a - 1) & ~nb; b; b &= b - 1) {
            int j = low(b);
            Mask nb2 = nb | secLine[i][j];
            for (Mask k = used; k; k &= k - 1) nb2 |= secLine[j][low(k)];
            secDFS(z + 1, used | one(i) | one(j), nb2, size + 2, rowCap, rowAvail, isFixed, fixedRow, cl);
        }
    }
    for (Mask a = left; a; a &= a - 1) {
        int i = low(a);
        Mask nb = blocked;
        for (Mask k = used; k; k &= k - 1) nb |= secLine[i][low(k)];
        secDFS(z + 1, used | one(i), nb, size + 1, rowCap, rowAvail, isFixed, fixedRow, cl);
    }
    secDFS(z + 1, used, blocked, size, rowCap, rowAvail, isFixed, fixedRow, cl);
}

// ---- section propagation (PROP=1) ----
// A section is the vertical 7x7 board x = c (dir 0, t = y) or y = c (dir 1, t = x),
// indexed z*7 + t.  Its fixed rows are prescribed and its open rows lie in F.
struct SecCtx { int rowCap[7]; Mask rowAvail[7], fixedRow[7]; bool isF[7]; int capAll; };
static void buildSec(int dir, int c, const Mask* lay, const bool* fixedH, SecCtx& S) {
    S.capAll = 0;
    for (int z = 0; z < 7; z++) {
        Mask line = 0;
        if (dir == 0) line = (lay[z] >> (7 * c)) & 127;
        else for (int t = 0; t < 7; t++) if (lay[z] >> (t * 7 + c) & 1) line |= one(t);
        S.isF[z] = fixedH[z];
        if (S.isF[z]) { S.fixedRow[z] = line; S.rowAvail[z] = 0; S.rowCap[z] = cnt(line); }
        else { S.rowAvail[z] = line; S.fixedRow[z] = 0; S.rowCap[z] = cap2(line); }
        S.capAll += S.rowCap[z];
    }
}
static int secMax(SecCtx& S) {
    bestSec = -1; wantSec = 99;
    secDFS(0, 0, 0, 0, S.rowCap, S.rowAvail, S.isF, S.fixedRow, S.capAll);
    return bestSec;
}
thread_local Mask uAcc, uOpen;
thread_local long long uNodes;
long long UNION_LIMIT = 200000;
static void secUnionDFS(int z, Mask used, Mask blocked, int size, const SecCtx& S, int capLeft, int m) {
    if (uNodes > UNION_LIMIT || (uAcc & uOpen) == uOpen) return;
    ++uNodes;
    if (size + capLeft < m) return;
    if (z == 7) { if (size >= m) uAcc |= used; return; }
    if (S.isF[z]) {
        Mask r = S.fixedRow[z] << (7 * z);
        if (r & blocked) return;
        Mask nb = blocked;
        for (Mask q = r; q; q &= q - 1)
            for (Mask k = used; k; k &= k - 1) nb |= secLine[low(q)][low(k)];
        if (cnt(r) == 2) nb |= secLine[low(r)][low(r & (r - 1))];
        secUnionDFS(z + 1, used | r, nb, size + cnt(r), S, capLeft - cnt(r), m);
        return;
    }
    Mask left = (S.rowAvail[z] << (7 * z)) & ~blocked;
    int cl = capLeft - S.rowCap[z];
    for (Mask a = left; a; a &= a - 1) {
        int i = low(a);
        Mask nb = blocked;
        for (Mask k = used; k; k &= k - 1) nb |= secLine[i][low(k)];
        for (Mask b = a & (a - 1) & ~nb; b; b &= b - 1) {
            int j = low(b);
            Mask nb2 = nb | secLine[i][j];
            for (Mask k = used; k; k &= k - 1) nb2 |= secLine[j][low(k)];
            secUnionDFS(z + 1, used | one(i) | one(j), nb2, size + 2, S, cl, m);
        }
        secUnionDFS(z + 1, used | one(i), nb, size + 1, S, cl, m);
    }
    secUnionDFS(z + 1, used, blocked, size, S, cl, m);
}
// Shrink the open layers F[0..3] (heights O[k]) by the forced-minimum section
// union rule in both directions until stable.  Returns false if some direction
// cannot reach `target`.  Every deletion keeps all completions of size target.
static bool propagate(Mask* F, const int* O, const Mask* fixedBoards, const int* H, int target, long long& deleted) {
    Mask lay[7]; bool fixedH[7] = {};
    for (int i = 0; i < 3; i++) { lay[H[i]] = fixedBoards[i]; fixedH[H[i]] = true; }
    for (int pass = 0; pass < 6; pass++) {
        bool changed = false;
        for (int dir = 0; dir < 2; dir++) {
            for (int k = 0; k < 4; k++) lay[O[k]] = F[k];
            SecCtx S[7]; int u[7], sum = 0;
            for (int c = 0; c < 7; c++) { buildSec(dir, c, lay, fixedH, S[c]); u[c] = secMax(S[c]); if (u[c] < 0) return false; sum += u[c]; }
            if (sum < target) return false;
            int slack = sum - target;
            for (int c = 0; c < 7; c++) {
                int m = u[c] - slack;
                if (m <= 0) continue;
                uOpen = 0;
                for (int z = 0; z < 7; z++) if (!S[c].isF[z]) uOpen |= S[c].rowAvail[z] << (7 * z);
                if (!uOpen) continue;
                uAcc = 0; uNodes = 0;
                secUnionDFS(0, 0, 0, 0, S[c], S[c].capAll, m);
                if (uNodes > UNION_LIMIT) continue;  // incomplete: delete nothing
                Mask drop = uOpen & ~uAcc;
                if (!drop) continue;
                changed = true;
                for (int k = 0; k < 4; k++) {
                    int z = O[k];
                    Mask bits = (drop >> (7 * z)) & 127;
                    for (; bits; bits &= bits - 1) {
                        int t = low(bits), cell = dir == 0 ? 7 * c + t : 7 * t + c;
                        if (F[k] >> cell & 1) { F[k] &= ~one(cell); deleted++; }
                    }
                }
            }
        }
        if (!changed) break;
    }
    return true;
}

// ---- section count-vector DP (VDP=1) ----
// For a section, the achievable vectors (points in open row of height O[0..3]),
// each entry 0..2, encoded base 3 (0..80), over all legal fillings.
thread_local uint64_t vAcc[2];
thread_local int vOpenIdx[7];  // height -> open index or -1
static void secVecDFS(int z, Mask used, Mask blocked, const SecCtx& S, int code, int mul) {
    if (z == 7) { vAcc[code >> 6] |= uint64_t(1) << (code & 63); return; }
    if (S.isF[z]) {
        Mask r = S.fixedRow[z] << (7 * z);
        if (r & blocked) return;
        Mask nb = blocked;
        for (Mask q = r; q; q &= q - 1)
            for (Mask k = used; k; k &= k - 1) nb |= secLine[low(q)][low(k)];
        if (cnt(r) == 2) nb |= secLine[low(r)][low(r & (r - 1))];
        secVecDFS(z + 1, used | r, nb, S, code, mul);
        return;
    }
    int w = 1; for (int k = 0; k < vOpenIdx[z]; k++) w *= 3;
    Mask left = (S.rowAvail[z] << (7 * z)) & ~blocked;
    for (Mask a = left; a; a &= a - 1) {
        int i = low(a);
        Mask nb = blocked;
        for (Mask k = used; k; k &= k - 1) nb |= secLine[i][low(k)];
        for (Mask b = a & (a - 1) & ~nb; b; b &= b - 1) {
            int j = low(b);
            Mask nb2 = nb | secLine[i][j];
            for (Mask k = used; k; k &= k - 1) nb2 |= secLine[j][low(k)];
            secVecDFS(z + 1, used | one(i) | one(j), nb2, S, code + 2 * w, mul);
        }
        secVecDFS(z + 1, used | one(i), nb, S, code + w, mul);
    }
    secVecDFS(z + 1, used, blocked, S, code, mul);
}
// Reachable final vectors (a0..a3), each a_k <= 14, as a flat bitmap over 15^4.
// Fixed points of the sections are irrelevant: open counts only.
thread_local vector<uint32_t> vStamp;
thread_local uint32_t vEpoch = 0;
// Returns the epoch stamping the reachable final states (stamp[t] == epoch).
static uint32_t vectorReach(const Mask* F, const int* O, const Mask* fixedBoards, const int* H, int dir,
                            vector<uint32_t>& stamp) {
    const int N = 15 * 15 * 15 * 15;
    if (stamp.size() != (size_t)N) stamp.assign(N, 0);
    Mask lay[7]; bool fixedH[7] = {};
    for (int i = 0; i < 3; i++) { lay[H[i]] = fixedBoards[i]; fixedH[H[i]] = true; }
    for (int k = 0; k < 4; k++) lay[O[k]] = F[k];
    for (int z = 0; z < 7; z++) vOpenIdx[z] = -1;
    for (int k = 0; k < 4; k++) vOpenIdx[O[k]] = k;
    vector<int> states = {0}, ns;
    uint32_t ep = 0;
    for (int c = 0; c < 7; c++) {
        SecCtx S; buildSec(dir, c, lay, fixedH, S);
        vAcc[0] = vAcc[1] = 0;
        secVecDFS(0, 0, 0, S, 0, 1);
        int dv[81], nd = 0;
        for (int code = 0; code < 81; code++) if (vAcc[code >> 6] >> (code & 63) & 1) {
            int x = code, d = 0, m = 1;
            for (int k = 0; k < 4; k++) { d += (x % 3) * m; x /= 3; m *= 15; }
            dv[nd++] = d;
        }
        if (++vEpoch == 0) { fill(stamp.begin(), stamp.end(), 0); vEpoch = 1; }
        ep = vEpoch;
        ns.clear();
        for (int st : states) for (int i = 0; i < nd; i++) {
            int t = st + dv[i];  // no carry: each coordinate stays <= 14
            if (stamp[t] != ep) { stamp[t] = ep; ns.push_back(t); }
        }
        states.swap(ns);
    }
    return ep;
}
static inline int vecCode(const array<int, 4>& s) { return s[0] + 15 * (s[1] + 15 * (s[2] + 15 * s[3])); }

bool EXACT = false, COMPLETE = false;
bool VDP = false;
bool PROP = false;
int TARGET = 75;
std::atomic<long long> nodesComplete{0};

// Stage 2: exact completion of the four open layers.
// lay[k] = available mask at open height O[k]; need[k] = size; placed points so far.
struct Comp {
    Placement* P;
    vector<pair<int, int>> pts;  // (cell, height) of all chosen points
    bool found = false;
    vector<pair<int,int>> witness;
};
void boardsInside(Mask F, int size, vector<Mask>& out) {
    // all legal boards of exactly `size` inside F
    function<void(int, Mask, Mask, int)> go = [&](int row, Mask used, Mask blocked, int need) {
        if (need == 0) { out.push_back(used); return; }
        if (row == 7) return;
        int capRest = 0;
        for (int r = row; r < 7; r++) capRest += cap2(F & ROWM[r] & ~blocked);
        if (capRest < need) return;
        Mask left = F & ROWM[row] & ~blocked;
        for (Mask a = left; a; a &= a - 1) {
            int i = low(a);
            Mask nb = blocked;
            for (Mask k = used; k; k &= k - 1) nb |= inLine[i][low(k)];
            if (need >= 2)
                for (Mask b = a & (a - 1) & ~nb; b; b &= b - 1) {
                    int j = low(b);
                    Mask nb2 = nb | inLine[i][j];
                    for (Mask k = used; k; k &= k - 1) nb2 |= inLine[j][low(k)];
                    go(row + 1, used | one(i) | one(j), nb2, need - 2);
                }
            go(row + 1, used | one(i), nb, need - 1);
        }
        go(row + 1, used, blocked, need);
    };
    go(0, 0, 0, size);
}
bool complete(Comp& C, Mask F[4], const int need[4], int done) {
    // choose next open layer: the unfilled one with fewest candidate boards (approx: least slack)
    int best = -1, bestSlack = INT_MAX;
    for (int k = 0; k < 4; k++) if (!(done >> k & 1)) {
        int u = U(F[k]);
        if (u < need[k]) return false;
        if (u - need[k] < bestSlack) { bestSlack = u - need[k]; best = k; }
    }
    if (best < 0) {
        C.found = true;
        C.witness = C.pts;
        return true;
    }
    vector<Mask> cand;
    boardsInside(F[best], need[best], cand);
    int hb = C.P->O[best];
    for (Mask B : cand) {
        ++nodesComplete;
        Mask G[4];
        for (int k = 0; k < 4; k++) G[k] = F[k];
        for (int k = 0; k < 4; k++) if (!(done >> k & 1) && k != best)
            for (Mask q = B; q; q &= q - 1) {
                int c = low(q);
                for (auto [c2, h2] : C.pts) G[k] &= ~lineAt(c, hb, c2, h2, C.P->O[k]);
            }
        size_t old = C.pts.size();
        for (Mask q = B; q; q &= q - 1) C.pts.push_back({low(q), hb});
        bool r = complete(C, G, need, done | (1 << best));
        C.pts.resize(old);
        if (r) return true;
    }
    return false;
}

struct Stats {
    long long passV = 0, passQ = 0, propDead = 0, propDel = 0, swapSkip = 0, pairs = 0, triples = 0, tested = 0, passL = 0, passP = 0, passE = 0, found = 0;
};

int main(int argc, char** argv) {
    if (argc < 5) { fprintf(stderr, "usage: r12 PROFILES first_rep last_rep threads [out]\n"); return 1; }
    if (getenv("RATIO")) sscanf(getenv("RATIO"), "%d:%d", &RA, &RB);
    EXACT = getenv("EXACT") && atoi(getenv("EXACT"));
    COMPLETE = getenv("COMPLETE") && atoi(getenv("COMPLETE"));
    if (getenv("TARGET")) TARGET = atoi(getenv("TARGET"));
    PROP = getenv("PROP") && atoi(getenv("PROP"));
    VDP = getenv("VDP") && atoi(getenv("VDP"));
    if (getenv("ULIMIT")) UNION_LIMIT = atoll(getenv("ULIMIT"));
    for (int i = 0; i < 7; i++) { ROWM[i] = Mask(127) << (7 * i); COLM[i] = 0; for (int j = 0; j < 7; j++) COLM[i] |= one(7 * j + i); }
    for (int i = 0; i < 49; i++) for (int j = 0; j < 49; j++) {
        if (i == j) continue;
        int x = i / 7, y = i % 7, a = j / 7 - x, b = j % 7 - y;
        for (int q = 0; q < 49; q++) if (q != i && q != j && (q / 7 - x) * b == (q % 7 - y) * a) inLine[i][j] |= one(q);
    }
    for (int i = 0; i < 49; i++) for (int j = 0; j < 49; j++) secLine[i][j] = inLine[i][j];
    // only 13-boards needed: enumerate with missing = 14-13
    planar(0, 0, 0, 1, 13);
    vector<Mask>& B13 = boards[13];
    assert(B13.size() == 15532);
    sort(B13.begin(), B13.end());
    vector<Mask> reps;
    for (Mask m : B13) { bool keep = true; for (int t = 1; t < 8; t++) if (transform(m, t) < m) keep = false; if (keep) reps.push_back(m); }
    assert(reps.size() == 1954);
    if (strcmp(argv[1], "none")) readProfiles(argv[1]);
    int first = atoi(argv[2]), last = min<int>(atoi(argv[3]), reps.size());
    int threads = atoi(argv[4]);
    FILE* out = argc > 5 ? fopen(argv[5], "w") : nullptr;
    long long nprof = 0; for (auto* P : places) nprof += P->prof.size();
    fprintf(stderr, "target %d ratio %d:%d placements %zu profiles %lld reps [%d,%d) exact=%d complete=%d\n",
            TARGET, RA, RB, places.size(), nprof, first, last, EXACT, COMPLETE);

    // middle ban: Y cell blocked by X cell x (height 0) and Z cell z (height RA+RB): (RB*x + RA*z)/(RA+RB)
    static Mask midBan[49][49];
    for (int x = 0; x < 49; x++) for (int z = 0; z < 49; z++) midBan[x][z] = lineAt(x, 0, z, RA + RB, RA);

    atomic<int> next(first);
    mutex mu;
    Stats total;
    vector<long long> profSurv(1000, 0);
    auto t0 = chrono::steady_clock::now();
    auto worker = [&]() {
        Stats st;
        vector<long long> ps(1000, 0);
        vector<Mask> mids;
        vector<uint32_t> reachX, reachY;
        char buf[512];
        while (true) {
            int ri = next++;
            if (ri >= last) break;
            Mask X = reps[ri];
            for (size_t zi = 0; zi < B13.size(); zi++) {
                Mask Z = B13[zi];
                st.pairs++;
                Mask ban = 0;
                for (Mask u = X; u; u &= u - 1) for (Mask v = Z; v; v &= v - 1) ban |= midBan[low(u)][low(v)];
                bool zMinimal = Z < X;
                if (zMinimal) for (int t = 1; t < 8; t++) if (transform(Z, t) < Z) { zMinimal = false; break; }
                mids.clear();
                for (Mask Y : B13) if (!(Y & ban)) mids.push_back(Y);
                if (zMinimal) st.swapSkip += mids.size();
                for (Mask Y : mids) {
                    st.triples++;
                    Mask brd[3] = {X, Y, Z};
                    int pi = 0;
                    for (auto* P : places) {
                        Mask Fb[4] = {0, 0, 0, 0};
                        for (int r = 0; r < 3; r++)
                            for (Mask u = brd[ROLE[r][0]]; u; u &= u - 1)
                                for (Mask v = brd[ROLE[r][1]]; v; v &= v - 1) {
                                    const Mask* pb = P->pairBan[r][low(u)][low(v)];
                                    Fb[0] |= pb[0]; Fb[1] |= pb[1]; Fb[2] |= pb[2]; Fb[3] |= pb[3];
                                }
                        Mask F[4];
                        int Uk[4];
                        for (int k = 0; k < 4; k++) { F[k] = ~Fb[k] & ((Mask(1) << 49) - 1); Uk[k] = U(F[k]); }
                        // full-height board per row index for sections
                        Mask lay[7];
                        for (int i = 0; i < 3; i++) lay[P->H[i]] = brd[i];
                        for (int k = 0; k < 4; k++) lay[P->O[k]] = F[k];
                        bool fixedH[7] = {};
                        for (int i = 0; i < 3; i++) fixedH[P->H[i]] = true;
                        // cheap section bound, both directions (x = row index, y = col index)
                        int cheap[2][7];
                        for (int dir = 0; dir < 2; dir++)
                            for (int c = 0; c < 7; c++) {
                                int fixedCnt = 0, rowSum = 0, zSum = 0;
                                for (int z = 0; z < 7; z++) {
                                    Mask line = dir == 0 ? (lay[z] & ROWM[c]) : (lay[z] & COLM[c]);
                                    if (fixedH[z]) fixedCnt += cnt(line); else rowSum += cap2(line);
                                }
                                for (int t = 0; t < 7; t++) {
                                    int cell = dir == 0 ? c * 7 + t : t * 7 + c;
                                    int f = 0, a = 0;
                                    for (int z = 0; z < 7; z++) if (lay[z] >> cell & 1) { if (fixedH[z]) f++; else a++; }
                                    zSum += min(2 - f, a);
                                }
                                cheap[dir][c] = min(14, fixedCnt + min(rowSum, zSum));
                            }
                        int tot0 = 0, tot1 = 0;
                        for (int c = 0; c < 7; c++) { tot0 += cheap[0][c]; tot1 += cheap[1][c]; }
                        int exactState = -1, propState = -1;
                        Mask Fp[4]; int Up[4];
                        bool vdpDone = false;
                        uint32_t epX = 0, epY = 0;
                        for (size_t q = 0; q < P->prof.size(); q++, pi++) {
                            st.tested++;
                            auto& s = P->prof[q];
                            bool ok = true;
                            for (int k = 0; k < 4; k++) if (s[k] > Uk[k]) ok = false;
                            if (!ok) continue;
                            st.passL++;
                            if (tot0 < TARGET || tot1 < TARGET) continue;
                            st.passP++;
                            if (EXACT && exactState < 0) {
                                bool dead = false;
                                for (int dir = 0; dir < 2 && !dead; dir++) {
                                    int ex[7], sum = 0;
                                    for (int c = 0; c < 7; c++) {
                                        int rowCap[7]; Mask rowAvail[7], fixedRow[7]; bool isF[7];
                                        int capAll = 0;
                                        for (int z = 0; z < 7; z++) {
                                            Mask line = dir == 0 ? (lay[z] >> (7 * c)) & 127 : 0;
                                            if (dir == 1) for (int t = 0; t < 7; t++) if (lay[z] >> (t * 7 + c) & 1) line |= one(t);
                                            isF[z] = fixedH[z];
                                            if (isF[z]) { fixedRow[z] = line; rowCap[z] = cnt(line); }
                                            else { rowAvail[z] = line; rowCap[z] = cap2(line); }
                                            capAll += rowCap[z];
                                        }
                                        bestSec = -1; wantSec = cheap[dir][c];
                                        secDFS(0, 0, 0, 0, rowCap, rowAvail, isF, fixedRow, capAll);
                                        ex[c] = bestSec < 0 ? -100 : bestSec;
                                        sum += ex[c];
                                    }
                                    if (sum < TARGET) dead = true;
                                }
                                exactState = dead ? 0 : 1;  // profile-independent: once per (triple, placement)
                            }
                            if (EXACT && exactState == 0) continue;
                            st.passE++;
                            if (PROP) {
                                if (propState < 0) {
                                    for (int k = 0; k < 4; k++) Fp[k] = F[k];
                                    long long del = 0;
                                    propState = propagate(Fp, P->O, brd, P->H, TARGET, del) ? 1 : 0;
                                    st.propDel += del;
                                    if (!propState) st.propDead++;
                                    for (int k = 0; k < 4; k++) Up[k] = U(Fp[k]);
                                }
                                if (!propState) continue;
                                bool okq = true;
                                for (int k = 0; k < 4; k++) if (s[k] > Up[k]) okq = false;
                                if (!okq) continue;
                                st.passQ++;
                            }
                            if (VDP) {
                                if (!vdpDone) {
                                    Mask* Fv = PROP ? Fp : F;
                                    epX = vectorReach(Fv, P->O, brd, P->H, 0, reachX);
                                    epY = vectorReach(Fv, P->O, brd, P->H, 1, reachY);
                                    vdpDone = true;
                                }
                                int code = vecCode(s);
                                if (reachX[code] != epX || reachY[code] != epY) continue;
                                st.passV++;
                            }
                            Mask* Fuse = PROP ? Fp : F;
                            if (out) {
                                int n = snprintf(buf, sizeof buf, "%d %llx %llx %llx %d\n", P->profLine[q],
                                                 (unsigned long long)X, (unsigned long long)Y, (unsigned long long)Z, ri);
                                lock_guard<mutex> g(mu);
                                fwrite(buf, 1, n, out);
                            }
                            if (COMPLETE) {
                                Comp C; C.P = P;
                                for (int i = 0; i < 3; i++) for (Mask u = brd[i]; u; u &= u - 1) C.pts.push_back({low(u), P->H[i]});
                                int need[4] = {s[0], s[1], s[2], s[3]};
                                if (complete(C, Fuse, need, 0)) {
                                    st.found++;
                                    lock_guard<mutex> g(mu);
                                    printf("FOUND profile_line %d:", P->profLine[q]);
                                    for (auto [c, h] : C.witness) printf(" %d,%d,%d", c / 7, c % 7, h);
                                    printf("\n");
                                    fflush(stdout);
                                }
                            }
                            ps[pi]++;
                        }
                    }
                }
            }
        }
        lock_guard<mutex> g(mu);
        total.passV += st.passV; total.passQ += st.passQ; total.propDead += st.propDead; total.propDel += st.propDel; total.swapSkip += st.swapSkip; total.pairs += st.pairs; total.triples += st.triples; total.tested += st.tested;
        total.passL += st.passL; total.passP += st.passP; total.passE += st.passE; total.found += st.found;
        for (int i = 0; i < 1000; i++) profSurv[i] += ps[i];
    };
    vector<thread> th;
    for (int i = 0; i < threads; i++) th.emplace_back(worker);
    for (auto& t : th) t.join();
    double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("END vdp %d passV %lld prop %d passQ %lld propDead %lld propDel %lld swapSkip %lld reps [%d,%d) pairs %lld triples %lld tested %lld passL %lld passP %lld passE %lld found %lld completion_nodes %lld seconds %.2f\n",
           (int)VDP, total.passV, (int)PROP, total.passQ, total.propDead, total.propDel, total.swapSkip, first, last, total.pairs, total.triples, total.tested, total.passL, total.passP, total.passE, total.found,
           nodesComplete.load(), sec);
    if (out) fclose(out);
    return 0;
}
