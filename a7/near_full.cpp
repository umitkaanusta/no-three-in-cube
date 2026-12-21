// Enumerate every legal n x n board (no three collinear) with exactly 2n-j
// points, n <= 11. Writes 16-byte masks, cell = row*n + col, the format of
// build/boards{9,10,11}. Each row and column holds at most two points, so
// the row deficits (2 - row count) sum to j.
//
//   near_full N J OUT
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
using M = __uint128_t;
static M bit(int i) { return M(1) << i; }
static int low(M m) { return (uint64_t)m ? __builtin_ctzll((uint64_t)m) : 64 + __builtin_ctzll((uint64_t)(m >> 64)); }
#define EACH(i, s) for (M t##i = (s), i; t##i && ((i = low(t##i)), true); t##i &= t##i - 1)
static int n, J;
static M line[121][121], rowmask[11];
static vector<M> out;
static long long nodes;

// r: current row; chosen: board; ban: cells on a line through two chosen
// cells; left: deficit still allowed; colc: column counts.
static void rec(int r, M chosen, M ban, int left, int* colc) {
    nodes++;
    if (r == n) { if (left == 0) out.push_back(chosen); return; }
    M avail = rowmask[r] & ~ban;
    for (int c = 0; c < n; c++) if (colc[c] >= 2) avail &= ~bit(r * n + c);
    // Two points in this row.
    EACH(a, avail) {
        M ban1 = ban;
        EACH(p, chosen) ban1 |= line[p][a];
        M avail2 = avail & ~ban1 & ~(bit(a + 1) - 1);  // b > a
        EACH(b, avail2) {
            M ban2 = ban1;
            EACH(p, chosen) ban2 |= line[p][b];
            ban2 |= line[a][b];
            colc[a % n]++; colc[b % n]++;
            rec(r + 1, chosen | bit(a) | bit(b), ban2, left, colc);
            colc[a % n]--; colc[b % n]--;
        }
    }
    if (left >= 1)
        EACH(a, avail) {
            M ban1 = ban;
            EACH(p, chosen) ban1 |= line[p][a];
            colc[a % n]++;
            rec(r + 1, chosen | bit(a), ban1, left - 1, colc);
            colc[a % n]--;
        }
    if (left >= 2) rec(r + 1, chosen, ban, left - 2, colc);
}

int main(int argc, char** argv) {
    if (argc != 4) return 1;
    n = atoi(argv[1]); J = atoi(argv[2]);
    int nn = n * n;
    for (int i = 0; i < nn; i++) {
        rowmask[i / n] |= bit(i);
        for (int j = 0; j < nn; j++) {
            if (i == j) continue;
            for (int k = 0; k < nn; k++)
                if (k != i && k != j &&
                    (i / n - j / n) * (j % n - k % n) == (i % n - j % n) * (j / n - k / n))
                    line[i][j] |= bit(k);
        }
    }
    int colc[11] = {};
    rec(0, 0, 0, J, colc);
    printf("n=%d size=%d boards=%zu nodes=%lld\n", n, 2 * n - J, out.size(), nodes);
    FILE* f = fopen(argv[3], "wb");
    fwrite(out.data(), 16, out.size(), f);
    fclose(f);
}
