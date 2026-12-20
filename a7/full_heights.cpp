// Independent check: how many slices of an n^3 legal set can be full
// (2n points)? For every set of K heights, search for full boards at those
// heights with no collinear triple across any three of them (any spacing).
// Reads the full-board catalogue (16-byte masks, cell = row*n + col),
// re-verifies each board, and prints which K-sets admit an assignment.
//
//   full_heights N BOARDS K
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;
using M = __uint128_t;
static int n;
static vector<M> B;
static vector<vector<int>> pts;  // cells of each board
static long long nodes;

static bool legal_full(M m) {
    vector<int> c;
    for (int i = 0; i < n * n; i++) if ((m >> i) & 1) c.push_back(i);
    if ((int)c.size() != 2 * n) return false;
    for (size_t a = 0; a < c.size(); a++)
        for (size_t b = a + 1; b < c.size(); b++)
            for (size_t d = b + 1; d < c.size(); d++) {
                long x1 = c[a] / n, y1 = c[a] % n, x2 = c[b] / n, y2 = c[b] % n,
                     x3 = c[d] / n, y3 = c[d] % n;
                if ((x2 - x1) * (y3 - y1) == (y2 - y1) * (x3 - x1)) return false;
            }
    return true;
}

// Cells at height h hit by lines through a point of board P at height a
// and a point of board Q at height b.
static M ban(int P, int a, int Q, int b, int h) {
    M r = 0;
    int d = b - a;
    for (int p : pts[P])
        for (int q : pts[Q]) {
            long x = (long)(p / n) * (b - h) + (long)(q / n) * (h - a);
            long y = (long)(p % n) * (b - h) + (long)(q % n) * (h - a);
            if (x % d || y % d) continue;
            x /= d; y /= d;
            if (x >= 0 && y >= 0 && x < n && y < n) r |= M(1) << (x * n + y);
        }
    return r;
}

static vector<int> H, chosen;
static bool extend(size_t k) {
    nodes++;
    if (k == H.size()) return true;
    M bad = 0;
    for (size_t i = 0; i < k; i++)
        for (size_t j = i + 1; j < k; j++)
            bad |= ban(chosen[i], H[i], chosen[j], H[j], H[k]);
    for (int D = 0; D < (int)B.size(); D++)
        if (!(B[D] & bad)) {
            chosen[k] = D;
            if (extend(k + 1)) return true;
        }
    return false;
}

// Same search, with the first three levels done by a table: T[c] holds the
// cells at H[2] on lines through a point of board chosen[0] (at H[0]) and
// cell c (at H[1]). Needs H.size() >= 3.
static bool search() {
    vector<M> T(n * n);
    for (int A = 0; A < (int)B.size(); A++) {
        chosen[0] = A;
        for (int c = 0; c < n * n; c++) {
            M r = 0;
            int a = H[0], b = H[1], h = H[2], d = b - a;
            for (int p : pts[A]) {
                long x = (long)(p / n) * (b - h) + (long)(c / n) * (h - a);
                long y = (long)(p % n) * (b - h) + (long)(c % n) * (h - a);
                if (x % d || y % d) continue;
                x /= d; y /= d;
                if (x >= 0 && y >= 0 && x < n && y < n) r |= M(1) << (x * n + y);
            }
            T[c] = r;
        }
        for (int Bq = 0; Bq < (int)B.size(); Bq++) {
            chosen[1] = Bq;
            M bad = 0;
            for (int q : pts[Bq]) bad |= T[q];
            for (int C = 0; C < (int)B.size(); C++)
                if (!(B[C] & bad)) {
                    chosen[2] = C;
                    nodes++;
                    if (extend(3)) return true;
                }
        }
    }
    return false;
}

int main(int argc, char** argv) {
    if (argc != 4) return 1;
    n = atoi(argv[1]);
    int K = atoi(argv[3]);
    FILE* f = fopen(argv[2], "rb");
    M x;
    while (fread(&x, 16, 1, f) == 1) B.push_back(x);
    fclose(f);
    for (M m : B) {
        if (!legal_full(m)) { fprintf(stderr, "bad board\n"); return 2; }
        vector<int> c;
        for (int i = 0; i < n * n; i++) if ((m >> i) & 1) c.push_back(i);
        pts.push_back(c);
    }
    fprintf(stderr, "n %d: %zu full boards verified\n", n, B.size());
    int feasible = 0, total = 0;
    for (int s = 0; s < (1 << n); s++) {
        if (__builtin_popcount(s) != K) continue;
        total++;
        // Order: a three-term progression first if present, else
        // an adjacent pair first (strongest secants).
        H.clear();
        for (int a = 0; a < n && H.empty(); a++)
            for (int dd = 1; a + 2 * dd < n; dd++)
                if ((s >> a & 1) && (s >> (a + dd) & 1) && (s >> (a + 2 * dd) & 1)) {
                    H = {a, a + dd, a + 2 * dd};
                    break;
                }
        if (H.empty())
            for (int h = 0; h + 1 < n; h++)
                if ((s >> h & 1) && (s >> (h + 1) & 1)) { H = {h, h + 1}; break; }
        for (int h = 0; h < n; h++)
            if ((s >> h & 1) && find(H.begin(), H.end(), h) == H.end()) H.push_back(h);
        chosen.assign(K, -1);
        bool ok = K >= 3 ? search() : extend(0);
        feasible += ok;
        if (ok) {
            printf("feasible");
            for (int h : H) printf(" %d", h);
            puts("");
            if (const char* dir = getenv("DUMP")) {
                // Write the stacked full slices as a point file for verify.py.
                char name[512];
                snprintf(name, sizeof name, "%s/n%d-K%d-%d.txt", dir, n, K, s);
                FILE* o = fopen(name, "w");
                fprintf(o, "# full slices at heights");
                for (int h : H) fprintf(o, " %d", h);
                fprintf(o, "\n%d\n", n);
                for (int i = 0; i < K; i++)
                    for (int c : pts[chosen[i]]) fprintf(o, "%d %d %d\n", H[i], c / n, c % n);
                fclose(o);
            }
        }
    }
    printf("n %d K %d: %d of %d height sets feasible, %lld nodes\n", n, K, feasible, total, nodes);
}
