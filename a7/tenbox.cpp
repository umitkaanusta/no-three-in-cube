// Ten-point boxes, step 1 of agenda item 5. A Cartesian box takes three levels on each
// axis (any three of 0..6, not necessarily adjacent), giving 27 grid points at their
// real coordinates. A pattern is a subset with no three collinear at any slope
// (collinearity is intrinsic to the points, so it does not depend on the rest of the
// cube). For each box up to the 48 symmetries of the cube (axis permutations and
// reflections i -> 6-i) we count legal subsets by size and report sizes >= MIN.
// Counts are labelled subsets of the box; the orbit size of each box class is printed.
// Usage: tenbox [MIN=10]   prints one line per box class, then totals.
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <set>
#include <vector>
using namespace std;
typedef array<int,3> T3;
vector<T3> triples;               // all 35 level triples
int MIN = 10;
int P[27][3];                     // box points
vector<unsigned> lines;           // collinear triples as 27-bit masks
unsigned forbid[27][27];          // forbid[a][b]: points completing a line with a,b
long long cnt[28];
void dfs(int k, unsigned chosen, int n, unsigned bad) {
    // remaining candidates: points >= k not in chosen, not forbidden
    unsigned avail = 0;
    for (int i = k; i < 27; i++) if (!(bad >> i & 1)) avail |= 1u << i;
    if (n + __builtin_popcount(avail) < MIN) return;
    if (n >= MIN) cnt[n]++;
    for (int i = k; i < 27; i++) {
        if (bad >> i & 1) continue;
        unsigned nb = bad;
        for (unsigned c = chosen; c; c &= c - 1) nb |= forbid[__builtin_ctz(c)][i];
        dfs(i + 1, chosen | 1u << i, n + 1, nb);
    }
}
int main(int argc, char** argv) {
    if (argc > 1) MIN = atoi(argv[1]);
    for (int a = 0; a < 7; a++) for (int b = a + 1; b < 7; b++) for (int c = b + 1; c < 7; c++) triples.push_back({a, b, c});
    // symmetry group: axis permutation s, reflection mask r
    auto refl = [](T3 t) { T3 u = {6 - t[2], 6 - t[1], 6 - t[0]}; return u; };
    set<array<T3,3>> seen;
    long long total[28] = {}, classes = 0, placements = 0;
    int perm[6][3] = {{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
    for (auto& X : triples) for (auto& Y : triples) for (auto& Z : triples) {
        array<T3,3> b = {X, Y, Z};
        array<T3,3> best = b; set<array<T3,3>> orbit;
        for (auto& pm : perm) for (int r = 0; r < 8; r++) {
            array<T3,3> c;
            for (int d = 0; d < 3; d++) { T3 t = b[pm[d]]; c[d] = (r >> d & 1) ? refl(t) : t; }
            orbit.insert(c); best = min(best, c);
        }
        placements++;
        if (best != b) continue;
        classes++;
        int k = 0;
        for (int i : X) for (int j : Y) for (int l : Z) { P[k][0] = i; P[k][1] = j; P[k][2] = l; k++; }
        lines.clear();
        for (int a = 0; a < 27; a++) for (int c = 0; c < 27; c++) forbid[a][c] = 0;
        for (int a = 0; a < 27; a++) for (int c = a + 1; c < 27; c++) for (int e = c + 1; e < 27; e++) {
            long u[3], v[3];
            for (int d = 0; d < 3; d++) { u[d] = P[c][d] - P[a][d]; v[d] = P[e][d] - P[a][d]; }
            if (u[1]*v[2] - u[2]*v[1] == 0 && u[2]*v[0] - u[0]*v[2] == 0 && u[0]*v[1] - u[1]*v[0] == 0) {
                lines.push_back(1u << a | 1u << c | 1u << e);
                forbid[a][c] |= 1u << e; forbid[c][a] |= 1u << e;
                forbid[a][e] |= 1u << c; forbid[e][a] |= 1u << c;
                forbid[c][e] |= 1u << a; forbid[e][c] |= 1u << a;
            }
        }
        for (auto& x : cnt) x = 0;
        dfs(0, 0, 0, 0);
        int mx = 0; for (int s = 27; s >= MIN; s--) if (cnt[s]) { mx = s; break; }
        printf("box %d%d%d %d%d%d %d%d%d orbit %zu lines %zu max %d |", X[0],X[1],X[2],Y[0],Y[1],Y[2],Z[0],Z[1],Z[2], orbit.size(), lines.size(), mx);
        for (int s = MIN; s <= 27; s++) if (cnt[s]) { printf(" %d:%lld", s, cnt[s]); total[s] += cnt[s] * (long long)orbit.size(); }
        printf("\n"); fflush(stdout);
    }
    printf("placements %lld classes %lld\nlabelled patterns over all placements:", placements, classes);
    for (int s = MIN; s <= 27; s++) if (total[s]) printf(" %d:%lld", s, total[s]);
    printf("\n");
}
