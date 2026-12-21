// The shadow test of shadow.cpp restricted to sets with a given symmetry.
// Choices are whole orbits, read from a problem file in the format of ls.c.
// Level k holds the symmetric legal sets with k points, each sampled equally.
// If T has m points it contains c(T,k) symmetric k-point subsets, so
//     N(m) = N(k) * mean over S of the sum of 1/c(T,k) over extensions T of S.
// Make problem files with reduced_problem(n, subgroup_classes()[c]) from model.py
// and write_problem from run.py. Classes 1 to 6 are the groups of order 2 and 3.
// Usage: symshadow problem seconds chains kmax goal   (seconds 0 = exact count)
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <random>
#include <set>
#include <thread>
#include <vector>
using namespace std;
int O, L, kmax, goal, points = 0;
vector<int> sz;
vector<vector<pair<int, int>>> onLine, ofOrbit;
double choose(int a, int b) {
    return b < 0 || b > a ? 0 : round(exp(lgamma(a + 1) - lgamma(b + 1) - lgamma(a - b + 1)));
}
struct Chain {
    mt19937_64 g;
    vector<int> S, pos, cnt, block, freeL, fpos;
    int k = 0, top = 0;
    vector<double> lw, vis;
    map<int, array<double, 16>> est; // size -> estimate sums by level kmax-j
    map<int, array<double, 16>> raw;
    map<int, set<vector<int>>> big;
    long long trips = 0;
    void setfree(int c, bool on) {
        if (on == (fpos[c] >= 0))
            return;
        if (on)
            fpos[c] = freeL.size(), freeL.push_back(c);
        else {
            int l = freeL.back();
            freeL[fpos[c]] = l, fpos[l] = fpos[c], freeL.pop_back(), fpos[c] = -1;
        }
    }
    void toggle(int o, int sign) {
        if (sign > 0)
            pos[o] = S.size(), S.push_back(o), setfree(o, false);
        else {
            int l = S.back();
            S[pos[o]] = l, pos[l] = pos[o], S.pop_back(), pos[o] = -1;
        }
        k += sign * sz[o];
        for (auto [l, w] : ofOrbit[o]) {
            int a = cnt[l], b = a + sign * w;
            cnt[l] = b;
            for (auto [q, v] : onLine[l]) {
                int d = (b + v > 2) - (a + v > 2);
                if (d) {
                    block[q] += d;
                    if (pos[q] < 0)
                        setfree(q, !block[q]);
                }
            }
        }
        if (sign < 0)
            setfree(o, !block[o]);
    }
    void init() {
        pos.assign(O, -1), cnt.assign(L, 0), block.assign(O, 0), fpos.assign(O, -1);
        for (int l = 0; l < L; l++)
            for (auto [q, v] : onLine[l])
                block[q] += v > 2;
        for (int o = 0; o < O; o++)
            setfree(o, !block[o]);
    }
    static double subsets(const vector<int> &T, int k) {
        map<int, int> c; // how many orbits of each size
        for (int o : T)
            c[sz[o]]++;
        vector<double> ways(k + 1, 0);
        ways[0] = 1;
        for (auto [s, m] : c) {
            vector<double> next(k + 1, 0);
            for (int j = 0; j <= k; j++)
                for (int i = 0; i <= m && j + i * s <= k; i++)
                    next[j + i * s] += ways[j] * choose(m, i);
            ways = next;
        }
        return ways[k];
    }
    void extend(int base, int from) {
        int room = 0;
        for (int c : freeL)
            room += c >= from ? sz[c] : 0;
        if (k + room < goal)
            return;
        vector<int> F(freeL);
        sort(F.begin(), F.end());
        for (int c : F)
            if (c >= from) {
                toggle(c, 1);
                if (k >= goal) {
                    est[k][kmax - base] += 1 / subsets(S, base);
                    raw[k][kmax - base]++;
                    if (big[k].size() < 50000) {
                        auto T = S;
                        sort(T.begin(), T.end());
                        big[k].insert(T);
                    }
                }
                extend(base, c + 1);
                toggle(c, -1);
            }
    }
    double unit() { return (g() >> 11) * 0x1p-53; }
    bool accept(double a) { return a >= 0 || unit() < exp(a); }
    void run(uint64_t seed, double secs) {
        g.seed(seed);
        init();
        lw.assign(points + 4, 0), vis.assign(points + 4, 0);
        auto t0 = chrono::steady_clock::now();
        bool warm = true, low = false;
        double f = 1;
        for (uint64_t it = 0;; it++) {
            if (it % 1024 == 0) {
                double t = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
                if (t > secs)
                    break;
                if (warm) {
                    f = pow(1e-7, t / (secs / 3));
                    if (t > secs / 3)
                        warm = false, f = 0, fill(vis.begin(), vis.end(), 0), trips = 0;
                }
            }
            double u = unit();
            int old = k;
            if (u < .35) {
                if (freeL.size()) {
                    int o = freeL[g() % freeL.size()];
                    if (k + sz[o] <= kmax &&
                        accept(lw[k] - lw[k + sz[o]] + log(double(freeL.size()) / (S.size() + 1))))
                        toggle(o, 1);
                }
            } else if (S.size()) {
                int o = S[g() % S.size()];
                toggle(o, -1);
                if (u < .7) {
                    if (!accept(lw[old] - lw[k] + log(double(S.size() + 1) / freeL.size())))
                        toggle(o, 1);
                } else {
                    int q = freeL[g() % freeL.size()];
                    if (k + sz[q] <= kmax && accept(lw[old] - lw[k + sz[q]]))
                        toggle(q, 1);
                    else
                        toggle(o, 1);
                }
            }
            if (k > top)
                lw[k] = max(lw[k], lw[old]), top = k;
            lw[k] += f;
            vis[k]++;
            if (!warm && k > kmax - 6)
                extend(k, 0);
            if (k <= kmax / 3)
                low = true;
            else if (low && k >= kmax - 1)
                low = false, trips++;
        }
    }
    map<int, long long> exact;
    void enumerate(int from) {
        exact[k]++;
        vector<int> F(freeL);
        sort(F.begin(), F.end());
        for (int c : F)
            if (c >= from) {
                toggle(c, 1);
                enumerate(c + 1);
                toggle(c, -1);
            }
    }
};
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "r");
    double secs = atof(argv[2]);
    int m = atoi(argv[3]);
    kmax = atoi(argv[4]), goal = atoi(argv[5]);
    if (!f || fscanf(f, "%d %d", &O, &L) != 2)
        return 2;
    sz.resize(O), onLine.resize(L), ofOrbit.resize(O);
    for (int &s : sz)
        if (fscanf(f, "%d", &s) == 1)
            points += s;
    for (int l = 0; l < L; l++) {
        int c, o, w;
        if (fscanf(f, "%d", &c) != 1)
            return 2;
        while (c--)
            if (fscanf(f, "%d %d", &o, &w) == 2)
                onLine[l].push_back({o, w}), ofOrbit[o].push_back({l, w});
    }
    if (secs == 0) {
        Chain x;
        x.init();
        x.enumerate(0);
        for (auto [k, c] : x.exact)
            if (k >= goal)
                printf("exact size %d: %lld\n", k, c);
        return 0;
    }
    vector<Chain> ch(m);
    vector<thread> th;
    for (int i = 0; i < m; i++)
        th.emplace_back([&, i] { ch[i].run(77 + i, secs); });
    for (auto &t : th)
        t.join();
    long long trips = 0;
    set<int> sizes{goal, goal + 1, goal + 2, goal + 3};
    for (auto &x : ch) {
        trips += x.trips;
        for (auto &[k, s] : x.big)
            sizes.insert(k);
    }
    printf("%d chains, %lld round trips\n", m, trips);
    for (int size : sizes) {
        set<vector<int>> all;
        int seen = 0;
        for (auto &x : ch) {
            seen += !x.big[size].empty();
            all.insert(x.big[size].begin(), x.big[size].end());
        }
        printf("size %d: %zu distinct sets, seen by %d chains; estimates", size, all.size(), seen);
        for (int j = 0; j < 6; j++) {
            double mean = 0, sq = 0;
            int used = 0;
            for (auto &x : ch)
                if (x.vis[0] > 0 && x.vis[kmax - j] > 0 && size > kmax - j) {
                    double v = exp(x.lw[kmax - j] - x.lw[0]) / x.vis[0] * x.est[size][j];
                    mean += v, sq += v * v, used++;
                }
            if (used)
                mean /= used, printf(" [%d] %.4g+-%.2g", kmax - j, mean,
                                     sqrt(max(0., sq / used - mean * mean) / max(1, used - 1)));
        }
        puts("");
        if (size >= 75 && points == 343)
            for (auto &T : all) {
                printf("SET");
                for (int o : T)
                    printf(" %d", o);
                puts("");
            }
    }
}
