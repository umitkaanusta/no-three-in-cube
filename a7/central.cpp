// Three equally spaced parallel planes as an anchor, for any size profile.
// No symmetry is assumed. Side N is 7 by default; compile with -DN=5 to
// validate against the complete list of side-five 40s.
//
// Boards: cell (u,v) of a plane is bit N*u+v. A stack holds one board per
// height x. The anchor heights h1<h2<h3 are equally spaced and carry
// boards of the prescribed sizes a,b,c. Every plane in every direction
// is capped by K. Any legal set of size goal with all planes <= K and
// these sizes at h1,h2,h3 passes every test below (the tests only use
// upper bounds), so a failed test excludes the partial stack.
//
//   central sample  goal K h1 h2 h3 a b c pairs seed [threads]   sampling only
//   central exhaust goal K h1 h2 h3 a b c [threads]   complete search, prints SET lines
//   central control goal K file...   every placement of witnesses must pass
//
// Pair test: only the outer boards are fixed. Triple test: the middle too.
// Both test the parallel planes and the perpendicular planes of the two
// other axes. In a perpendicular plane the anchor fixes whole rows, and a
// free cell must avoid every secant between fixed points of any planes.
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <thread>
#include <vector>
using namespace std;
#ifndef N
#define N 7
#endif
constexpr int CELLS = N * N, FULL = (1 << N) - 1;
using Mask = uint64_t;
constexpr Mask bit(int i) { return Mask(1) << i; }
constexpr Mask ALL = bit(CELLS) - 1;
int pop(Mask m) { return __builtin_popcountll(m); }
int first(Mask m) { return __builtin_ctzll(m); }
#define EACH(i, s) for (Mask r##i = (s), i; r##i && ((i = first(r##i)), true); r##i &= r##i - 1)
Mask line[CELLS][CELLS], rowm[N], colm[N];
static Mask proj[N][N][N][CELLS][CELLS];
using Stack = array<Mask, N>;

void setup() {
    for (int i = 0; i < CELLS; i++) {
        rowm[i / N] |= bit(i);
        colm[i % N] |= bit(i);
        for (int j = 0; j < CELLS; j++)
            if (i != j)
                for (int k = 0; k < CELLS; k++)
                    if ((i / N - k / N) * (j % N - k % N) == (i % N - k % N) * (j / N - k / N))
                        line[i][j] |= bit(k);
    }
    // Secant through cell i at height a and cell j at height b, met at c.
    for (int a = 0; a < N; a++)
        for (int b = 0; b < N; b++)
            for (int c = 0; c < N; c++)
                if (a != b && c != a && c != b)
                    for (int i = 0; i < CELLS; i++)
                        for (int j = 0; j < CELLS; j++) {
                            int d = b - a, u = (b - c) * (i / N) + (c - a) * (j / N),
                                v = (b - c) * (i % N) + (c - a) * (j % N);
                            if (u % d || v % d) continue;
                            u /= d, v /= d;
                            if (min(u, v) >= 0 && max(u, v) < N) proj[a][b][c][i][j] = bit(N * u + v);
                        }
    // Independent check by walking each primitive direction.
    for (int a = 0; a < N; a++)
        for (int b = 0; b < N; b++)
            if (a != b)
                for (int i = 0; i < CELLS; i++)
                    for (int j = 0; j < CELLS; j++) {
                        int dx = b - a, dy = j / N - i / N, dz = j % N - i % N;
                        int g = gcd(abs(dx), gcd(abs(dy), abs(dz)));
                        Stack want{};
                        for (int k = -N; k <= N; k++) {
                            int x = a + k * dx / g, y = i / N + k * dy / g, z = i % N + k * dz / g;
                            if (x != a && x != b && min({x, y, z}) >= 0 && max({x, y, z}) < N)
                                want[x] = bit(N * y + z);
                        }
                        for (int c = 0; c < N; c++)
                            if (c != a && c != b && proj[a][b][c][i][j] != want[c]) abort();
                    }
}

