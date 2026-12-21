// Independent checker for r12.cpp.  Shares no code with it.
//
// Geometry: 343 cells (row x, column y, height z), index 49*z + 7*x + y.
// Lines through two cells are built by stepping the primitive direction
// (displacement divided by the gcd of its coordinates).  A 13-board list is
// generated cell by cell with a cross-product collinearity test.
//
// Modes
//   replay PROFILES SURVIVORS [stride offset]
//       Exact point-level completion of each listed start: the three fixed
//       boards plus every open layer filled to its profile size.  Branches
//       include/exclude on single cells with per-layer row/column and
//       vertical-line capacities.  Prints and verifies any completion.
//   triples RATIO_A RATIO_B rep...
//       Count compatible triples (X = rep-th canonical 13-board at height 0,
//       Z at height A+B, Y at height A) by brute-force cross products.
//   random PROFILES seed count
//       Random compatible triples and assigned profiles, solved exactly
//       with no section filter (a check on r12's early rejections).
//   plant seed
//       Build a planted instance: a random compatible 1:2 triple, greedily
//       completed to a legal set.  Prints its profile line and the masks.
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <array>
#include <bitset>
#include <string>
#include <fstream>
#include <sstream>
#include <random>
#include <algorithm>
#include <numeric>
using namespace std;
typedef bitset<343> Cells;
typedef uint64_t u64;

static int cellOf(int x, int y, int z) { return 49 * z + 7 * x + y; }
static Cells third[343][343];

static void buildLines() {
    for (int i = 0; i < 343; i++)
        for (int j = 0; j < 343; j++) {
            if (i == j) continue;
            int z1 = i / 49, x1 = i % 49 / 7, y1 = i % 7, z2 = j / 49, x2 = j % 49 / 7, y2 = j % 7;
            int dx = x2 - x1, dy = y2 - y1, dz = z2 - z1;
            int g = gcd(gcd(abs(dx), abs(dy)), abs(dz));
            dx /= g; dy /= g; dz /= g;
            int x = x1, y = y1, z = z1;
            while (x - dx >= 0 && x - dx < 7 && y - dy >= 0 && y - dy < 7 && z - dz >= 0 && z - dz < 7) {
                x -= dx; y -= dy; z -= dz;
            }
            for (; x >= 0 && x < 7 && y >= 0 && y < 7 && z >= 0 && z < 7; x += dx, y += dy, z += dz) {
                int c = cellOf(x, y, z);
                if (c != i && c != j) third[i][j].set(c);
            }
        }
}

static bool collinear2(int a, int b, int c) {  // planar cells 0..48
    int ax = a / 7, ay = a % 7, bx = b / 7, by = b % 7, cx = c / 7, cy = c % 7;
    return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax) == 0;
}
static vector<u64> b13;
static void gen13(int c, u64 used, int n, vector<int>& pts) {
    if (n == 13) { b13.push_back(used); return; }
    if (c == 49 || n + (49 - c) < 13) return;
    // capacity: rows c/7.. at most 2 each
    int rowsLeft = 6 - c / 7;
    int inRow = 0;
    for (int p : pts) if (p / 7 == c / 7) inRow++;
    if (n + (2 - inRow) + 2 * rowsLeft < 13) return;
    bool ok = inRow < 2;
    for (size_t i = 0; ok && i < pts.size(); i++)
        for (size_t j = i + 1; ok && j < pts.size(); j++)
            if (collinear2(pts[i], pts[j], c)) ok = false;
    if (ok) {
        pts.push_back(c);
        gen13(c + 1, used | (u64(1) << c), n + 1, pts);
        pts.pop_back();
    }
    gen13(c + 1, used, n, pts);
}
static u64 tr(u64 m, int t) {
    u64 r = 0;
    for (int c = 0; c < 49; c++)
        if (m >> c & 1) {
            int x = c / 7, y = c % 7;
            if (t & 1) swap(x, y);
            if (t & 2) x = 6 - x;
            if (t & 4) y = 6 - y;
            r |= u64(1) << (7 * x + y);
        }
    return r;
}

struct Prof { int h, a; int size[7]; };
static vector<Prof> readProfiles(const char* path) {
    vector<Prof> v;
    ifstream in(path);
    string line;
    while (getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream ss(line);
        Prof p;
        ss >> p.h >> p.a;
        for (int i = 0; i < 7; i++) ss >> p.size[i];
        v.push_back(p);
    }
    return v;
}

// ---------------- exact point-level completion -----------------
struct Solver {
    int need[7];       // remaining points needed per height (0 for fixed heights)
    bool open[7];
    long long nodes = 0, limit = -1;
    vector<int> chosen;
    vector<int> found;
    bool aborted = false;

