// Legal sets in the n-cube (n odd) invariant under the half turn
// s(x,y,z) = (n-1-x, z, y) whose unique fixed point is F = (m,t,t), m = (n-1)/2.
// No other point of the axis x = m, y = z can occur: two fixed points and F would
// leave an odd count only with exactly one fixed point. (A set of odd size has an
// odd number of fixed points; three fixed points are collinear, so exactly one.)
//
// Rows parallel to x: s maps row (y,z) onto row (z,y), reversing x.
//   * For y < z the two rows form one unit. The unit holds the points of row (y,z),
//     0, 1 or 2 of them, and their images: weight 2 per point.
//   * A diagonal row (y,y) with y != t is mapped to itself; its points come in pairs
//     {x, n-1-x}, x < m, and the row holds at most one pair: weight 2.
//   * The row (t,t) holds F, which is the midpoint of every pair in it: nothing else.
// So the size is 1 + 2*(units used), and with U = 2*C(n,2) + (n-1) the shortfall from
// full units is exactly U - (k-1)/2. Branch on the unit with the fewest open cells,
// fullest choices first; prune when the shortfall forced by blocked cells exceeds
// the budget. A cell is blocked when it lies on a line through two chosen points.
// Points are added one at a time with that test, so every chosen set is legal;
// each completed set is checked again by brute force. Each set is reached once:
// units are filled in some order and each unit's content is determined by the set.
// Usage: [THREADS=10] [CUT=2] endpoint n t k [print]
// Prints SET lines and a DONE line with counts; progress goes to stderr.
// The first CUT levels are expanded in one thread and their states become jobs.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <vector>
#include <atomic>
#include <mutex>
#include <random>
#include <thread>
using namespace std;
int n, m, t, k, C, budget0;
bool show;
vector<vector<int>> on;
thread_local vector<int> blk, in, S;
int cell(int x, int y, int z) { return (x * n + y) * n + z; }
int X(int c) { return c / (n * n); }
int Y(int c) { return c / n % n; }
int Z(int c) { return c % n; }
int image(int c) { return cell(n - 1 - X(c), Z(c), Y(c)); }
bool can(int p) { return !in[p] && blk[p] == 0; }
bool usable(int p) {
    if (X(p) == m && Y(p) == Z(p)) return false;
    if (Y(p) == t && Z(p) == t) return false;
    return can(p) && can(image(p));
}
void add(int p) {
    for (int q : S)
        for (int c : on[p * C + q]) blk[c]++;
    in[p] = 1;
    S.push_back(p);
}
void undo() {
    int p = S.back();
    S.pop_back();
    in[p] = 0;
    for (int q : S)
        for (int c : on[p * C + q]) blk[c]--;
}
// Try to add the listed points in order; on failure undo and return false.
bool place(const vector<int> &pts) {
    size_t done = 0;
    for (int p : pts) {
        if (!can(p)) break;
        add(p);
        done++;
    }
    if (done == pts.size()) return true;
    while (done--) undo();
    return false;
}
struct Unit {
    bool diag;
    int y, z;
    vector<int> cells; // representative cells (x,y,z): for diag only x < m
};
vector<Unit> units;
thread_local long long nodes = 0;
std::atomic<long long> found{0}, totalNodes{0};
std::mutex outLock;
// Splitting: below depth cut, record the state as a job instead of searching.
thread_local int depth = 0, cut = -1;
struct Job { vector<int> pts; unsigned left; int budget; };
vector<Job> jobs;
// Open representative cells of a unit (cell and its image both addable).
int open(const Unit &u, int *list) {
    int c = 0;
    for (int p : u.cells)
        if (can(p) && can(image(p))) list[c++] = p;
    return c;
}
void verify() {
    for (size_t a = 0; a < S.size(); a++)
        for (size_t b = 0; b < a; b++)
            for (size_t c = 0; c < b; c++) {
                int p = S[a], q = S[b], r = S[c];
                int u[3] = {X(q) - X(p), Y(q) - Y(p), Z(q) - Z(p)}, v[3] = {X(r) - X(p), Y(r) - Y(p), Z(r) - Z(p)};
                if (u[0] * v[1] == u[1] * v[0] && u[0] * v[2] == u[2] * v[0] && u[1] * v[2] == u[2] * v[1]) abort();
            }
    vector<int> sorted = S;
    sort(sorted.begin(), sorted.end());
    for (int p : S)
        if (!binary_search(sorted.begin(), sorted.end(), image(p))) abort();
    if ((int)S.size() != k) abort();
}
void search(unsigned left, int budget) {
    if (depth == cut) {
        jobs.push_back({S, left, budget});
        return;
    }
    struct D { D() { depth++; } ~D() { depth--; } } guard;
    nodes++;
    if (!left) {
        if (budget == 0) {
            verify();
            found++;
            if (show) {
                lock_guard<mutex> g(outLock);
                printf("SET");
                for (int p : S) printf(" %d%d%d", X(p), Y(p), Z(p));
                printf("\n");
            }
        }
        return;
    }
    int forced = 0, best = -1, bestOpen = 1 << 30, list[8];
    for (int i = 0; i < (int)units.size(); i++)
        if (left >> i & 1) {
            int o = open(units[i], list);
            int cap = units[i].diag ? 1 : 2;
            forced += max(0, cap - o);
            int w = units[i].diag ? o : o * (o + 1) / 2;
            if (w < bestOpen) bestOpen = w, best = i;
        }
    if (forced > budget) return;
    // Lines parallel to y hold at most two points; their shortages sum to exactly
    // n*n*2 - k. A cell is usable if it and its image are addable and it is not
    // on the axis or in row (t,t).
    int yshort = 0;
    for (int x = 0; x < n; x++)
        for (int z = 0; z < n; z++) {
            int have = 0;
            for (int y = 0; y < n && have < 2; y++) {
                int p = cell(x, y, z);
                if (in[p]) have++;
                else if (usable(p)) have++;
            }
            yshort += 2 - have;
        }
    if (yshort > 2 * n * n - k) return;
    const Unit &u = units[best];
    int o = open(u, list);
    unsigned rest = left & ~(1u << best);
    if (!u.diag)
        for (int a = 0; a < o; a++)
            for (int b = a + 1; b < o; b++)
                if (place({list[a], image(list[a]), list[b], image(list[b])})) {
                    search(rest, budget);
                    for (int r = 0; r < 4; r++) undo();
                }
    for (int a = 0; a < o; a++)
        if (budget >= (u.diag ? 0 : 1) && place({list[a], image(list[a])})) {
            search(rest, budget - (u.diag ? 0 : 1));
            undo(), undo();
        }
    int cost = u.diag ? 1 : 2;
    if (budget >= cost) search(rest, budget - cost);
}
int main(int argc, char **argv) {
    if (argc < 4) return 2;
    n = atoi(argv[1]), t = atoi(argv[2]), k = atoi(argv[3]), show = argc > 4;
    if (n % 2 == 0 || n > 7 || t < 0 || t >= n || k % 2 == 0) return 2;
    m = (n - 1) / 2, C = n * n * n;
    on.resize(C * C);
    for (int p = 0; p < C; p++)
        for (int q = 0; q < C; q++)
            if (p != q) {
                int d[3] = {X(q) - X(p), Y(q) - Y(p), Z(q) - Z(p)};
                int g = gcd(abs(d[0]), gcd(abs(d[1]), abs(d[2])));
                for (int s = -n; s <= n; s++) {
                    int x = X(p) + s * d[0] / g, y = Y(p) + s * d[1] / g, z = Z(p) + s * d[2] / g;
                    if (min({x, y, z}) < 0 || max({x, y, z}) >= n) continue;
                    int c = cell(x, y, z);
                    if (c != p && c != q) on[p * C + q].push_back(c);
                }
            }
    blk.assign(C, 0), in.assign(C, 0);
    for (int y = 0; y < n; y++)
        for (int z = y; z < n; z++) {
            if (y == z && y == t) continue;
            Unit u{y == z, y, z, {}};
            for (int x = 0; x < (y == z ? m : n); x++) u.cells.push_back(cell(x, y, z));
            units.push_back(u);
        }
    int full = 0;
    for (auto &u : units) full += u.diag ? 1 : 2;
    budget0 = full - (k - 1) / 2;
    if (units.size() > 32 || budget0 < 0) return 2;
    add(cell(m, t, t));
    auto t0 = chrono::steady_clock::now();
    int threads = getenv("THREADS") ? atoi(getenv("THREADS")) : 10;
    cut = getenv("CUT") ? atoi(getenv("CUT")) : 2;
    search((1u << units.size()) - 1, budget0);
    totalNodes += nodes;
    shuffle(jobs.begin(), jobs.end(), mt19937(1)); // progress then predicts the total time
    fprintf(stderr, "%zu jobs\n", jobs.size());
    atomic<size_t> next{0}, done{0};
    vector<thread> pool;
    for (int w = 0; w < threads; w++)
        pool.emplace_back([&] {
            blk.assign(C, 0), in.assign(C, 0), S.clear();
            cut = -1;
            for (size_t j; (j = next++) < jobs.size();) {
                for (int p : jobs[j].pts) add(p);
                depth = 0;
                search(jobs[j].left, jobs[j].budget);
                while (!S.empty()) undo();
                size_t d = ++done;
                if (jobs.size() >= 100 && d % (jobs.size() / 100) == 0) {
                    lock_guard<mutex> g(outLock);
                    fprintf(stderr, "%zu of %zu jobs, %.0f s, %lld sets\n", d, jobs.size(),
                            chrono::duration<double>(chrono::steady_clock::now() - t0).count(), found.load());
                }
            }
            totalNodes += nodes;
        });
    for (auto &w : pool) w.join();
    nodes = totalNodes;
    printf("DONE n %d t %d k %d: %lld sets, %lld nodes, budget %d, %.1f s\n", n, t, k, found.load(), nodes, budget0,
           chrono::duration<double>(chrono::steady_clock::now() - t0).count());
}
