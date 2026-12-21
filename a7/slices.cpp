// Every legal set of k points in the n-cube (3 <= n <= 7) invariant under a symmetry s
// of order two. Cut the cube into parallel slices that s maps to themselves.
// Each slice then holds a legal board invariant under s, and there are few of them.
//   type 2  half turn   (x,y,z) -> (m-x, m-y, z)    slices z = c
//   type 3  mirror      (x,y,z) -> (m-x, y, z)      slices z = c
//   type 4  half turn   (x,y,z) -> (m-x, z, y)      slices y+z = c
//   type 5  mirror      (x,y,z) -> (y, x, z)        slices z = c        (m = n-1)
// With the central inversion these are all classes of order two in the cube group.
// The inversion is settled by parity: a set that contains the centre and one more
// point contains three points of a line, so an invariant set with at least three
// points has an even number of them.
//
// For the half turns a point on the axis is the midpoint of every pair in its
// slice, so it is alone there. At most two such slices exist. They are placed first
// and every other slice holds an even number of points.
// Slices of equal capacity: let A be a fullest slice and B a fullest other one, with
// ties broken by position. Otherwise (type 4) start with the two widest slices.
// Then repeatedly take the open slice with the fewest boards that still fit. A branch
// stops when the largest fitting boards cannot supply the missing points.
// Each set is reached once. Every result is checked from its coordinates.
// Usage: slices n type k [threads] [print [control-file]]
// A control file holds n followed by one known solution as x y z rows.
// Require its choices until only three slices are open, then enumerate freely.
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <random>
#include <set>
#include <thread>
#include <vector>
using namespace std;
using Mask = uint64_t;
using Point = array<int, 3>;
int n, type, target, slices;
Mask bit(int i) { return Mask(1) << i; }
int size(Mask m) { return __builtin_popcountll(m); }
int low(Mask m) { return __builtin_ctzll(m); }
#define EACH(i, s) for (Mask r##i = (s), i; r##i && ((i = low(r##i)), true); r##i &= r##i - 1)
bool flat(const Point &a, const Point &b, const Point &c) {
    int u[3], v[3];
    for (int i = 0; i < 3; i++)
        u[i] = b[i] - a[i], v[i] = c[i] - a[i];
    return u[0] * v[1] == u[1] * v[0] && u[0] * v[2] == u[2] * v[0] && u[1] * v[2] == u[2] * v[1];
}
Point image(const Point &p) {
    int m = n - 1;
    if (type == 2)
        return {m - p[0], m - p[1], p[2]};
    if (type == 3)
        return {m - p[0], p[1], p[2]};
    if (type == 4)
        return {m - p[0], p[2], p[1]};
    return {p[1], p[0], p[2]};
}
int height(const Point &p) { return type == 4 ? p[1] + p[2] : p[2]; }
Point place(int c, int i) { return {i / 7, i % 7, type == 4 ? c - i % 7 : c}; }
int local(const Point &p) { return 7 * p[0] + p[1]; }
Mask cells[13];
vector<Mask> boards[13][15];
Mask axis[13]; // the point of slice c fixed by a half turn
static Mask hit[13][13][13][49][49];
void catalogue(int c, const vector<Mask> &orbits, size_t from, Mask m) {
    boards[c][size(m)].push_back(m);
    for (size_t k = from; k < orbits.size(); k++) {
        Mask t = m | orbits[k];
        bool ok = true;
        EACH(i, orbits[k]) EACH(j, t) if (j != i) EACH(l, t) if (l < j && l != i)
            ok &= !flat(place(c, i), place(c, j), place(c, l));
        if (ok)
            catalogue(c, orbits, k + 1, t);
    }
}
void setup() {
    slices = type == 4 ? 2 * n - 1 : n;
    for (int x = 0; x < n; x++)
        for (int y = 0; y < n; y++)
            for (int z = 0; z < n; z++)
                cells[height({x, y, z})] |= bit(local({x, y, z}));
    for (int c = 0; c < slices; c++) {
        vector<Mask> orbits;
        EACH(i, cells[c]) {
            int j = local(image(place(c, i)));
            if (height(image(place(c, i))) != c)
                abort();
            if (j >= (int)i)
                orbits.push_back(bit(i) | bit(j));
            if (j == (int)i && type % 2 == 0)
                axis[c] |= bit(i);
        }
        catalogue(c, orbits, 0, 0);
    }
    // Where the line through cell i of slice a and cell j of slice b meets slice c.
    for (int a = 0; a < slices; a++)
        for (int b = 0; b < slices; b++)
            for (int c = 0; c < slices; c++)
                if (a != b && b != c && a != c)
                    EACH(i, cells[a]) EACH(j, cells[b]) {
                        Point p = place(a, i), q = place(b, j), r;
                        bool whole = true;
                        for (int t = 0; t < 3; t++) {
                            int top = p[t] * (b - a) + (q[t] - p[t]) * (c - a);
                            whole &= top % (b - a) == 0;
                            r[t] = top / (b - a);
                            whole &= r[t] >= 0 && r[t] < n;
                        }
                        if (whole) {
                            if (!flat(p, q, r) || height(r) != c)
                                abort();
                            hit[a][b][c][i][j] = bit(local(r));
                        }
                    }
}
struct State {
    array<Mask, 13> s{}, ban{};
    int open = 0, need = 0;
    array<int, 13> cap{};
    bool even = false; // remaining boards have even size
};
atomic<long long> found{0}, nodes{0};
bool show;
mutex out;
void put(State &t, int c, Mask m) {
    t.open &= ~(1 << c);
    for (int a = 0; a < slices; a++)
        if (t.s[a])
            for (int d = 0; d < slices; d++)
                if (t.open >> d & 1)
                    EACH(i, t.s[a]) EACH(j, m) t.ban[d] |= hit[a][c][d][i][j];
    t.s[c] = m;
    t.need -= size(m);
}
void finish(const State &t) {
    vector<Point> p;
    for (int c = 0; c < slices; c++)
        EACH(i, t.s[c]) p.push_back(place(c, i));
    set<Point> q(p.begin(), p.end());
    bool ok = (int)q.size() == target;
    for (auto &a : p)
        ok &= q.count(image(a)) > 0;
    for (size_t i = 0; i < p.size(); i++)
        for (size_t j = 0; j < i; j++)
            for (size_t k = 0; k < j; k++)
                ok &= !flat(p[i], p[j], p[k]);
    if (!ok)
        abort();
    found++;
    if (show) {
        lock_guard<mutex> g(out);
        printf("SET");
        for (auto &a : p)
            printf(" %d%d%d", a[0], a[1], a[2]);
        puts("");
        fflush(stdout);
    }
}
bool control;
array<Mask, 13> witness{};
void read_control(const char *path) {
    FILE *f = fopen(path, "r");
    int side, x, y, z;
    if (!f || fscanf(f, "%d", &side) != 1 || side != n)
        abort();
    for (int i = 0; i < target; i++) {
        if (fscanf(f, "%d%d%d", &x, &y, &z) != 3)
            abort();
        Point p{x, y, z};
        witness[height(p)] |= bit(local(p));
    }
    fclose(f);
    control = true;
}
#ifndef SLICES_LIBRARY
void search(State t, long long &count) {
    count++;
    if (!t.open) {
        if (t.need == 0)
            finish(t);
        return;
    }
    int sum = 0, order[13], k = 0;
    for (int c = 0; c < slices; c++)
        if (t.open >> c & 1) {
            // At most two points on each of the rows x = const and y = const.
            int r = 0, q = 0;
            Mask f = cells[c] & ~t.ban[c];
            for (int i = 0; i < 7; i++) {
                r += min(2, size(f & (Mask(127) << 7 * i)));
                q += min(2, size(f & (Mask(0x40810204081) << i)));
            }
            t.cap[c] = min({t.cap[c], r, q});
            sum += t.cap[c];
            order[k++] = c;
        }
    if (sum < t.need)
        return;
    sort(order, order + k, [&](int a, int b) { return size(t.ban[a] & cells[a]) > size(t.ban[b] & cells[b]); });
    for (int i = 0; i < k; i++) {
        int c = order[i];
        for (;;) {
            bool fits = false;
            int v = t.cap[c];
            if (!(t.even && v % 2))
                for (Mask m : boards[c][v])
                    if (!(m & t.ban[c])) {
                        fits = true;
                        break;
                    }
            if (fits)
                break;
            t.cap[c]--;
            if (--sum < t.need)
                return;
        }
    }
    int best = -1;
    long long fewest = 1LL << 60;
    for (int i = 0; i < k; i++) {
        int c = order[i];
        long long w = 0;
        for (int v = max(0, t.need - (sum - t.cap[c])); v <= t.cap[c] && w < fewest; v++)
            if (!(t.even && v % 2))
                for (Mask m : boards[c][v])
                    w += !(m & t.ban[c]);
        if (w < fewest)
            fewest = w, best = c;
    }
    for (int v = t.cap[best]; v >= max(0, t.need - (sum - t.cap[best])); v--)
        if (!(t.even && v % 2))
            for (Mask m : boards[best][v])
                if (!(m & t.ban[best]) && (!control || k <= 3 || witness[best] == m)) {
                    State u = t;
                    put(u, best, m);
                    search(u, count);
                }
}
struct Job {
    State t;
    int a; // slice of the first board
    Mask A;
};
int main(int argc, char **argv) {
    if (argc < 4 || argc > 7)
        return 2;
    n = atoi(argv[1]), type = atoi(argv[2]), target = atoi(argv[3]);
    int threads = argc > 4 ? atoi(argv[4]) : 10;
    show = argc > 5;
    if (n < 3 || n > 7 || type < 2 || type > 5 || threads < 1)
        return 2;
    setup();
    if (argc == 7)
        read_control(argv[6]);
    auto t0 = chrono::steady_clock::now();
    vector<State> starts;
    State s;
    s.open = (1 << slices) - 1;
    s.need = target;
    for (int c = 0; c < slices; c++)
        for (int v = 0; v < 15; v++)
            if (boards[c][v].size())
                s.cap[c] = v;
    if (type % 2)
        starts.push_back(s);
    else
        for (int x = 0; x < 1 << slices; x++) { // slices holding one axis point
            bool ok = size(x) <= 2 && (target - size(x)) % 2 == 0;
            for (int c = 0; c < slices; c++)
                ok &= !(x >> c & 1) || axis[c];
            if (control)
                for (int c = 0; c < slices; c++)
                    ok &= bool(x >> c & 1) == bool(witness[c] & axis[c]);
            if (!ok)
                continue;
            State t = s;
            t.even = true;
            for (int c = 0; c < slices; c++)
                if (x >> c & 1)
                    put(t, c, axis[c]);
            starts.push_back(t);
        }
    vector<Job> jobs;
    for (auto &t : starts) {
        if (size(t.open) == 1) { // n=3, type 2, two axis points
            long long count = 0;
            search(t, count);
            nodes += count;
            continue;
        }
        int wide[2] = {-1, -1};
        if (type == 4)
            for (int c = 0; c < slices; c++)
                if (t.open >> c & 1) {
                    auto w = [&](int i) { return i < 0 ? -1 : size(cells[i]); };
                    if (w(c) > w(wide[0]))
                        wide[1] = wide[0], wide[0] = c;
                    else if (w(c) > w(wide[1]))
                        wide[1] = c;
                }
        for (int a = 0; a < slices; a++)
            if ((t.open >> a & 1) && (type != 4 || a == wide[0]))
                for (int v = 0; v <= t.cap[a]; v++) {
                    if (t.even && v % 2)
                        continue;
                    State u = t;
                    int sum = v;
                    for (int c = 0; c < slices; c++)
                        if ((t.open >> c & 1) && c != a) {
                            if (type != 4)
                                u.cap[c] = min(u.cap[c], c < a ? v - 1 : v);
                            sum += max(0, u.cap[c]);
                            if (u.cap[c] < 0)
                                sum = -1000;
                        }
                    if (sum < t.need)
                        continue;
                    for (Mask A : boards[a][v])
                        if (!control || witness[a] == A)
                            jobs.push_back({u, a, A});
                }
    }
    printf("n %d type %d target %d: %zu axis choices, %zu first boards\n", n, type, target, starts.size(), jobs.size());
    fflush(stdout);
    shuffle(jobs.begin(), jobs.end(), mt19937(1)); // progress then predicts the total time
    atomic<size_t> next{0}, done{0};
    vector<thread> pool;
    for (int w = 0; w < threads; w++)
        pool.emplace_back([&] {
            for (size_t i; (i = next++) < jobs.size();) {
                long long count = 0;
                auto &j = jobs[i];
                State t = j.t;
                put(t, j.a, j.A);
                int wide = -1;
                for (int c = 0; c < slices; c++)
                    if ((t.open >> c & 1) && (wide < 0 || size(cells[c]) > size(cells[wide])))
                        wide = c;
                for (int b = 0; b < slices; b++)
                    if ((t.open >> b & 1) && (type != 4 || b == wide))
                        for (int v = 0; v <= t.cap[b]; v++) {
                            if (t.even && v % 2)
                                continue;
                            State u = t;
                            int sum = v;
                            for (int c = 0; c < slices; c++)
                                if ((t.open >> c & 1) && c != b) {
                                    if (type != 4)
                                        u.cap[c] = min(u.cap[c], c < b ? v - 1 : v);
                                    sum += max(0, u.cap[c]);
                                    if (u.cap[c] < 0)
                                        sum = -1000;
                                }
                            if (sum < t.need)
                                continue;
                            for (Mask B : boards[b][v])
                                if (!(B & t.ban[b]) && (!control || witness[b] == B)) {
                                    State z = u;
                                    put(z, b, B);
                                    search(z, count);
                                }
                        }
                nodes += count;
                size_t d = ++done;
                if (jobs.size() >= 200 && d % (jobs.size() / 200) == 0) {
                    lock_guard<mutex> g(out);
                    printf("%zu of %zu, %.0f s, %lld nodes, %lld found\n", d, jobs.size(),
                           chrono::duration<double>(chrono::steady_clock::now() - t0).count(), nodes.load(), found.load());
                    fflush(stdout);
                }
            }
        });
    for (auto &p : pool)
        p.join();
    printf("%s n %d type %d target %d: %lld sets, %lld nodes, %.0f s\n", control ? "CONTROL" : "DONE", n, type, target, found.load(), nodes.load(),
           chrono::duration<double>(chrono::steady_clock::now() - t0).count());
}
#endif