    // capacity bound for height z: min over row and column sums of
    // min(2 - chosen in line, available in line)
    int cap(const Cells& A, int z, const int* rowUsed, const int* colUsed) {
        int r = 0, c = 0;
        for (int i = 0; i < 7; i++) {
            int ar = 0, ac = 0;
            for (int j = 0; j < 7; j++) { ar += A[cellOf(i, j, z)]; ac += A[cellOf(j, i, z)]; }
            r += min(2 - rowUsed[7 * z + i], ar);
            c += min(2 - colUsed[7 * z + i], ac);
        }
        return min(r, c);
    }
    bool dfs(Cells A, int* rowUsed, int* colUsed, int* vertUsed) {
        if (limit >= 0 && ++nodes > limit) { aborted = true; return false; }
        if (limit < 0) ++nodes;
        int total = 0;
        for (int z = 0; z < 7; z++) if (open[z]) {
            if (need[z] == 0) { for (int q = 0; q < 49; q++) A.reset(49 * z + q); continue; }
            total += need[z];
        }
        if (total == 0) { found = chosen; return true; }
        // vertical lines bound
        int vcap = 0;
        for (int q = 0; q < 49; q++) {
            int av = 0;
            for (int z = 0; z < 7; z++) av += A[49 * z + q];
            vcap += min(2 - vertUsed[q], av);
        }
        if (vcap < total) return false;
        int bestZ = -1, bestSlack = 1 << 30;
        for (int z = 0; z < 7; z++) if (open[z] && need[z] > 0) {
            int u = cap(A, z, rowUsed, colUsed);
            if (u < need[z]) return false;
            if (u - need[z] < bestSlack) { bestSlack = u - need[z]; bestZ = z; }
        }
        // branch cell: in bestZ, the available cell in the row with fewest available cells
        int cell = -1, fewest = 99;
        for (int i = 0; i < 7; i++) {
            int ar = 0, first = -1;
            for (int j = 0; j < 7; j++) if (A[cellOf(i, j, bestZ)]) { ar++; if (first < 0) first = cellOf(i, j, bestZ); }
            if (ar && ar < fewest) { fewest = ar; cell = first; }
        }
        if (cell < 0) return false;
        // include
        {
            Cells B = A;
            B.reset(cell);
            for (int p : chosen) B &= ~third[cell][p];
            int z = cell / 49, x = cell % 49 / 7, y = cell % 7;
            rowUsed[7 * z + x]++; colUsed[7 * z + y]++; vertUsed[cell % 49]++;
            if (rowUsed[7 * z + x] == 2) for (int j = 0; j < 7; j++) B.reset(cellOf(x, j, z));
            if (colUsed[7 * z + y] == 2) for (int j = 0; j < 7; j++) B.reset(cellOf(j, y, z));
            if (vertUsed[cell % 49] == 2) for (int w = 0; w < 7; w++) B.reset(49 * w + cell % 49);
            need[z]--;
            chosen.push_back(cell);
            bool r = dfs(B, rowUsed, colUsed, vertUsed);
            chosen.pop_back();
            need[z]++;
            rowUsed[7 * z + x]--; colUsed[7 * z + y]--; vertUsed[cell % 49]--;
            if (r || aborted) return r;
        }
        // exclude
        A.reset(cell);
        return dfs(A, rowUsed, colUsed, vertUsed);
    }
    // fixed: three boards at heights H[0..2]; sizes: profile sizes for all heights
    bool run(const u64* boards, const int* H, const int* sizes) {
        chosen.clear(); found.clear(); nodes = 0; aborted = false;
        int rowUsed[49] = {}, colUsed[49] = {}, vertUsed[49] = {};
        for (int z = 0; z < 7; z++) { open[z] = true; need[z] = sizes[z]; }
        for (int i = 0; i < 3; i++) {
            open[H[i]] = false; need[H[i]] = 0;
            for (int q = 0; q < 49; q++) if (boards[i] >> q & 1) {
                chosen.push_back(49 * H[i] + q);
                rowUsed[7 * H[i] + q / 7]++; colUsed[7 * H[i] + q % 7]++; vertUsed[q]++;
            }
        }
        Cells A;
        for (int z = 0; z < 7; z++) if (open[z]) for (int q = 0; q < 49; q++) A.set(49 * z + q);
        for (size_t i = 0; i < chosen.size(); i++)
            for (size_t j = i + 1; j < chosen.size(); j++) A &= ~third[chosen[i]][chosen[j]];
        for (int q = 0; q < 49; q++) if (vertUsed[q] >= 2) for (int z = 0; z < 7; z++) A.reset(49 * z + q);
        return dfs(A, rowUsed, colUsed, vertUsed);
    }
};

