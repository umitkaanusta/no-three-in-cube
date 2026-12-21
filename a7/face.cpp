// Layers behind a full face. F is a 14-point board on the face y = 0 (one of
// the canonical boards under the square's symmetries). Layers y = 1 and y = 2
// are boards Y1, Y2 in the same (x, z) coordinates. Collinear triples among
// F, Y1, Y2 with points in three different layers are exactly r = 2q - p
// (p in F, q in Y1, r in Y2); two points in one layer keep the line in that layer.
// For each F, print the largest |Y1| + |Y2| and, for each size of Y1, the
// largest Y2. Exact, no sampling. Usage: face [threads] [d1 d2] (layer heights, default 1 2)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop

Mask image(Mask m, int op) {
    Mask r = 0;
    EACH(i, m) {
        int y = i / N, z = i % N;
        if (op & 1) y = N - 1 - y;
        if (op & 2) z = N - 1 - z;
        if (op & 4) swap(y, z);
        r |= bit(N * y + z);
    }
    return r;
}
bool canonical(Mask m) {
    for (int op = 1; op < 8; op++) if (image(m, op) < m) return false;
    return true;
}

int main(int argc, char **argv) {
    int threads = argc > 1 ? atoi(argv[1]) : 8;
    // Heights of the three layers along y: face at 0, then d1 and d2 (default 1, 2).
    int d1 = argc > 2 ? atoi(argv[2]) : 1, d2 = argc > 3 ? atoi(argv[3]) : 2;
    auto start = chrono::steady_clock::now();
    auto secs = [&] { return chrono::duration<double>(chrono::steady_clock::now() - start).count(); };
    setup();
    vector<Mask> faces;
    for (Mask m : catalogue(2 * N)) if (canonical(m)) faces.push_back(m);
    vector<vector<Mask>> cat(2 * N + 1);
    for (int s = 0; s <= 2 * N; s++) cat[s] = catalogue(s);
    fprintf(stderr, "setup %.1fs, %zu faces\n", secs(), faces.size());
    int overall = 0;
    for (Mask F : faces) {
        // g[s] = largest Y2 over all Y1 of size s; computed from s = 14 down.
        int g[2 * N + 1];
        fill(g, g + 2 * N + 1, -1);
        int best = 0;
        long long calls = 0;
        for (int s = 2 * N; s >= 0 && s + 2 * N > best; s--) {
            atomic<size_t> next{0};
            atomic<int> top{-1};
            atomic<long long> cnt{0};
            vector<thread> pool;
            for (int t = 0; t < threads; t++)
                pool.emplace_back([&] {
                    for (size_t k; (k = next++) < cat[s].size();) {
                        Mask Y1 = cat[s][k], ban = 0;
                        EACH(p, F) EACH(q, Y1) ban |= proj[0][d1][d2][p][q];
                        int cur = top.load();
                        int c = capacity(0, ALL & ~ban, 2 * N, cur + 1);
                        cnt++;
                        while (c > cur && !top.compare_exchange_weak(cur, c)) {}
                    }
                });
            for (auto &t : pool) t.join();
            g[s] = top.load();
            calls += cnt.load();
            best = max(best, s + g[s]);
        }
        overall = max(overall, best);
        printf("F %llx: best %d;", (unsigned long long)F, best);
        for (int s = 2 * N; s >= 0; s--) if (g[s] >= 0) printf(" g(%d)=%d", s, g[s]);
        printf("; %lld capacity calls, %.1fs\n", calls, secs());
        fflush(stdout);
    }
    printf("OVERALL layers at %d,%d behind a full face: max |Y1|+|Y2| = %d, %.1fs\n", d1, d2, overall, secs());
}
