// Largest plane first, then the largest perpendicular plane.
// Rotate a largest coordinate plane A (size M, over all axes) into x, reflect x
// so its height a is at most (N-1)/2, normalize A under the eight square
// symmetries. P is a fullest y plane, earliest index on ties. The y planes
// sum to the goal, so |P| >= ceil(goal/N). P must agree with A on their common
// line x = a, y = j. Every x and z plane has at most M points, the y planes at
// most |P| (|P|-1 before P). Then fill the remaining x planes, each already
// containing its points from P in row j and nothing else in that row, with the
// central.cpp capacity tests. No symmetry of a solution is assumed. Sets with
// tied maxima may be found more than once.
//
//   perpplane exhaust goal M a [threads]                complete search, SET lines
//   perpplane estimate goal M a probes seed [threads]   Knuth estimate (sampling only)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop

namespace pp {
int goal, M;
struct Node {
#ifdef AXES
    int closedY=0, closedZ=0,zlimits[N]{};
#endif
    Stack s{};       // all points chosen so far (complete planes and P's rows)
    int done = 0;    // x planes that are complete
    int J = 0;       // y index of P
    int ycap[N]{};
    int xcap[N]{};  // caps for x planes (M unless a second-plane rule applies)
    int zcap = 0;   // cap for z planes (M, or 2N-1 under FULL3)
};
// Cells still allowed in open plane h; false if a fixed point there is already blocked.
bool allowed(const Node &u, int h, Mask &free) {
    int has = 0;
    for (int x = 0; x < N; x++) if (x != h && u.s[x]) has |= 1 << x;
    Mask ban = forbidden(u.s, has, h);
    if (ban & u.s[h]) return false;
    // J=-1 for arbitrary positive seeds with no closed y plane.
    free = ALL & ~ban & ~(u.J<0 ? Mask(0) : rowm[u.J]) & ~u.s[h];
#ifdef AXES
    EACH(j,u.closedY)free &= ~rowm[j];
    EACH(j,u.closedZ)free &= ~colm[j];
#endif
    EACH(p, u.s[h]) EACH(q, u.s[h] & (bit(p) - 1)) free &= ~line[p][q];
    return true;
}
atomic<long long> centralCuts{0};
// Returns 3 if every test passes; fills free[] and cap[] for open planes.
int test(const Node &u, Mask free[N], int cap[N]
#ifdef AXES
         ,int (*transverse)[N]=nullptr
#endif
         ) {
#ifdef AXES
    // Closing a transverse plane can add points to several x planes,
    // even when the last such move marks the entire cube complete.
    if(transverse)for(int h=0;h<N;h++)if(pop(u.s[h])>u.xcap[h])return 0;
#endif
    int left = -goal;
    for (int h = 0; h < N; h++) left += (u.done >> h & 1) ? pop(u.s[h]) : u.xcap[h];
    if (left < 0) return 0;
    for (int h = 0; h < N; h++) {
        if (u.done >> h & 1) { free[h] = 0, cap[h] = pop(u.s[h]); continue; }
        if (!allowed(u, h, free[h])) return 0;
        int c = u.xcap[h];
        if (pop(u.s[h]) > c) return 0;
        cap[h] = capacity(u.s[h], free[h], c, max(pop(u.s[h]), c - left));
        left -= c - cap[h];
        if (left < 0) return 0;
    }
    // CENTRAL=k: the three central planes hold at most k points together.
    static const int central = getenv("CENTRAL") ? atoi(getenv("CENTRAL")) : 0;
    const int mid = N / 2;
    int low = 0;
    if (central) {
        int others = 0;
        for (int h = 0; h < N; h++) if (h != mid) others += cap[h];
        low += max(goal - others, pop(u.s[mid]));
    }
    for (int axis = 0; axis < 2; axis++) {
        Stack fixed{}, avail{};
        int tcap[N];
        for (int h = 0; h < N; h++) {
            EACH(p, u.s[h]) {
                int j = axis ? p % N : p / N, k = axis ? p / N : p % N;
                fixed[j] |= bit(N * h + k);
            }
            EACH(p, free[h]) {
                int j = axis ? p % N : p / N, k = axis ? p / N : p % N;
                avail[j] |= bit(N * h + k);
            }
        }
        auto ceiling=[&](int j){
#ifdef AXES
            if(axis && transverse)return u.zlimits[j];
#endif
            return axis ? u.zcap : u.ycap[j];
        };
        int l = -goal;
        for (int j = 0; j < N; j++) l += ceiling(j);
        for (int j = 0; j < N; j++) {
            int c = ceiling(j);
#ifdef AXES
            if(transverse && pop(fixed[j])>c)return 1+axis;
#endif
            Mask f = avail[j];
            EACH(p, fixed[j]) EACH(q, fixed[j] & (bit(p) - 1)) f &= ~line[p][q];
            tcap[j] = capacity(fixed[j], f, c, max(0, c - l));
#ifdef AXES
            if(transverse)transverse[axis][j]=tcap[j];
#endif
            l -= c - tcap[j];
            if (l < 0) return 1 + axis;
        }
        if (central) {
            int others = 0;
            for (int j = 0; j < N; j++) if (j != mid) others += tcap[j];
            low += max(goal - others, pop(fixed[mid]));
        }
    }
    if (central && low > central) { centralCuts++; return 0; }
    return 3;
}
// Like fill_rows from u.s[h], but with `depth` rows left check the partial
// board m: every other open x plane loses the cells on secants through a new
// point of m and a fixed point of a third plane; the exact largest boards
// (containing their fixed points, capped by xcap) must still reach the goal.
// Upper bounds only, so no completion is lost.
#ifdef REUSE
#include "reuse.hpp"
#endif
void partialS(const Node &u, const Mask freeAll[N], int h, int v, int depth, vector<Mask> &out) {
#ifdef REUSE
    Memo memo[N];
#endif
    static thread_local Stack loss[CELLS];
    int open = (FULL ^ u.done) & ~(1 << h), base = v - goal;
    for (int x = 0; x < N; x++) if (u.done >> x & 1) base += pop(u.s[x]);
    EACH(x, open) base += u.xcap[x];
    EACH(i, freeAll[h]) {
        loss[i] = Stack{};
        EACH(x, open) for (int a = 0; a < N; a++)
            if (a != h && a != (int)x && u.s[a]) EACH(j, u.s[a]) loss[i][x] |= proj[h][a][x][i][j];
    }
    static const bool lines = getenv("TLINES") != nullptr;
    auto check = [&](Mask m, Mask rest) {
        int left = base;
        Stack avail{};
        for (int x = 0; x < N; x++) avail[x] = (u.done >> x & 1) ? u.s[x] : 0;
        avail[h] = m | rest;
        EACH(x, open) {
            Mask b = freeAll[x];
            EACH(i, m & ~u.s[h]) b &= ~loss[i][x];
            avail[x] = b | u.s[x];
            int c = u.xcap[x];
#ifdef REUSE
            left -= c - memo[x].get(u.s[x], b, c, max(pop(u.s[x]), c - left));
#else
            left -= c - capacity(u.s[x], b, c, max(pop(u.s[x]), c - left));
#endif
            if (left < 0) return false;
        }
        if (!lines) return true;
        // Transverse planes: at most two points on each x line and on each
        // in-plane line; y planes are also capped by ycap, z planes by M.
        Mask any = 0, two = 0;
        for (auto b : avail) two |= b & any, any |= b;
        for (int d = 0; d < 2; d++) {
            int t = 0;
            for (int j = 0; j < N; j++) {
                Mask strip = d ? colm[j] : rowm[j];
                int across = pop(any & strip) + pop(two & strip), within = 0;
                for (int x = 0; x < N; x++) within += min(2, pop(avail[x] & strip));
                t += min({d ? u.zcap : u.ycap[j], across, within});
            }
            if (t < goal) return false;
        }
        return true;
    };
    auto dfs = [&](auto &self, Mask free, Mask board, int rows, int deficit) -> void {
        if (!rows) { if (!deficit) out.push_back(board); return; }
        int best = N + 1, r = -1, cost = 0;
        EACH(i, rows) {
            int n = pop(rowm[i] & (free | board));
            if (n < best) best = n, r = i;
            cost += max(0, 2 - n);
        }
        if (cost > deficit) return;
        if (pop(rows) == depth && !check(board, free)) return;
        int rest = rows ^ (1 << r), room = 2 - pop(rowm[r] & board);
        Mask choices = free & rowm[r];
        free &= ~rowm[r];
        if (deficit >= room) self(self, free, board, rest, deficit - room);
        if (!room) return;
        while (choices) {
            int i = first(choices);
            choices &= choices - 1;
            Mask next = free;
            EACH(k, board) next &= ~line[i][k];
            if (deficit >= room - 1) self(self, next, board | bit(i), rest, deficit - room + 1);
            if (room == 1) continue;
            EACH(j, choices) {
                Mask cells = next;
                EACH(k, board) cells &= ~line[j][k];
                self(self, cells, board | bit(i) | bit(j), rest, deficit);
            }
        }
    };
    dfs(dfs, freeAll[h], u.s[h], FULL, 2 * N - v);
}
// Children: most constrained open plane, every legal completion of its row-j points.
atomic<long long> why3[5];
bool children(const Node &u, int &h, vector<Mask> *out) {
    Mask free[N];
    int cap[N];
    int why = test(u, free, cap);
    if (__builtin_popcount(u.done) == 2) why3[why]++;
    if (why < 3) return false;
    if (u.done == FULL) return true;
    int total = 0;
    h = -1;
    for (int i = 0; i < N; i++) {
        total += cap[i];
        if (!(u.done >> i & 1) && (h < 0 || pop(free[i]) < pop(free[h]))) h = i;
    }
    if (out && __builtin_popcount(u.done) == 2) {
        size_t before = out->size();
        for (int v = cap[h]; v >= max(pop(u.s[h]), goal - (total - cap[h])); v--) {
            static const int prune = getenv("PRUNE") ? atoi(getenv("PRUNE")) : 0;
            static const int prune2 = getenv("PRUNE2") ? atoi(getenv("PRUNE2")) : prune;
            if (prune2) partialS(u, free, h, v, prune2, *out);
            else { auto take = [&](Mask m) { out->push_back(m); return false; }; fill_rows(free[h], u.s[h], FULL, 2 * N - v, take); }
        }
        if (out->size() == before) why3[4]++;
        return true;
    }
    if (out)
        for (int v = cap[h]; v >= max(pop(u.s[h]), goal - (total - cap[h])); v--) {
            static const int prune = getenv("PRUNE") ? atoi(getenv("PRUNE")) : 0;
            if (prune) { partialS(u, free, h, v, prune, *out); continue; }
            auto take = [&](Mask m) { out->push_back(m); return false; };
            fill_rows(free[h], u.s[h], FULL, 2 * N - v, take);
        }
    return true;
}
template <class F> void complete(Node &u, long long &nodes, F &found) {
    nodes++;
    int h;
    vector<Mask> kids;
    if (!children(u, h, &kids)) return;
    if (u.done == FULL) {
        int total = 0;
        for (auto m : u.s) total += pop(m);
        if (total == goal && verify(u.s) == goal) found(u.s);
        return;
    }
    Mask keep = u.s[h];
    u.done |= 1 << h;
    for (Mask m : kids) u.s[h] = m, complete(u, nodes, found);
    u.s[h] = keep, u.done ^= 1 << h;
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
    for (int op = 1; op < 8; op++) if (image(m, op) < m) return false;
    return true;
}
vector<Mask> byRow[1 << N];  // y-plane boards (cells N*x+z), keyed by row x = a
// Build the node for root A at height a and y plane P at index j.
bool start(Node &u, Mask A, int a, int j, Mask P) {
    u = Node{};
    u.J = j;
    int v = pop(P), sum = 0;
    for (int t = 0; t < N; t++) u.ycap[t] = t == j ? v : min(M, v - (t < j)), sum += u.ycap[t];
    if (sum < goal) return false;
    for (int t = 0; t < N; t++) u.xcap[t] = M;
    u.zcap = M;
    u.s[a] = A;
    u.done = 1 << a;
    for (int x = 0; x < N; x++)
        if (x != a) u.s[x] = Mask((P >> (N * x)) & FULL) << (N * j);
    return true;
}
// Mode "stack": root F (size M, cells N*x+z) is the y plane J; B is a fullest
// x plane (earliest on ties) at height b, size v >= ceil(goal/N), agreeing with
// F on the line x = b, y = J. Other x planes get at most v (v-1 before b).
vector<Mask> byRowJ[1 << N];  // x-plane boards (cells N*y+z), keyed by row y = J
bool startStack(Node &u, Mask F, int J, int b, Mask B, const int *priority=nullptr) {
    u = Node{};
    u.J = J;
    int v = pop(B), sum = v;
    for (int t = 0; t < N; t++) {
        u.ycap[t] = M;
        bool earlier=priority ? priority[t]<priority[b] : t<b;
        u.xcap[t] = t == b ? v : min(M, v - earlier);
        if (t != b) sum += u.xcap[t];
    }
    if (sum < goal) return false;
    // FULL3=1: F is a full y plane; if B is a full x plane, no z plane is full
    // (no 75 has full planes in all three directions).
    static const bool full3 = getenv("FULL3") != nullptr;
    u.zcap = full3 && M == 2 * N && v == 2 * N ? 2 * N - 1 : M;
    for (int x = 0; x < N; x++) u.s[x] = Mask((F >> (N * x)) & FULL) << (N * J);
    u.s[b] = B;
    u.done = 1 << b;
    return true;
}
}  // namespace pp
using namespace pp;