static bool legal(const vector<int>& pts) {
    for (size_t i = 0; i < pts.size(); i++)
        for (size_t j = i + 1; j < pts.size(); j++)
            for (size_t k = j + 1; k < pts.size(); k++) {
                int a = pts[i], b = pts[j], c = pts[k];
                int ax = a % 49 / 7, ay = a % 7, az = a / 49;
                int ux = b % 49 / 7 - ax, uy = b % 7 - ay, uz = b / 49 - az;
                int vx = c % 49 / 7 - ax, vy = c % 7 - ay, vz = c / 49 - az;
                if (uy * vz - uz * vy == 0 && uz * vx - ux * vz == 0 && ux * vy - uy * vx == 0) return false;
            }
    return true;
}
static void printSet(const vector<int>& pts) {
    for (int c : pts) printf(" %d%d%d", c % 49 / 7, c % 7, c / 49);
    printf("\n");
}

static void prepare(vector<u64>& reps) {
    buildLines();
    vector<int> pts;
    gen13(0, 0, 0, pts);
    sort(b13.begin(), b13.end());
    assert(b13.size() == 15532);
    for (u64 m : b13) {
        bool k = true;
        for (int t = 1; t < 8; t++) if (tr(m, t) < m) k = false;
        if (k) reps.push_back(m);
    }
    assert(reps.size() == 1954);
}
static bool compatible(u64 X, u64 Y, u64 Z, int A, int B) {
    // X at 0, Y at A, Z at A+B: no collinear triple with one point per board
    for (int i = 0; i < 49; i++) if (X >> i & 1)
        for (int k = 0; k < 49; k++) if (Z >> k & 1) {
            int a = cellOf(i / 7, i % 7, 0), c = cellOf(k / 7, k % 7, A + B);
            for (int j = 0; j < 49; j++) if (Y >> j & 1)
                if (third[a][c][cellOf(j / 7, j % 7, A)]) return false;
        }
    return true;
}

