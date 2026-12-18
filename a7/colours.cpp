// Colour-by-colour search versus plane-by-plane search, same pruning.
// Cells are visited in a fixed order; each is included or excluded.
// Pruning: a pair of chosen points blocks the rest of its line; the number of
// points still to come is at most, in each axis direction, the sum over axis
// lines of min(2 - points on it, free undecided cells on it).
//
//   colours N order exhaust target          count sets of size >= target
//   colours N order estimate target probes seed   Knuth estimate of tree size
// order: c = colour classes in turn (parity of x, y, z), p = planes z-major.
// Build: clang++ -std=c++17 -O3 -DN=5 a7/colours.cpp -o build/a7/colours/c5
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <random>
#include <chrono>
#include <numeric>
#include <algorithm>
#ifndef N
#define N 5
#endif
const int C = N * N * N;
int ord[C], pos[C];                 // ord[i] = cell visited i-th; pos = inverse
std::vector<int> through[C][C];     // other cells on the line through two cells
int lineOf[3][C];                   // axis line id of a cell in each direction
int block[C], cnt[3][N * N], chosen[C], nch = 0, target;
long long sets = 0, nodes = 0;

int cell(int x, int y, int z) { return (x * N + y) * N + z; }

void setup(char order) {
    std::vector<int> cells(C);
    std::iota(cells.begin(), cells.end(), 0);
    auto key = [&](int c) {
        int x = c / (N * N), y = c / N % N, z = c % N;
        int col = (x & 1) * 4 + (y & 1) * 2 + (z & 1);
        int plane = z * N * N + x * N + y;
        return order == 'c' ? col * C + plane : plane;
    };
    std::sort(cells.begin(), cells.end(), [&](int a, int b) { return key(a) < key(b); });
    for (int i = 0; i < C; i++) ord[i] = cells[i], pos[cells[i]] = i;
    for (int a = 0; a < C; a++) {
        int ax = a / (N * N), ay = a / N % N, az = a % N;
        lineOf[0][a] = ay * N + az; lineOf[1][a] = ax * N + az; lineOf[2][a] = ax * N + ay;
        for (int b = 0; b < C; b++) {
            if (a == b) continue;
            int bx = b / (N * N), by = b / N % N, bz = b % N;
            int dx = bx - ax, dy = by - ay, dz = bz - az;
            int g = std::gcd(std::gcd(std::abs(dx), std::abs(dy)), std::abs(dz));
            dx /= g; dy /= g; dz /= g;
            for (int s = -1; s <= 1; s += 2)
                for (int k = 1;; k++) {
                    int x = ax + s * k * dx, y = ay + s * k * dy, z = az + s * k * dz;
                    if (x < 0 || y < 0 || z < 0 || x >= N || y >= N || z >= N) break;
                    int c = cell(x, y, z);
                    if (c != b) through[a][b].push_back(c);
                }
        }
    }
}

// Upper bound on points still to come at position i.
int bound(int i) {
    int best = 1 << 30;
    for (int d = 0; d < 3; d++) {
        int avail[N * N] = {0};
        for (int j = i; j < C; j++) if (!block[ord[j]]) avail[lineOf[d][ord[j]]]++;
        int s = 0;
        for (int l = 0; l < N * N; l++) s += std::min(2 - cnt[d][l], avail[l]);
        best = std::min(best, s);
    }
    return best;
}

bool canAdd(int c) {
    if (block[c]) return false;
    for (int d = 0; d < 3; d++) if (cnt[d][lineOf[d][c]] >= 2) return false;
    return true;
}
void add(int c) {
    for (int k = 0; k < nch; k++) for (int r : through[c][chosen[k]]) block[r]++;
    for (int d = 0; d < 3; d++) cnt[d][lineOf[d][c]]++;
    chosen[nch++] = c;
}
void del(int c) {
    nch--;
    for (int d = 0; d < 3; d++) cnt[d][lineOf[d][c]]--;
    for (int k = 0; k < nch; k++) for (int r : through[c][chosen[k]]) block[r]--;
}

void dfs(int i) {
    nodes++;
    if (nch >= target) { sets++; return; }   // only reached with nch == target in practice
    if (i == C || nch + bound(i) < target) return;
    int c = ord[i];
    if (canAdd(c)) { add(c); dfs(i + 1); del(c); }
    dfs(i + 1);
}

// One Knuth probe: returns estimated node count, adds per-depth estimates.
double probe(std::mt19937_64& rng, std::vector<double>& byDepth) {
    double w = 1, total = 0;
    int i = 0, depthAdded[C];
    int nadd = 0;
    while (true) {
        total += w; byDepth[i] += w; nodes++;
        if (nch >= target) { break; }
        if (i == C || nch + bound(i) < target) break;
        int c = ord[i];
        bool inc = canAdd(c);
        // children are tried lazily: a child is a node even if it fails the bound at once
        int k = inc ? 2 : 1;
        bool takeInc = inc && (rng() & 1);
        w *= k;
        if (takeInc) { add(c); depthAdded[nadd++] = c; }
        i++;
    }
    while (nadd) del(depthAdded[--nadd]);
    return total;
}

int main(int argc, char** argv) {
    if (argc < 4) { fprintf(stderr, "usage: order exhaust|estimate target [probes seed]\n"); return 1; }
    char order = argv[1][0];
    target = atoi(argv[3]);
    setup(order);
    auto t0 = std::chrono::steady_clock::now();
    if (!strcmp(argv[2], "exhaust")) {
        dfs(0);
        double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        printf("N %d order %c target %d sets %lld nodes %lld secs %.2f\n", N, order, target, sets, nodes, s);
    } else {
        long long probes = atoll(argv[4]);
        std::mt19937_64 rng(atoll(argv[5]));
        std::vector<double> byDepth(C + 1, 0);
        double sum = 0, sum2 = 0;
        for (long long p = 0; p < probes; p++) { double e = probe(rng, byDepth); sum += e; sum2 += e * e; }
        double mean = sum / probes, sd = std::sqrt(std::max(0.0, sum2 / probes - mean * mean));
        double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        printf("N %d order %c target %d probes %lld estNodes %.3e se %.2e secs %.1f estCPUs %.3e\n", N, order, target, probes,
               mean, sd / std::sqrt((double)probes), s, mean * s / nodes);
    }
}