#ifndef PERP_LIBRARY
int main(int argc, char **argv) {
    if (argc < 5) return 2;
    string mode = argv[1];
    // "s" prefix: stack mode (root is the y plane J = argv[4], second is the largest x plane).
    bool stack = mode[0] == 's';
    if (stack) mode = mode.substr(1);
    goal = atoi(argv[2]), M = atoi(argv[3]);
    int a = atoi(argv[4]);
    if (M < 1 || M > 2 * N || a < 0 || a > (N - 1) / 2) return 2;
    auto start0 = chrono::steady_clock::now();
    auto secs = [&] { return chrono::duration<double>(chrono::steady_clock::now() - start0).count(); };
    setup();
    for (int v = (goal + N - 1) / N; v <= M; v++)
        for (Mask m : catalogue(v)) byRow[(m >> (N * a)) & FULL].push_back(m);
    vector<Mask> roots;
    for (Mask m : catalogue(M)) if (canonical(m)) roots.push_back(m);
    auto width = [&](Mask A) {
        long long t = 0;
        for (int j = 0; j < N; j++) t += byRow[(A >> (N * j)) & FULL].size();
        return t;
    };
    fprintf(stderr, "setup %.1fs: %zu roots\n", secs(), roots.size());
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
                for (size_t r; (r = next++) < roots.size();)
                    for (int j = 0; j < N; j++)
                        for (Mask P : byRow[(roots[r] >> (N * j)) & FULL]) {
                            Node u;
                            if (stack ? startStack(u, roots[r], a, j, P) : start(u, roots[r], a, j, P)) complete(u, n, found);
                        }
                nodes += n;
            });
        for (auto &t : pool) t.join();
        printf("central cuts %lld\n", centralCuts.load());
        printf("%sDONE goal %d M %d a %d: %zu roots, %lld nodes, %lld hits, %.2fs\n", stack ? "STACK " : "", goal, M, a, roots.size(),
               nodes.load(), hits.load(), secs());
        return 0;
    }
    if (mode == "estimate" && argc >= 7) {
        int probes = atoi(argv[5]), seed = atoi(argv[6]), threads = argc > 7 ? atoi(argv[7]) : 8;
        atomic<int> next{0};
        mutex acc;
        double sumN = 0, sumT = 0, sumT2 = 0;
        vector<double> depthT(N + 2);
        vector<long long> ends(N + 2);
        vector<thread> pool;
        for (int t = 0; t < threads; t++)
            pool.emplace_back([&] {
                for (int p; (p = next++) < probes;) {
                    mt19937_64 rng(seed * 1000003ull + p);
                    Mask A = roots[rng() % roots.size()];
                    long long wA = width(A), r = rng() % max(1LL, wA);
                    double w = roots.size(), estN = w, estT = 0, dT[N + 2]{};
                    int depth = 1;
                    Node u;
                    bool ok = wA > 0;
                    for (int j = 0; ok && j < N; j++) {
                        auto &L = byRow[(A >> (N * j)) & FULL];
                        if (r < (long long)L.size()) { ok = stack ? startStack(u, A, a, j, L[r]) : start(u, A, a, j, L[r]); break; }
                        r -= L.size();
                    }
                    if (ok) {
                        w *= wA, estN += w, depth = 2;
                        while (true) {
                            auto t0 = chrono::steady_clock::now();
                            int h;
                            vector<Mask> kids;
                            bool alive = children(u, h, &kids);
                            double dt = w * chrono::duration<double>(chrono::steady_clock::now() - t0).count();
                            estT += dt, dT[depth] += dt;
                            if (!alive || u.done == FULL || kids.empty()) break;
                            w *= kids.size(), estN += w, depth++;
                            u.s[h] = kids[rng() % kids.size()], u.done |= 1 << h;
                        }
                    }
                    lock_guard<mutex> g(acc);
                    sumN += estN, sumT += estT, sumT2 += estT * estT, ends[depth]++;
                    for (int d = 0; d < N + 2; d++) depthT[d] += dT[d];
                }
            });
        for (auto &t : pool) t.join();
        double mT = sumT / probes, sd = sqrt(max(0.0, sumT2 / probes - mT * mT));
        printf("%sESTIMATE goal %d M %d a %d probes %d: %zu roots, nodes %.3g, cpu-seconds %.3g (sd/sqrt(p) %.3g), ends",
               stack ? "STACK " : "", goal, M, a, probes, roots.size(), sumN / probes, mT, sd / sqrt(probes));
        for (int d = 1; d <= N + 1; d++) printf(" %d:%lld", d, ends[d]);
        printf(", time by depth");
        for (int d = 2; d <= N + 1; d++) printf(" %d:%.2g", d, depthT[d] / probes);
        printf(", %.1fs\n", secs());
        printf("central cuts %lld\n", centralCuts.load());
        printf("two-plane nodes: parallel %lld, y planes %lld, z planes %lld, pass %lld (no children %lld)\n", why3[0].load(), why3[1].load(), why3[2].load(), why3[3].load(), why3[4].load());
        return 0;
    }
    return 2;
}
#endif