Mask forbidden(const Stack &s, int sel, int c) {
    Mask ban = 0;
    for (int a = 0; a < N; a++)
        if (sel >> a & 1)
            for (int b = 0; b < a; b++)
                if (sel >> b & 1) {
                    auto &p = proj[a][b][c];
                    EACH(i, s[a]) EACH(j, s[b]) ban |= p[i][j];
                }
    return ban;
}

// Fill a most constrained remaining row; rows short of two spend deficit.
template <class F> bool fill_rows(Mask free, Mask board, int rows, int deficit, F &visit) {
    if (!rows) return deficit == 0 && visit(board);
    int best = N + 1, r = -1, cost = 0;
    EACH(i, rows) {
        int n = pop(rowm[i] & (free | board));
        if (n < best) best = n, r = i;
        cost += max(0, 2 - n);
    }
    if (cost > deficit) return false;
    int rest = rows ^ (1 << r), room = 2 - pop(rowm[r] & board);
    Mask choices = free & rowm[r];
    free &= ~rowm[r];
    if (deficit >= room && fill_rows(free, board, rest, deficit - room, visit)) return true;
    if (!room) return false;
    while (choices) {
        int i = first(choices);
        choices &= choices - 1;
        Mask next = free;
        EACH(k, board) next &= ~line[i][k];
        if (deficit >= room - 1 && fill_rows(next, board | bit(i), rest, deficit - room + 1, visit))
            return true;
        if (room == 1) continue;
        EACH(j, choices) {
            Mask cells = next;
            EACH(k, board) cells &= ~line[j][k];
            if (fill_rows(cells, board | bit(i) | bit(j), rest, deficit, visit)) return true;
        }
    }
    return false;
}
template <class F> bool enumerate(Mask ban, int size, F visit) {
    int deficit = 2 * N - size;
    for (int i = 0; i < N; i++)
        if ((deficit -= max(0, 2 - pop(colm[i] & ~ban))) < 0) return false;
    return fill_rows(ALL & ~ban, 0, FULL, 2 * N - size, visit);
}
// Largest legal board containing fixed inside fixed|free, if >= floor.
// free must already avoid secants of fixed. Returns floor-1 otherwise.
int capacity(Mask fixed, Mask free, int ceiling, int floor) {
    int r = 0, c = 0;
    Mask m = fixed | free;
    for (int i = 0; i < N; i++) r += min(2, pop(m & rowm[i])), c += min(2, pop(m & colm[i]));
    auto accept = [](Mask) { return true; };
    for (int v = min({ceiling, r, c}); v >= max(floor, pop(fixed)); v--)
        if (fill_rows(free, fixed, FULL, 2 * N - v, accept)) return v;
    return floor - 1;
}

struct Profile {
    int goal, K;
    int size[N];  // exact size, or -1 for "at most K"
};
atomic<long long> capcalls{0};
// Returns 3 if all tests pass; 0, 1, 2 name the failing family
// (parallel, perpendicular rows, perpendicular columns). Fills cap[].
int test(const Stack &s, int sel, const Profile &P, Mask ban[N], int cap[N]) {
    int left = N * P.K - P.goal;
    for (int h = 0; h < N; h++) {
        if (sel >> h & 1) {
            ban[h] = 0;
            cap[h] = pop(s[h]);
        } else {
            ban[h] = forbidden(s, sel, h);
            int ceil = P.size[h] >= 0 ? P.size[h] : P.K;
            cap[h] = capacity(0, ALL & ~ban[h], ceil, max(P.size[h], P.K - left));
            if (P.size[h] >= 0 && cap[h] < P.size[h]) return 0;
        }
        left -= P.K - cap[h];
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
        left = N * P.K - P.goal;
        for (int j = 0; j < N; j++) {
            Mask f = free[j];
            EACH(p, fixed[j]) EACH(q, fixed[j] & (bit(p) - 1)) f &= ~line[p][q];
            capcalls++;
            left -= P.K - capacity(fixed[j], f, P.K, P.K - left);
            if (left < 0) return 1 + axis;
        }
    }
    return 3;
}

