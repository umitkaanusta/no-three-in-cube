// Split any legal set by its largest coordinate plane M (over all three axes).
// Rotate a largest plane A into x and reflect x so its height a is at most
// (N-1)/2. Normalize A under the eight symmetries of the square (they fix
// every x height). B is a fullest remaining x plane, earliest height on ties,
// so the other x planes have at most |B| points, and |B|-1 before B. Every
// plane in every direction has at most M. Then complete the stack with the
// central.cpp tests, using these per-plane caps. No symmetry of a solution is
// assumed. Ties between largest planes may repeat a set; that is harmless.
//
//   maxplane exhaust goal M a [threads]          complete search, prints SET lines
//   maxplane estimate goal M a probes seed [threads]   Knuth tree-size estimate
//                                                 (sampling only, not proof)
// Compile with -DN=5 to validate against the side-five sets of 40.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop

namespace mp {
int goal, M;
// Parallel caps up[h] for open heights; transverse planes are capped by M.
int test2(const Stack &s, int sel, const int up[N], Mask ban[N], int cap[N]) {
    int left = -goal;
    for (int h = 0; h < N; h++) left += (sel >> h & 1) ? pop(s[h]) : up[h];
    if (left < 0) return 0;
    for (int h = 0; h < N; h++) {
        if (sel >> h & 1) {
            ban[h] = 0;
            cap[h] = pop(s[h]);
            continue;
        }
        ban[h] = forbidden(s, sel, h);
        cap[h] = capacity(0, ALL & ~ban[h], up[h], max(0, up[h] - left));
        left -= up[h] - cap[h];
        if (left < 0) return 0;
    }
    for (int axis = 0; axis < 2; axis++) {
        Stack fixed{}, free{};
        for (int h = 0; h < N; h++) {
            Mask m = (sel >> h & 1) ? s[h] : ALL & ~ban[h];
            Stack &t = (sel >> h & 1) ? fixed : free;
            EACH(p, m) {
                int j = axis ? p % N : p / N, k = axis ? p / N : p % N;
                t[j] |= bit(N * h + k);
            }
        }
        int l = N * M - goal;
        for (int j = 0; j < N; j++) {
            Mask f = free[j];
            EACH(p, fixed[j]) EACH(q, fixed[j] & (bit(p) - 1)) f &= ~line[p][q];
            l -= M - capacity(fixed[j], f, M, M - l);
            if (l < 0) return 1 + axis;
        }
    }
    return 3;
}
// Rows or columns: each line of a board holds at most two points.
int lines2(Mask m) {
    int r = 0, c = 0;
    for (int i = 0; i < N; i++) r += min(2, pop(m & rowm[i])), c += min(2, pop(m & colm[i]));
    return min(r, c);
}
// Enumerate boards of size v at height h exactly like enumerate(), but with
// `depth` rows left test the partial board m (free = cells still allowed in
// unfilled rows). Valid upper bounds only, so no completion is lost:
// (1) open parallel planes lose every cell on a secant through m and a fixed
//     point; their row/column bounds, capped by up[], must cover the rest;
// (2) each transverse plane is capped by M, by its x lines (two each) and by
//     its in-plane lines (two each); the caps must reach the goal.
long long pruneCuts = 0;
void partial(const Stack &s, int sel, const int up[N], const Mask ban[N], int h, int v, int depth,
             vector<Mask> &out) {
    static thread_local Stack loss[CELLS];
    Mask allowed = ALL & ~ban[h];
    int fixedSum = 0;
    for (int x = 0; x < N; x++) if (sel >> x & 1) fixedSum += pop(s[x]);
    int open = (FULL ^ sel) & ~(1 << h);
    EACH(i, allowed) {
        loss[i] = Stack{};
        EACH(x, open) for (int a = 0; a < N; a++) if (sel >> a & 1) EACH(j, s[a]) loss[i][x] |= proj[h][a][x][i][j];
    }
    auto check = [&](Mask m, Mask free) {
        Stack avail{};
        int sum = 0;
        for (int x = 0; x < N; x++) {
            if (sel >> x & 1) avail[x] = s[x];
            else if (x == h) avail[x] = m | free;
            else {
                Mask b = ALL & ~ban[x];
                EACH(i, m) b &= ~loss[i][x];
                avail[x] = b;
                sum += min(up[x], lines2(b));
            }
        }
        if (fixedSum + v + sum < goal) return false;
        static const bool exact = getenv("EXACT") != nullptr;
        if (exact) {
            // Exact largest board in each open plane's remaining cells (upper bound).
            int left = fixedSum + v - goal;
            for (int x = 0; x < N; x++) if (!(sel >> x & 1) && x != h) left += up[x];
            for (int x = 0; x < N; x++) {
                if ((sel >> x & 1) || x == h) continue;
                left -= up[x] - capacity(0, avail[x], up[x], max(0, up[x] - left));
                if (left < 0) return false;
            }
        }
        Mask any = 0, two = 0;
        for (auto b : avail) two |= b & any, any |= b;
        for (int d = 0; d < 2; d++) {
            int t = 0;
            for (int j = 0; j < N; j++) {
                Mask strip = d ? colm[j] : rowm[j];
                int across = pop(any & strip) + pop(two & strip), within = 0;
                for (int x = 0; x < N; x++) within += min(2, pop(avail[x] & strip));
                t += min({M, across, within});
            }
            if (t < goal) return false;
        }
        return true;
    };
    // Same row-by-row filling as fill_rows, with the check inserted.
    auto dfs = [&](auto &self, Mask free, Mask board, int rows, int deficit) -> void {
        if (!rows) { if (!deficit) out.push_back(board); return; }
        int best = N + 1, r = -1, cost = 0;
        EACH(i, rows) {
            int n = pop(rowm[i] & free);
            if (n < best) best = n, r = i;
            cost += max(0, 2 - n);
        }
        if (cost > deficit) return;
        if (pop(rows) == depth && !check(board, free)) { pruneCuts++; return; }
        int rest = rows ^ (1 << r);
        Mask choices = free & rowm[r];
        free &= ~rowm[r];
        if (deficit >= 2) self(self, free, board, rest, deficit - 2);
        while (choices) {
            int i = first(choices);
            choices &= choices - 1;
            Mask next = free;
            EACH(k, board) next &= ~line[i][k];
            if (deficit) self(self, next, board | bit(i), rest, deficit - 1);
            EACH(j, choices) {
                Mask cells = next;
                EACH(k, board) cells &= ~line[j][k];
                self(self, cells, board | bit(i) | bit(j), rest, deficit);
            }
        }
    };
    int deficit = 2 * N - v;
    for (int i = 0; i < N; i++)
        if ((deficit -= max(0, 2 - pop(colm[i] & allowed))) < 0) return;
    dfs(dfs, allowed, 0, FULL, 2 * N - v);
}
// Children of a node: the most blocked open height and its admissible boards.
atomic<long long> fails[4];
bool children(const Stack &s, int sel, const int up[N], int &h, vector<Mask> *out) {
    Mask ban[N];
    int cap[N];
    int why = test2(s, sel, up, ban, cap);
    if (__builtin_popcount(sel) == 3) fails[why]++;
    if (why < 3) return false;
    if (sel == FULL) return true;
    int total = 0;
    h = -1;
    for (int i = 0; i < N; i++) {
        total += cap[i];
        if (!(sel >> i & 1) && (h < 0 || pop(ban[i]) > pop(ban[h]))) h = i;
    }
    if (out) {
        static const int prune = getenv("PRUNE") ? atoi(getenv("PRUNE")) : 0;
        for (int v = cap[h]; v >= max(0, goal - (total - cap[h])); v--)
            if (prune) partial(s, sel, up, ban, h, v, prune, *out);
            else enumerate(ban[h], v, [&](Mask m) { out->push_back(m); return false; });
    }
    return true;
}
template <class F> void complete2(Stack &s, int sel, const int up[N], long long &nodes, F &found) {
    nodes++;
    int h;
    vector<Mask> kids;
    if (!children(s, sel, up, h, &kids)) return;
    if (sel == FULL) {
        int total = 0;
        for (auto m : s) total += pop(m);
        if (total == goal && verify(s) == goal) found(s);
        return;
    }
    for (Mask m : kids) {
        s[h] = m;
        complete2(s, sel | 1 << h, up, nodes, found);
    }
    s[h] = 0;
}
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
    for (int op = 1; op < 8; op++)
        if (image(m, op) < m) return false;
    return true;
}
vector<Mask> cat[2 * N + 1];
int lowB() { return (goal - M + N - 2) / (N - 1); }  // ceil((goal-M)/(N-1))
// Second level: B at height b with size nb. Fills caps; false if hopeless.
bool second(int a, int b, int nb, int up[N]) {
    int sum = M + nb;
    for (int c = 0; c < N; c++)
        if (c != a && c != b) up[c] = min(M, nb - (c < b)), sum += max(0, up[c]);
        else up[c] = 0;
    for (int c = 0; c < N; c++) if (up[c] < 0) return false;
    return sum >= goal;
}
}  // namespace mp
using namespace mp;

