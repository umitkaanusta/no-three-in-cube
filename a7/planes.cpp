// Exhaustive exclusion of 85 points in the unrestricted 7-cube.
// A layer is a 49-bit board, with cell (y,z) at bit 7*y+z.
// See a7/README.md for the case split and replay instructions.
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <numeric>
#include <string>
#include <thread>
#include <vector>
using namespace std;
constexpr int target = 85;
using Mask = uint64_t;
constexpr Mask bit(int i) { return Mask(1) << i; }
int count_bits(Mask s) { return __builtin_popcountll(s); }
int first_bit(Mask s) { return __builtin_ctzll(s); }
#define EACH(i, s)                                                                                 \
    for (Mask rem##i = (s), i; rem##i && ((i = first_bit(rem##i)), true); rem##i &= rem##i - 1)
constexpr Mask all = bit(49) - 1;
Mask line[49][49], row[7], col[7];
vector<Mask> boards[15];

void catalogue(int r, Mask board, Mask ban, Mask options) {
    if (r == 7) {
        boards[count_bits(board)].push_back(board);
        return;
    }
    int need = 12 - count_bits(board) - 2 * (6 - r);
    if (need <= 0)
        catalogue(r + 1, board, ban, r == 6 ? 0 : row[r + 1]);
    if (count_bits(board & row[r]) == 2)
        return;
    options &= ~ban;
    while (options) {
        int i = first_bit(options);
        options &= options - 1;
        Mask next = ban;
        EACH(j, board) next |= line[i][j];
        catalogue(r, board | bit(i), next, options);
    }
}

// A secant through points in two layers excludes its integral intersections
// with each of the other five layers, including beyond the endpoints.
Mask projection[7][7][7][49][49];
void prepare() {
    for (int a = 0; a < 7; a++)
        for (int b = 0; b < 7; b++)
            if (a != b)
                for (int c = 0; c < 7; c++)
                    if (c != a && c != b)
                        for (int i = 0; i < 49; i++)
                            for (int j = 0; j < 49; j++) {
                                int d = b - a, u = (b - c) * (i / 7) + (c - a) * (j / 7),
                                    v = (b - c) * (i % 7) + (c - a) * (j % 7);
                                if (u % d || v % d)
                                    continue;
                                u /= d;
                                v /= d;
                                if (min(u, v) >= 0 && max(u, v) < 7)
                                    projection[a][b][c][i][j] = bit(7 * u + v);
                            }
}
Mask project(int a, int b, int c, Mask A, Mask B) {
    Mask ban = 0;
    auto &p = projection[a][b][c];
    EACH(i, A) EACH(j, B) ban |= p[i][j];
    return ban;
}

Mask canonical(Mask m) {
    Mask best = m;
    for (int k = 1; k < 8; k++) {
        Mask t = 0;
        EACH(i, m) {
            int r = i / 7, c = i % 7;
            if (k & 1)
                r = 6 - r;
            if (k & 2)
                c = 6 - c;
            if (k & 4)
                swap(r, c);
            t |= bit(r * 7 + c);
        }
        best = min(best, t);
    }
    return best;
}

// Enumerate completions by filling a most constrained remaining row.
// A row with fewer than two choices spends some of the remaining deficit.
template <class F> bool fill_rows(Mask free, Mask board, int rows, int deficit, F &visit) {
    if (!rows)
        return deficit == 0 && visit(board);
    int best = 8, r = -1, cost = 0;
    EACH(i, rows) {
        int n = count_bits(row[i] & (free | board));
        if (n < best) {
            best = n;
            r = i;
        }
        cost += max(0, 2 - n);
    }
    if (cost > deficit)
        return false;
    int rest = rows ^ (1 << r);
    int room = 2 - count_bits(row[r] & board);
    Mask choices = free & row[r];
    free &= ~row[r];
    if (deficit >= room && fill_rows(free, board, rest, deficit - room, visit))
        return true;
    if (!room)
        return false;
    while (choices) {
        int i = first_bit(choices);
        choices &= choices - 1;
        Mask next = free;
        EACH(k, board) next &= ~line[i][k];
        if (deficit >= room - 1 && fill_rows(next, board | bit(i), rest, deficit - room + 1, visit))
            return true;
        if (room == 1)
            continue;
        EACH(j, choices) {
            Mask cells = next;
            EACH(k, board) cells &= ~line[j][k];
            if (fill_rows(cells, board | bit(i) | bit(j), rest, deficit, visit))
                return true;
        }
    }
    return false;
}

template <class F> bool enumerate(Mask ban, int size, F visit) {
    int deficit = 14 - size;
    for (int i = 0; i < 7; i++) {
        deficit -= max(0, 2 - count_bits(col[i] & ~ban));
        if (deficit < 0)
            return false;
    }
    return fill_rows(all & ~ban, 0, 127, 14 - size, visit);
}

using Stack = array<Mask, 7>;
Mask forbidden(const Stack &s, int c) {
    Mask ban = 0;
    for (int a = 0; a < 7; a++)
        if (s[a])
            for (int b = 0; b < a; b++)
                if (s[b])
                    ban |= project(a, b, c, s[a], s[b]);
    return ban;
}
bool exists(Mask ban, int n) {
    return enumerate(ban, n, [](Mask) { return true; });
}
void fail(const Stack &s) {
    fprintf(stderr, "UNRESOLVED:");
    for (auto m : s)
        fprintf(stderr, " %llx", (unsigned long long)m);
    fprintf(stderr, "\n");
    exit(1);
}

// If some 13,13,13 progression exists, at most six further points
// can be missing from the 13-per-layer ceiling.
void extend_ap(Stack &s, int left) {
    int slack = left;
    int next = -1, tightest = -1;
    Mask ban = 0;
    for (int c = 0; c < 7; c++)
        if (!s[c]) {
            Mask b = forbidden(s, c);
            int lost = 0;
            while (lost <= slack && !exists(b, 13 - lost))
                lost++;
            slack -= lost;
            if (slack < 0)
                return;
            if (count_bits(b) > tightest) {
                tightest = count_bits(b);
                next = c;
                ban = b;
            }
        }
    if (next < 0)
        fail(s);
    for (int d = 0; d <= left; d++) {
        enumerate(ban, 13 - d, [&](Mask m) {
            s[next] = m;
            extend_ap(s, left - d);
            s[next] = 0;
            return false;
        });
    }
}

void extend_fixed(Stack &s, const array<int, 7> &sizes) {
    int next = -1, tightest = -1;
    Mask ban = 0;
    for (int i = 0; i < 7; i++)
        if (!s[i]) {
            Mask b = forbidden(s, i);
            if (count_bits(b) > tightest) {
                tightest = count_bits(b);
                next = i;
                ban = b;
            }
        }
    if (next < 0)
        fail(s);
    enumerate(ban, sizes[next], [&](Mask m) {
        s[next] = m;
        extend_fixed(s, sizes);
        s[next] = 0;
        return false;
    });
}

// start and step locate the four equally spaced layers in the oriented profile.
struct Pattern {
    int start, step;
    array<int, 7> sizes;
};
// Every profile missing a progression of 13s contains one of these windows,
// possibly reversed. Positions a,b,c,d are the order of enumeration.
// All four boards may be reduced to the displayed sizes by deleting points.
struct Window {
    int a, b, c, d;
    array<int, 4> sizes;
    vector<Pattern> profiles;
};

// The first board has 13 points, so its 1,954 representatives can be reused.
// clang-format off
vector<Window> windows = {
    {0,1,2,3,{13,13,12,10},{}},
    {1,2,3,0,{10,13,13,12},{}},
    {0,2,1,3,{13,12,13,10},{}},
    {0,1,2,3,{13,13,11,11},{}},
    {0,2,1,3,{13,11,13,11},{}},
    {0,2,1,3,{13,12,12,11},{}},
    {1,0,2,3,{12,13,12,11},{}}
};

// clang-format on
bool assign(const array<int, 7> &sizes, const array<int, 7> &rev) {
    for (auto &w : windows)
        for (int step = 1; step <= 2; step++)
            for (auto p : {sizes, rev})
                for (int i = 0; i + 3 * step < 7; i++) {
                    bool fits = true;
                    for (int j = 0; j < 4; j++)
                        if (p[i + step * j] < w.sizes[j])
                            fits = false;
                    if (fits) {
                        w.profiles.push_back({i, step, p});
                        return true;
                    }
                }
    return false;
}

void make_profiles() {
    // Generate every profile by distributing six deficits among seven layers.
    int count = 0, progressions = 0, other = 0;
    for (int code = 0; code < 823543; code++) {
        array<int, 7> sizes;
        int x = code, sum = 0, high = 0;
        for (int i = 0; i < 7; i++, x /= 7) {
            sizes[i] = 13 - x % 7;
            sum += sizes[i];
            if (sizes[i] == 13)
                high |= 1 << i;
        }
        if (sum != target)
            continue;
        count++;
        auto rev = sizes;
        reverse(rev.begin(), rev.end());
        if (sizes > rev)
            continue;
        if ((high & (high >> 1) & (high >> 2)) || (high & (high >> 2) & (high >> 4)) ||
            (high & (high >> 3) & (high >> 6))) {
            progressions++;
            continue;
        }
        other++;
        if (!assign(sizes, rev))
            abort();
    }
    printf("%d profiles, up to reversal %d with progression and %d without\n", count, progressions,
           other);
    if (count != 924 || other != 240)
        abort();
}

atomic<int> cursor{0};
vector<Mask> reps;
atomic<long long> triples{0}, quads{0};
using Column = array<Mask, 49>;

// Given board A at a, store the forbidden cells at c contributed by
// each cell at b. Unions distribute over the cells of both boards.
Column shadow(Mask A, int a, int b, int c) {
    Column table{};
    for (int j = 0; j < 49; j++)
        table[j] = project(a, b, c, A, bit(j));
    return table;
}
Mask blend(const Column &table, Mask B) {
    Mask m = 0;
    EACH(j, B) m |= table[j];
    return m;
}

using Quad = array<Mask, 4>;

// A translated stack has the same forbidden cells immediately to
// its left and right. The step-two case fills the even heights and
// tests height 1 first. An exact completion is required for every survivor.
void complete(const Window &w, const Quad &v) {
    Mask ban[3] = {};
    int capacity[3] = {14, 14, 14};
    for (const auto &p : w.profiles) {
        const int i = p.start;
        int side = p.step == 2 ? 2 : (i > 0);
        int next = side == 2 ? 1 : (side ? i - 1 : i + 4);
        if (capacity[side] == 14) {
            Stack s{};
            for (int j = 0; j < 4; j++)
                s[i + p.step * j] = v[j];
            ban[side] = forbidden(s, next);
            capacity[side] = min(13, 49 - count_bits(ban[side]));
        }
        if (capacity[side] < p.sizes[next])
            continue;
        if (!exists(ban[side], p.sizes[next])) {
            capacity[side] = p.sizes[next] - 1;
            continue;
        }
        Stack s{};
        for (int j = 0; j < 4; j++)
            s[i + p.step * j] = v[j];
        extend_fixed(s, p.sizes);
    }
}

void worker(const Window *window, const vector<Column> &cache) {
    long long t = 0, q = 0;
    // A null window requests triples at equally spaced heights.
    Window ap{0, 1, 2, 3, {13, 13, 13, 0}, {}};
    const Window &w = window ? *window : ap;
    int a = w.a, b = w.b, c = w.c, d = w.d;
    const auto &second = boards[w.sizes[b]];
    for (;;) {
        size_t id = cursor++;
        if (id >= reps.size())
            break;
        Mask A = reps[id];
        Column block = shadow(A, a, b, c), base = shadow(A, a, b, d), ac = shadow(A, a, c, d);
        for (size_t j = 0; j < second.size(); j++) {
            Mask B = second[j];
            Mask ban = blend(block, B), ab = blend(base, B);
            enumerate(ban, w.sizes[c], [&](Mask C) {
                t++;
                if (!window) {
                    for (int step = 1; step <= 3; step++)
                        for (int i = 0; i + 2 * step < 7; i++) {
                            Stack s{};
                            s[i] = A;
                            s[i + step] = B;
                            s[i + 2 * step] = C;
                            extend_ap(s, 91 - target);
                        }
                } else {
                    Mask ban4 = ab;
                    EACH(k, C) ban4 |= ac[k] | cache[j][k];
                    enumerate(ban4, w.sizes[d], [&](Mask D) {
                        q++;
                        Quad v;
                        v[a] = A;
                        v[b] = B;
                        v[c] = C;
                        v[d] = D;
                        complete(w, v);
                        return false;
                    });
                }
                return false;
            });
        }
    }
    triples += t;
    quads += q;
}
void no_full(const Window *w, int jobs) {
    cursor = 0;
    triples = 0;
    quads = 0;
    vector<Column> cache;
    if (w) {
        const auto &second = boards[w->sizes[w->b]];
        cache.reserve(second.size());
        for (auto m : second)
            cache.push_back(shadow(m, w->b, w->c, w->d));
    }
    vector<thread> pool;
    for (int i = 0; i < jobs; i++)
        pool.emplace_back(worker, w, cref(cache));
    for (auto &t : pool)
        t.join();
    if (w) {
        for (int n : w->sizes)
            printf("%d ", n);
        printf("(%zu profiles)", w->profiles.size());
    } else
        printf("Progression");
    printf(" triples %lld quads %lld, no completion\n", triples.load(), quads.load());
    fflush(stdout);
}
// Three perpendicular full layers. In each remaining x-layer, its
// intersection with the two other full layers fixes a row and a column.
int row_bits(Mask b, int i) { return (b >> (7 * i)) & 127; }
int col_bits(Mask b, int i) {
    int m = 0;
    for (int j = 0; j < 7; j++)
        m |= ((b >> (7 * j + i)) & 1) << j;
    return m;
}
int key(Mask m, int b, int c) { return row_bits(m, b) * 128 + col_bits(m, c); }
vector<Mask> index_by_cross[3][16384];
long long crossed = 0, survived = 0;
void cross_search(Stack &s, int b, int c, int fixed, int left) {
    // Bits in fixed denote layers with only their cross fixed so far.
    if (!fixed)
        fail(s);
    Mask bans[7] = {};
    int cap[7] = {}, total = 0, next = -1;
    EACH(i, fixed) {
        Mask ban = bans[i] = forbidden(s, i);
        if (ban & s[i])
            return;
        int k = key(s[i], b, c);
        int n = 14;
        for (; n >= 12; n--) {
            auto &v = index_by_cross[n - 12][k];
            if (any_of(v.begin(), v.end(), [&](Mask m) { return !(m & ban); }))
                break;
        }
        cap[i] = n;
        total += n;
        if (next < 0 || cap[next] < n)
            next = i;
    }
    if (total < left)
        return;
    survived++;
    Mask old = s[next];
    // Only sizes >= 12 are indexed. For smaller sizes enumerate under
    // the exact forced row and column, excluding all their secants.
    int k = key(old, b, c);
    for (int n = cap[next]; n >= max(left - total + cap[next], 12); n--)
        for (Mask v : index_by_cross[n - 12][k])
            if (!(v & bans[next])) {
                s[next] = v;
                cross_search(s, b, c, fixed ^ (1 << next), left - n);
                s[next] = old;
            }
    for (int n = 11; n >= max(count_bits(old), left - total + cap[next]); n--) {
        Mask free = all & ~bans[next] & ~row[b] & ~col[c];
        EACH(i, old) EACH(j, old) if (i != j) free &= ~line[i][j];
        auto visit = [&](Mask v) {
            s[next] = v;
            cross_search(s, b, c, fixed ^ (1 << next), left - n);
            s[next] = old;
            return false;
        };
        fill_rows(free, old, 127 ^ (1 << b), 14 - n, visit);
    }
}
void crosses() {
    for (int b = 0; b <= 3; b++)
        for (int c = b; c <= 3; c++) {
            for (int n = 12; n <= 14; n++)
                for (Mask m : boards[n])
                    index_by_cross[n - 12][key(m, b, c)].push_back(m);
            for (int a = 0; a <= b; a++)
                for (Mask A : boards[14])
                    for (Mask B : boards[14])
                        if (row_bits(A, b) == row_bits(B, a))
                            for (Mask C : boards[14])
                                if (col_bits(A, c) == row_bits(C, a) &&
                                    col_bits(B, c) == col_bits(C, b)) {
                                    crossed++;
                                    Stack s{};
                                    s[a] = A;
                                    EACH(i, B) s[i / 7] |= bit(7 * b + i % 7);
                                    EACH(i, C) s[i / 7] |= bit(7 * (i % 7) + c);
                                    if (!(forbidden(s, a) & A))
                                        cross_search(s, b, c, 127 ^ (1 << a), target - 14);
                                }
            for (auto &table : index_by_cross)
                for (auto &v : table)
                    v.clear();
        }
    printf("%lld consistent crosses, %lld branches, no completion\n", crossed, survived);
}

void setup() {
    for (int i = 0; i < 49; i++) {
        row[i / 7] |= bit(i);
        col[i % 7] |= bit(i);
        for (int j = 0; j < 49; j++)
            if (i != j)
                for (int k = 0; k < 49; k++)
                    if ((i / 7 - k / 7) * (j % 7 - k % 7) == (i % 7 - k % 7) * (j / 7 - k / 7))
                        line[i][j] |= bit(k);
    }
    catalogue(0, 0, 0, row[0]);
    for (int m = 12; m <= 14; m++)
        printf("%d: %zu\n", m, boards[m].size());
    prepare();
    for (int n = 12; n <= 14; n++) {
        vector<Mask> other;
        enumerate(0, n, [&](Mask m) {
            other.push_back(m);
            return false;
        });
        auto sorted = boards[n];
        sort(sorted.begin(), sorted.end());
        sort(other.begin(), other.end());
        if (sorted != other || adjacent_find(sorted.begin(), sorted.end()) != sorted.end())
            abort();
    }
    // Recompute every secant by walking its primitive lattice direction.
    for (int a = 0; a < 7; a++)
        for (int b = 0; b < 7; b++)
            if (a != b)
                for (int i = 0; i < 49; i++)
                    for (int j = 0; j < 49; j++) {
                        int dx = b - a, dy = j / 7 - i / 7, dz = j % 7 - i % 7;
                        int g = gcd(dx, gcd(dy, dz));
                        Stack expected{};
                        for (int k = -6; k <= 6; k++) {
                            int x = a + k * (dx / g), y = i / 7 + k * (dy / g),
                                z = i % 7 + k * (dz / g);
                            if (x != a && x != b && min({x, y, z}) >= 0 && max({x, y, z}) < 7)
                                expected[x] = bit(7 * y + z);
                        }
                        for (int c = 0; c < 7; c++)
                            if (projection[a][b][c][i][j] != expected[c])
                                abort();
                    }
    make_profiles();
    for (auto A : boards[13])
        if (A == canonical(A))
            reps.push_back(A);
}

int main(int argc, char **argv) {
    string part = argc == 1 ? "all" : argv[1];
    if (argc > 2 || (part != "all" && part != "fast" && part != "end" && part != "middle")) {
        fprintf(stderr, "usage: planes [all|fast|end|middle]\n");
        return 2;
    }
    setup();
    if (reps.size() != 1954)
        abort();
    for (const auto &w : windows) {
        auto order = array<int, 4>{w.a, w.b, w.c, w.d};
        sort(order.begin(), order.end());
        if (order != array<int, 4>{0, 1, 2, 3} || w.sizes[w.a] != 13 || w.sizes[w.b] < 12)
            abort();
    }
    fflush(stdout);
    if (part == "all" || part == "fast") {
        crosses();
        no_full(nullptr, 8);
    }
    for (const auto &w : windows)
        if (!w.profiles.empty()) {
            string group = w.sizes[w.b] == 13 ? "fast" : (w.a == 0 ? "end" : "middle");
            if (part == "all" || group == part)
                no_full(&w, 8);
        }
    if (part == "all")
        puts("No legal 85-point set. Upper bound 84.");
    else
        puts("Partial check only.");
    return 0;
}