int verify(const Stack &s) {
    vector<array<int, 3>> p;
    for (int x = 0; x < N; x++) EACH(i, s[x]) p.push_back({x, int(i / N), int(i % N)});
    for (size_t i = 0; i < p.size(); i++)
        for (size_t j = 0; j < i; j++)
            for (size_t k = 0; k < j; k++) {
                int u[3], v[3];
                for (int t = 0; t < 3; t++) u[t] = p[i][t] - p[j][t], v[t] = p[i][t] - p[k][t];
                if (u[0] * v[1] == u[1] * v[0] && u[1] * v[2] == u[2] * v[1] && u[0] * v[2] == u[2] * v[0])
                    abort();
            }
    return p.size();
}

// Fill the remaining heights, most blocked first. Calls found(s) on completions.
template <class F> void complete(Stack &s, int sel, const Profile &P, long long &nodes, F &found) {
    nodes++;
    Mask ban[N];
    int cap[N];
    if (test(s, sel, P, ban, cap) < 3) return;
    if (sel == FULL) {
        int total = 0;
        for (auto m : s) total += pop(m);
        if (total == P.goal && verify(s) == P.goal) found(s);
        return;
    }
    int h = -1, total = 0;
    for (int i = 0; i < N; i++) {
        total += cap[i];
        if (!(sel >> i & 1) && (h < 0 || pop(ban[i]) > pop(ban[h]))) h = i;
    }
    int lo = max(P.size[h], P.goal - (total - cap[h]));
    for (int v = cap[h]; v >= max(lo, 0); v--)
        enumerate(ban[h], v, [&](Mask m) {
            s[h] = m;
            complete(s, sel | 1 << h, P, nodes, found);
            s[h] = 0;
            return false;
        });
}

vector<Mask> catalogue(int size) {
    vector<Mask> out;
    enumerate(0, size, [&](Mask m) {
        out.push_back(m);
        return false;
    });
    sort(out.begin(), out.end());
    return out;
}

Profile make(int goal, int K, int h1, int h2, int h3, int a, int b, int c) {
    Profile P{goal, K, {}};
    fill(P.size, P.size + N, -1);
    P.size[h1] = a, P.size[h2] = b, P.size[h3] = c;
    return P;
}

