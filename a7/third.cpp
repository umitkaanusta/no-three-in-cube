// Exhaustive search for legal sets in the 7-cube that are invariant under
// (x,y,z) -> (y,z,x). Every symmetry of order 3 is conjugate to this one.
// Points off the diagonal x=y=z come in orbits of three. With k points in total
// and a of them on the diagonal, k - a is divisible by 3 and a is at most 2.
// Off-diagonal orbits meet each of the 49 rows parallel to the x-axis at most
// once per orbit, and these rows contain every point of the set exactly once.
// So the shortages 2-|row| add up to 98-k. Branch on a row with few choices and
// drop a branch when the forced shortages exceed that total.
// Usage: third k [threads]      prints every invariant legal set with k points
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <set>
#include <thread>
#include <vector>
using namespace std;
using Set = unsigned __int128;
Set one(int i) { return Set(1) << i; }
int count(Set s) { return __builtin_popcountll(uint64_t(s)) + __builtin_popcountll(uint64_t(s >> 64)); }
int first(Set s) { return uint64_t(s) ? __builtin_ctzll(uint64_t(s)) : 64 + __builtin_ctzll(uint64_t(s >> 64)); }
using Point = array<int, 3>;
vector<vector<Point>> orbits;
vector<Set> rows;
vector<array<Set, 128>> bad2; // third orbits excluded by two chosen ones
vector<Set> bad1;             // orbits excluded by one chosen one
bool collinear(const Point &a, const Point &b, const Point &c) {
    int u[3], v[3];
    for (int i = 0; i < 3; i++)
        u[i] = b[i] - a[i], v[i] = c[i] - a[i];
    return u[0] * v[1] == u[1] * v[0] && u[0] * v[2] == u[2] * v[0] && u[1] * v[2] == u[2] * v[1];
}
bool legal(const vector<Point> &p) {
    for (size_t i = 0; i < p.size(); i++)
        for (size_t j = 0; j < i; j++)
            for (size_t k = 0; k < j; k++)
                if (collinear(p[i], p[j], p[k]))
                    return false;
    return true;
}
vector<Point> join(initializer_list<int> ids) {
    vector<Point> p;
    for (int i : ids)
        p.insert(p.end(), orbits[i].begin(), orbits[i].end());
    return p;
}
int budget, target;
atomic<long long> nodes{0}, found{0};
mutex out;
struct State {
    Set chosen = 0, free = 0;
    uint64_t open = 0; // rows not yet decided
    int spent = 0;     // shortages in decided rows
};
void add(State &s, int o) {
    Set ban = bad1[o];
    for (Set r = s.chosen; r; r &= r - 1)
        ban |= bad2[o][first(r)];
    s.chosen |= one(o);
    s.free &= ~(ban | one(o));
}
template <class F> void branch(State s, F &&next) {
    int best = 1000, row = -1, total = s.spent;
    for (uint64_t r = s.open; r; r &= r - 1) {
        int i = __builtin_ctzll(r), have = count(rows[i] & s.chosen);
        int can = have == 2 ? 0 : count(rows[i] & s.free);
        if (can == 0) { // nothing left to decide here
            s.open &= ~(uint64_t(1) << i);
            s.spent += 2 - have;
            total += 2 - have;
            continue;
        }
        int miss = max(0, 2 - have - can);
        total += miss;
        int ways = have ? can + 1 : 1 + can + can * (can - 1) / 2;
        if (ways < best)
            best = ways, row = i;
    }
    if (total > budget)
        return;
    if (row < 0) {
        if (s.spent == budget) {
            vector<Point> p;
            for (Set r = s.chosen; r; r &= r - 1)
                for (auto &q : orbits[first(r)])
                    p.push_back(q);
            if (!legal(p) || (int)p.size() != target)
                abort();
            found++;
            lock_guard<mutex> g(out);
            printf("SET");
            for (auto &q : p)
                printf(" %d%d%d", q[0], q[1], q[2]);
            puts("");
            fflush(stdout);
        }
        return;
    }
    s.open &= ~(uint64_t(1) << row);
    int have = count(rows[row] & s.chosen);
    Set c = rows[row] & s.free;
    s.free &= ~c;
    State z = s;
    z.spent += 2 - have;
    for (Set i = c; i; i &= i - 1) {
        State t = s;
        // Restore the row's own cells only while testing the second choice.
        t.free |= c;
        add(t, first(i));
        Set rest = t.free & c & (i & (i - 1));
        t.free &= ~c;
        if (have == 0) {
            for (Set j = rest; j; j &= j - 1) {
                State v = t;
                v.free |= one(first(j));
                add(v, first(j));
                next(v);
            }
            t.spent++;
        }
        next(t);
    }
    next(z);
}
void search(const State &s, long long &n) {
    n++;
    branch(s, [&](const State &t) { search(t, n); });
}
int main(int argc, char **argv) {
    target = atoi(argv[1]);
    int threads = argc > 2 ? atoi(argv[2]) : 12;
    budget = 98 - target;
    set<Point> seen;
    for (int x = 0; x < 7; x++)
        for (int y = 0; y < 7; y++)
            for (int z = 0; z < 7; z++)
                if (!seen.count({x, y, z})) {
                    vector<Point> o{{x, y, z}};
                    if (!(x == y && y == z))
                        o.push_back({y, z, x}), o.push_back({z, x, y});
                    for (auto &p : o)
                        seen.insert(p);
                    orbits.push_back(o);
                }
    int n = orbits.size();
    if (n != 119)
        abort();
    rows.assign(49, 0), bad1.assign(n, 0), bad2.assign(n, {});
    State s;
    Set diagonal = 0;
    for (int i = 0; i < n; i++) {
        if (orbits[i].size() == 1)
            diagonal |= one(i);
        if (legal(orbits[i]))
            s.free |= one(i);
        for (auto &p : orbits[i]) {
            if (rows[7 * p[1] + p[2]] & one(i))
                abort();
            rows[7 * p[1] + p[2]] |= one(i);
        }
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j) {
                if (!legal(join({i, j})))
                    bad1[i] |= one(j);
                for (int k = 0; k < n; k++)
                    if (k != i && k != j && !legal(join({i, j, k})))
                        bad2[i][j] |= one(k);
            }
    s.open = (uint64_t(1) << 49) - 1;
    auto t0 = chrono::steady_clock::now();
    vector<int> d;
    for (Set r = diagonal; r; r &= r - 1)
        d.push_back(first(r));
    vector<State> jobs;
    for (int mask = 0; mask < 128; mask++) {
        int a = __builtin_popcount(mask);
        if (a > 2 || (target - a) % 3)
            continue;
        State t = s;
        t.free &= ~diagonal;
        for (int i = 0; i < 7; i++)
            if (mask >> i & 1)
                add(t, d[i]);
        jobs.push_back(t);
    }
    size_t starts = jobs.size();
    while (jobs.size() && jobs.size() < 60000) { // split the top of the tree
        vector<State> more;
        for (auto &j : jobs)
            branch(j, [&](const State &t) { more.push_back(t); });
        jobs.swap(more);
    }
    printf("target %d, %zu diagonal choices, %zu jobs\n", target, starts, jobs.size());
    fflush(stdout);
    atomic<size_t> next{0};
    vector<thread> pool;
    for (int t = 0; t < threads; t++)
        pool.emplace_back([&] {
            for (size_t i; (i = next++) < jobs.size();) {
                long long c = 0;
                search(jobs[i], c);
                nodes += c;
                if ((i + 1) % (jobs.size() / 10) == 0) {
                    lock_guard<mutex> g(out);
                    printf("%zu of %zu jobs, %.0f s, %lld nodes, %lld found\n", i + 1, jobs.size(),
                           chrono::duration<double>(chrono::steady_clock::now() - t0).count(),
                           nodes.load(), found.load());
                    fflush(stdout);
                }
            }
        });
    for (auto &t : pool)
        t.join();
    printf("DONE target %d: %lld sets, %lld nodes, %.0f s\n", target, found.load(), nodes.load(),
           chrono::duration<double>(chrono::steady_clock::now() - t0).count());
}