static int RA = 1, RB = 2;
int main(int argc, char** argv) {
    if (argc < 2) return 1;
    if (getenv("RATIO")) sscanf(getenv("RATIO"), "%d:%d", &RA, &RB);
    string mode = argv[1];
    vector<u64> reps;
    prepare(reps);
    if (mode == "triples") {
        int A = atoi(argv[2]), B = atoi(argv[3]);
        for (int i = 4; i < argc; i++) {
            int r = atoi(argv[i]);
            u64 X = reps[r];
            long long n = 0;
            // fast prefilter by midpoint ban using the line table, then full check
            for (u64 Z : b13) {
                Cells ban;
                for (int a = 0; a < 49; a++) if (X >> a & 1)
                    for (int c = 0; c < 49; c++) if (Z >> c & 1)
                        ban |= third[cellOf(a / 7, a % 7, 0)][cellOf(c / 7, c % 7, A + B)];
                u64 bm = 0;
                for (int q = 0; q < 49; q++) if (ban[cellOf(q / 7, q % 7, A)]) bm |= u64(1) << q;
                for (u64 Y : b13) if (!(Y & bm)) n++;
            }
            printf("rep %d triples %lld\n", r, n);
            fflush(stdout);
        }
        return 0;
    }
    if (mode == "replay") {
        auto profs = readProfiles(argv[2]);
        ifstream in(argv[3]);
        long long stride = argc > 4 ? atoll(argv[4]) : 1, offset = argc > 5 ? atoll(argv[5]) : 0;
        string line;
        long long idx = 0, done = 0, found = 0, nodes = 0;
        Solver S;
        while (getline(in, line)) {
            if (idx++ % stride != offset) continue;
            int pl, ri;
            char xs[32], ys[32], zs[32];
            if (sscanf(line.c_str(), "%d %31s %31s %31s %d", &pl, xs, ys, zs, &ri) != 5) continue;
            u64 B[3] = {strtoull(xs, 0, 16), strtoull(ys, 0, 16), strtoull(zs, 0, 16)};
            // profile lines are 1-based line numbers in the file (no comments in it)
            const Prof& p = profs[pl - 1];
            int H[3] = {p.h, p.h + RA * p.a, p.h + (RA + RB) * p.a};
            assert(B[0] == reps[ri]);
            assert(compatible(B[0], B[1], B[2], RA, RB));
            bool r = S.run(B, H, p.size);
            nodes += S.nodes;
            done++;
            if (r) {
                found++;
                assert(legal(S.found));
                printf("FOUND %d", (int)S.found.size());
                printSet(S.found);
            }
        }
        printf("REPLAY starts %lld found %lld nodes %lld\n", done, found, nodes);
        return 0;
    }
    if (mode == "random") {
        auto profs = readProfiles(argv[2]);
        mt19937_64 rng(atoll(argv[3]));
        long long count = atoll(argv[4]), found = 0, nodes = 0, done = 0;
        Solver S;
        while (done < count) {
            u64 X = reps[rng() % reps.size()], Z = b13[rng() % b13.size()];
            vector<u64> mids;
            for (u64 Y : b13) if (compatible(X, Y, Z, RA, RB)) mids.push_back(Y);
            if (mids.empty()) continue;
            u64 Y = mids[rng() % mids.size()];
            const Prof& p = profs[rng() % profs.size()];
            u64 B[3] = {X, Y, Z};
            int H[3] = {p.h, p.h + RA * p.a, p.h + (RA + RB) * p.a};
            bool r = S.run(B, H, p.size);
            nodes += S.nodes;
            done++;
            if (r) { found++; assert(legal(S.found)); printf("FOUND"); printSet(S.found); }
        }
        printf("RANDOM starts %lld found %lld nodes %lld\n", done, found, nodes);
        return 0;
    }
    if (mode == "rep") {
        // every compatible triple of one rep, every profile: exact, no filters
        auto profs = readProfiles(argv[2]);
        int r = atoi(argv[3]);
        u64 X = reps[r];
        long long found = 0, nodes = 0, done = 0;
        Solver S;
        for (u64 Z : b13) {
          Cells ban;
          for (int a = 0; a < 49; a++) if (X >> a & 1)
            for (int c = 0; c < 49; c++) if (Z >> c & 1)
              ban |= third[cellOf(a / 7, a % 7, 0)][cellOf(c / 7, c % 7, RA + RB)];
          u64 bm = 0;
          for (int q = 0; q < 49; q++) if (ban[cellOf(q / 7, q % 7, RA)]) bm |= u64(1) << q;
          for (u64 Y : b13) {
            if (Y & bm) continue;
            assert(compatible(X, Y, Z, RA, RB));
            for (auto& p : profs) {
                u64 B[3] = {X, Y, Z};
                int H[3] = {p.h, p.h + RA * p.a, p.h + (RA + RB) * p.a};
                bool ok = S.run(B, H, p.size);
                nodes += S.nodes; done++;
                if (ok) { found++; assert(legal(S.found)); }
            }
          }
        }
        printf("REP %d starts %lld found %lld nodes %lld\n", r, done, found, nodes);
        return 0;
    }
    if (mode == "plant") {
        mt19937_64 rng(atoll(argv[2]));
        int h = argc > 3 ? atoi(argv[3]) : 0, a = argc > 4 ? atoi(argv[4]) : 1;
        int H[3] = {h, h + RA * a, h + (RA + RB) * a};
        int best = 0;
        for (int trial = 0; trial < 200; trial++) {
            u64 X = reps[rng() % reps.size()], Z = b13[rng() % b13.size()];
            vector<u64> mids;
            for (u64 Y : b13) if (compatible(X, Y, Z, RA, RB)) mids.push_back(Y);
            if (mids.empty()) continue;
            u64 Y = mids[rng() % mids.size()];
            u64 B[3] = {X, Y, Z};
            vector<int> pts;
            for (int i = 0; i < 3; i++) for (int q = 0; q < 49; q++) if (B[i] >> q & 1) pts.push_back(49 * H[i] + q);
            Cells A;
            for (int z = 0; z < 7; z++) if (z != H[0] && z != H[1] && z != H[2]) for (int q = 0; q < 49; q++) A.set(49 * z + q);
            for (size_t i = 0; i < pts.size(); i++) for (size_t j = i + 1; j < pts.size(); j++) A &= ~third[pts[i]][pts[j]];
            vector<int> order;
            for (int c = 0; c < 343; c++) if (A[c]) order.push_back(c);
            shuffle(order.begin(), order.end(), rng);
            for (int c : order) {
                if (!A[c]) continue;
                // keep each open layer at most 13 so the ceiling-13 axis holds
                int z = c / 49, inz = 0;
                for (int p : pts) if (p / 49 == z) inz++;
                if (inz >= 13) continue;
                pts.push_back(c);
                for (size_t i = 0; i + 1 < pts.size(); i++) A &= ~third[c][pts[i]];
                A.reset(c);
            }
            if ((int)pts.size() > best) {
                best = pts.size();
                assert(legal(pts));
                int sz[7] = {};
                for (int p : pts) sz[p / 49]++;
                printf("PLANT size %d rep %d profile %d %d", best, (int)(find(reps.begin(), reps.end(), X) - reps.begin()), h, a);
                for (int z = 0; z < 7; z++) printf(" %d", sz[z]);
                printf(" masks %llx %llx %llx set", (unsigned long long)X, (unsigned long long)Y, (unsigned long long)Z);
                printSet(pts);
                fflush(stdout);
            }
        }
        return 0;
    }
    return 1;
}