int main(int argc, char **argv) {
    if (argc < 2) return 2;
    string mode = argv[1];
    auto start = chrono::steady_clock::now();
    auto secs = [&] { return chrono::duration<double>(chrono::steady_clock::now() - start).count(); };
    setup();
    if (mode == "control") {
        // Every equally spaced triple in every direction of each witness.
        if (argc < 5) return 2;
        int goal = atoi(argv[2]), K = atoi(argv[3]), checks = 0;
        for (int f = 4; f < argc; f++) {
            FILE *in = fopen(argv[f], "r");
            int n, p[3], k = 0;
            if (!in || fscanf(in, "%d", &n) != 1 || n != N) abort();
            Stack cube[3]{};
            while (fscanf(in, "%d%d%d", p, p + 1, p + 2) == 3) {
                for (int i = 0; i < 3; i++) cube[i][p[i]] |= bit(N * p[(i + 1) % 3] + p[(i + 2) % 3]);
                k++;
            }
            fclose(in);
            if (k != goal) abort();
            for (auto &q : cube)
                for (int h = 0; h < N; h++)
                    if (pop(q[h]) > K) abort();
            for (int d = 1; 2 * d < N; d++)
                for (int i = 0; i + 2 * d < N; i++)
                    for (auto &q : cube) {
                        int h1 = i, h2 = i + d, h3 = i + 2 * d;
                        Profile P = make(goal, K, h1, h2, h3, pop(q[h1]), pop(q[h2]), pop(q[h3]));
                        Mask ban[N];
                        int cap[N];
                        Stack s{};
                        s[h1] = q[h1], s[h3] = q[h3];
                        if (test(s, 1 << h1 | 1 << h3, P, ban, cap) < 3) abort();
                        if (ban[h2] & q[h2]) abort();
                        s[h2] = q[h2];
                        if (test(s, 1 << h1 | 1 << h2 | 1 << h3, P, ban, cap) < 3) abort();
                        checks++;
                    }
        }
        printf("CONTROL %d placements passed pair and triple tests\n", checks);
        return 0;
    }
    if (mode != "sample" && mode != "exhaust") return 2;
    if (argc < 10) return 2;
    int goal = atoi(argv[2]), K = atoi(argv[3]), h1 = atoi(argv[4]), h2 = atoi(argv[5]),
        h3 = atoi(argv[6]), a = atoi(argv[7]), b = atoi(argv[8]), c = atoi(argv[9]);
    if (!(0 <= h1 && h1 < h2 && h2 < h3 && h3 < N && h2 - h1 == h3 - h2) || max({a, b, c}) > K) return 2;
    Profile P = make(goal, K, h1, h2, h3, a, b, c);
    bool sampling = mode == "sample";
    long long npairs = 0;
    unsigned seed = 0;
    int threads = 1;
    if (sampling) {
        if (argc < 12) return 2;
        npairs = atoll(argv[10]), seed = atoi(argv[11]), threads = argc > 12 ? atoi(argv[12]) : 1;
    } else
        threads = argc > 10 ? atoi(argv[10]) : 1;
    auto A = catalogue(a), C = catalogue(c);
    vector<pair<Mask, Mask>> jobs;
    if (sampling) {
        mt19937_64 rng(seed);
        for (long long r = 0; r < npairs; r++) jobs.push_back({A[rng() % A.size()], C[rng() % C.size()]});
    } else {
        for (Mask x : A)
            for (Mask y : C) jobs.push_back({x, y});
    }
    // Counters: pairs passing pair test, middles enumerated, middles at
    // each level, pairs with a passing middle, completion nodes, sets.
    atomic<long long> pairpass{0}, middles{0}, level[4]{}, pairsurv{0}, nodes{0}, sets{0}, pairfail[3]{};
    atomic<size_t> cursor{0};
    mutex out;
    vector<thread> pool;
    for (int t = 0; t < threads; t++)
        pool.emplace_back([&] {
            for (size_t id; (id = cursor++) < jobs.size();) {
                Stack s{};
                s[h1] = jobs[id].first, s[h3] = jobs[id].second;
                Mask ban[N];
                int cap[N];
                int sel2 = 1 << h1 | 1 << h3, sel3 = sel2 | 1 << h2;
                int r = test(s, sel2, P, ban, cap);
                if (r < 3) {
                    pairfail[r]++;
                    if (!sampling) continue;
                } else
                    pairpass++;
                bool any = false;
                long long nd = 0;
                enumerate(ban[h2], b, [&](Mask m) {
                    s[h2] = m;
                    middles++;
                    Mask ban3[N];
                    int cap3[N];
                    int lv = test(s, sel3, P, ban3, cap3);
                    level[lv]++;
                    if (lv == 3) {
                        if (r < 3) abort();  // the pair test must not reject a survivor
                        any = true;
                        if (!sampling) {
                            auto found = [&](const Stack &t) {
                                sets++;
                                lock_guard<mutex> g(out);
                                printf("SET");
                                for (int x = 0; x < N; x++) EACH(i, t[x]) printf(" %d%d%d", x, int(i / N), int(i % N));
                                printf("\n");
                            };
                            complete(s, sel3, P, nd, found);
                        }
                    }
                    return false;
                });
                s[h2] = 0;
                nodes += nd;
                if (any) pairsurv++;
            }
        });
    for (auto &t : pool) t.join();
    printf("%s N=%d goal=%d K=%d heights %d%d%d sizes %d,%d,%d catalogues %zu,%zu: pairs %zu, "
           "pair test fails parallel/rows/cols %lld/%lld/%lld passes %lld; middles %lld, middle fails %lld/%lld/%lld "
           "passes %lld; pairs with survivors %lld; completion nodes %lld; sets %lld; capacity calls %lld; %.2fs\n",
           sampling ? "SAMPLE" : "DONE", N, goal, K, h1, h2, h3, a, b, c, A.size(), C.size(), jobs.size(),
           pairfail[0].load(), pairfail[1].load(), pairfail[2].load(), pairpass.load(), middles.load(),
           level[0].load(), level[1].load(), level[2].load(), level[3].load(), pairsurv.load(), nodes.load(),
           sets.load(), capcalls.load(), secs());
}