int main(int argc, char **argv) {
    if (argc < 5) return 2;
    string mode = argv[1];
    goal = atoi(argv[2]), M = atoi(argv[3]);
    int a = atoi(argv[4]);
    if (M < 1 || M > 2 * N || a < 0 || a > (N - 1) / 2) return 2;
    auto start = chrono::steady_clock::now();
    auto secs = [&] { return chrono::duration<double>(chrono::steady_clock::now() - start).count(); };
    setup();
    for (int v = max(0, lowB()); v <= M; v++) cat[v] = catalogue(v);
    vector<Mask> roots;
    for (Mask m : catalogue(M)) if (canonical(m)) roots.push_back(m);
    // All (b, nb) choices with their board counts.
    vector<array<long long, 3>> level;  // b, nb, count
    long long width = 0;
    for (int b = 0; b < N; b++)
        if (b != a)
            for (int nb = lowB(); nb <= M; nb++) {
                int up[N];
                if (!second(a, b, nb, up) || cat[nb].empty()) continue;
                level.push_back({b, nb, (long long)cat[nb].size()});
                width += cat[nb].size();
            }
    fprintf(stderr, "setup %.1fs: %zu roots, %lld second boards each\n", secs(), roots.size(), width);
    mutex io;
    if (mode == "exhaust") {
        int threads = argc > 5 ? atoi(argv[5]) : 8;
        atomic<size_t> next{0};
        atomic<long long> nodes{0}, hits{0};
        vector<thread> pool;
        for (int t = 0; t < threads; t++)
            pool.emplace_back([&] {
                long long n = 0;
                auto found = [&](const Stack &s) {
                    hits++;
                    string msg = "SET";
                    for (int x = 0; x < N; x++) EACH(i, s[x]) msg += " " + to_string(x) + to_string(i / N) + to_string(i % N);
                    lock_guard<mutex> g(io);
                    puts(msg.c_str());
                };
                for (size_t j; (j = next++) < roots.size();)
                    for (auto &L : level) {
                        int up[N];
                        second(a, L[0], L[1], up);
                        for (Mask B : cat[L[1]]) {
                            Stack s{};
                            s[a] = roots[j], s[L[0]] = B;
                            complete2(s, 1 << a | 1 << L[0], up, n, found);
                        }
                    }
                nodes += n;
            });
        for (auto &t : pool) t.join();
        printf("DONE goal %d M %d a %d: %zu roots, %lld nodes, %lld hits, %.2fs\n", goal, M, a, roots.size(),
               nodes.load(), hits.load(), secs());
        return 0;
    }
    if (mode == "perp") {
        // Count largest-y-plane candidates P (size 11..M, sizes >= ceil(goal/N))
        // that agree with A on their common line x = a, summed over j.
        int lo = (goal + N - 1) / N;
        static long long byRow[1 << N];
        for (int v = lo; v <= M; v++) {
            vector<Mask> c = v >= lowB() ? cat[v] : catalogue(v);
            for (Mask m : c) byRow[(m >> (N * a)) & FULL]++;  // row a of P = cells (a, z)
        }
        double total = 0, mx = 0;
        for (Mask A : roots) {
            long long t = 0;
            for (int j = 0; j < N; j++) t += byRow[(A >> (N * j)) & FULL];
            total += t, mx = max(mx, double(t));
        }
        printf("PERP goal %d M %d a %d: mean %.3g, max %.3g second boards per root (parallel rule: %lld)\n",
               goal, M, a, total / roots.size(), mx, width);
        return 0;
    }
    if (mode == "estimate" && argc >= 7) {
        int probes = atoi(argv[5]), seed = atoi(argv[6]), threads = argc > 7 ? atoi(argv[7]) : 8;
        atomic<int> next{0};
        mutex acc;
        double sumN = 0, sumT = 0, sumT2 = 0, maxT = 0;
        vector<long long> depthHits(N + 1);
        vector<double> depthT(N + 1);
        vector<thread> pool;
        for (int t = 0; t < threads; t++)
            pool.emplace_back([&] {
                for (int p; (p = next++) < probes;) {
                    mt19937_64 rng(seed * 1000003ull + p);
                    double w = roots.size(), estN = w, estT = 0;
                    double dT[N + 1]{};
                    Stack s{};
                    s[a] = roots[rng() % roots.size()];
                    long long r = rng() % width;
                    int up[N], b = -1;
                    for (auto &L : level) {
                        if (r < L[2]) { b = L[0]; s[b] = cat[L[1]][r]; second(a, b, L[1], up); break; }
                        r -= L[2];
                    }
                    w *= width, estN += w;
                    int sel = 1 << a | 1 << b, depth = 2;
                    while (true) {
                        auto t0 = chrono::steady_clock::now();
                        int h;
                        vector<Mask> kids;
                        bool ok = children(s, sel, up, h, &kids);
                        double dt = w * chrono::duration<double>(chrono::steady_clock::now() - t0).count();
                        estT += dt, dT[depth] += dt;
                        if (!ok || sel == FULL || kids.empty()) break;
                        w *= kids.size(), estN += w, depth++;
                        s[h] = kids[rng() % kids.size()];
                        sel |= 1 << h;
                    }
                    lock_guard<mutex> g(acc);
                    sumN += estN, sumT += estT, sumT2 += estT * estT, maxT = max(maxT, estT);
                    depthHits[depth]++;
                    for (int d = 0; d <= N; d++) depthT[d] += dT[d];
                }
            });
        for (auto &t : pool) t.join();
        double mT = sumT / probes, sd = sqrt(max(0.0, sumT2 / probes - mT * mT));
        printf("ESTIMATE goal %d M %d a %d probes %d: %zu roots, nodes %.3g, cpu-seconds %.3g (sd/sqrt(p) %.3g, max probe %.3g), depth",
               goal, M, a, probes, roots.size(), sumN / probes, mT, sd / sqrt(probes), maxT / probes);
        for (int d = 2; d <= N; d++) printf(" %d:%lld", d, depthHits[d]);
        printf(", time by depth");
        for (int d = 2; d <= N; d++) printf(" %d:%.2g", d, depthT[d] / probes);
        printf(", %.1fs\n", secs());
        printf("depth-3 test results: parallel %lld, rows %lld, columns %lld, pass %lld\n", fails[0].load(), fails[1].load(), fails[2].load(), fails[3].load());
        return 0;
    }
    return 2;
}
