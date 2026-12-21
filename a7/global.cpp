// Plane board lists for the global-shortage pilot (CC_GLOBAL.md).
// Reads SNAP lines (budget.cpp -DSNAP) on stdin. For each node and each
// of the 3N coordinate planes print a valid total cap c, the floor
// max(fixed, c - s) with s the slack of its axis, and either the complete
// list of legal boards of sizes floor..c containing the plane's fixed
// points inside fixed|free, or TRUNC when more than LIMIT boards exist.
// Plane coordinates: x plane h cell N*y+z, y plane j cell N*x+z,
// z plane k cell N*x+y. Caps: x planes use test()'s cap, y planes ycap,
// z planes zcap, each reduced to the exact largest legal board.
//
//   global < snaps > lists        LIMIT=512 by default
#define PERP_LIBRARY
#include "perpplane.cpp"
#include <iostream>
#include <sstream>

int main() {
    setup();
    const long limit = getenv("LIMIT") ? atol(getenv("LIMIT")) : 512;
    string text;
    while (getline(cin, text)) {
        istringstream in(text);
        string tag, t;
        long id, parent, probe;
        int depth, goal, J, slack, done, zcap;
        size_t fanout;
        double w;
        in >> tag;
        if (tag != "SNAP") continue;
        in >> id >> parent >> probe >> depth >> fanout >> goal >> J >> slack >> done >> zcap >> w;
        unsigned long long S[N], F[N];
        int C[N], X[N], Y[N];
        auto read = [&](const char *want, auto *a) {
            in >> t;
            if (t != want) abort();
            for (int x = 0; x < N; x++) in >> a[x];
        };
        read("S", S), read("F", F), read("C", C), read("X", X), read("Y", Y);
        if (!in) abort();
        auto t0 = chrono::steady_clock::now();
        printf("NODE %ld\n", id);
        // fixed/free boards for all planes, axis 0..2
        Mask fixed[3][N]{}, avail[3][N]{};
        for (int x = 0; x < N; x++) {
            if ((S[x] & F[x]) || (S[x] | F[x]) >> CELLS) abort();
            if ((done >> x & 1) && F[x]) abort();
            for (int which = 0; which < 2; which++)
                EACH(i, which ? F[x] : S[x]) {
                    int y = i / N, z = i % N;
                    Mask(&m)[3][N] = which ? avail : fixed;
                    m[0][x] |= bit(N * y + z);
                    m[1][y] |= bit(N * x + z);
                    m[2][z] |= bit(N * x + y);
                }
        }
        int cap[3][N], sum[3]{};
        for (int a = 0; a < 3; a++)
            for (int k = 0; k < N; k++) {
                Mask f = avail[a][k];
                EACH(p, fixed[a][k]) EACH(q, fixed[a][k] & (bit(p) - 1)) f &= ~line[p][q];
                avail[a][k] = f;
                int ceil = a == 0 ? C[k] : a == 1 ? Y[k] : zcap;
                if (a == 0 && (done >> k & 1)) ceil = pop(fixed[a][k]);
                cap[a][k] = max(capacity(fixed[a][k], f, ceil, pop(fixed[a][k])), pop(fixed[a][k]) - 1);
                sum[a] += cap[a][k];
            }
        for (int a = 0; a < 3; a++) {
            int s = sum[a] - goal;
            for (int k = 0; k < N; k++) {
                int c = cap[a][k], lo = max(pop(fixed[a][k]), c - s);
                vector<Mask> boards;
                bool trunc = false;
                auto take = [&](Mask m) {
                    if ((long)boards.size() >= limit) return trunc = true;
                    boards.push_back(m);
                    return false;
                };
                for (int v = c; v >= lo && !trunc; v--) fill_rows(avail[a][k], fixed[a][k], FULL, 2 * N - v, take);
                printf("PL %d %d %d %d %d %llu %llu %s %zu", a, k, c, lo, s, (unsigned long long)fixed[a][k],
                       (unsigned long long)avail[a][k], trunc ? "TRUNC" : "LIST", trunc ? size_t(0) : boards.size());
                if (!trunc)
                    for (Mask m : boards) printf(" %llu", (unsigned long long)m);
                puts("");
            }
        }
        printf("END %ld %.4f\n", id, chrono::duration<double>(chrono::steady_clock::now() - t0).count());
        fflush(stdout);
    }
}
