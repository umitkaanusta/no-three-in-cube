// The shadow test. A legal m-set contains C(m,k) legal k-sets, and a k-set S
// extends to an m-set T exactly when T\S is a legal choice among the free cells
// of S. Sample k-sets almost uniformly and count all such extensions exactly:
//     N(m) = N(k) * mean(number of m-extensions) / C(m,k).
// At n = 7 a 45-minute run never reached the known 74, so finding no 75 there
// says little. symshadow.cpp does reach it. At n = 4 all 14 largest sets appear.
// Sampling evidence, not proof.
// Usage: shadow n seconds chains kmax goal [seed]
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <map>
#include <set>
#include <thread>
#include <vector>
using namespace std;
int n, N, kmax, goal;
vector<vector<vector<short>>> third;
struct Chain {
    mt19937_64 g;
    vector<int> S, pos, hit, freeList, fpos;
    vector<double> lw, sum, cnt; // log of the estimated N(k), and statistics
    vector<long long> trips;
    int top = 0;
    vector<array<double, 12>> ext; // by level and number of added cells
    map<int, set<vector<int>>> big; // legal sets of at least `goal` cells
    map<int, long long> hits;
    void extend(int k, size_t from, int added) {
        vector<int> F(freeList);
        sort(F.begin(), F.end());
        for (int c : F)
            if (c >= (int)from) {
                add(c);
                if (added < 11)
                    ext[k][added + 1]++;
                if ((int)S.size() >= goal) {
                    hits[S.size()]++;
                    if (big[S.size()].size() < 20000) {
                        auto T = S;
                        sort(T.begin(), T.end());
                        big[S.size()].insert(T);
                    }
                }
                extend(k, c + 1, added + 1);
                del(c);
            }
    }
    void setfree(int c, bool on) {
        if (on == (fpos[c] >= 0))
            return;
        if (on) {
            fpos[c] = freeList.size();
            freeList.push_back(c);
        } else {
            int l = freeList.back();
            freeList[fpos[c]] = l;
            fpos[l] = fpos[c];
            freeList.pop_back();
            fpos[c] = -1;
        }
    }
    void add(int p) {
        setfree(p, false);
        for (int q : S)
            for (int r : third[p][q])
                if (!hit[r]++)
                    setfree(r, false);
        pos[p] = S.size();
        S.push_back(p);
    }
    void del(int p) {
        int l = S.back();
        S[pos[p]] = l;
        pos[l] = pos[p];
        S.pop_back();
        pos[p] = -1;
        for (int q : S)
            for (int r : third[p][q])
                if (!--hit[r] && pos[r] < 0)
                    setfree(r, true);
        if (!hit[p])
            setfree(p, true);
    }
    double unit() { return (g() >> 11) * 0x1p-53; }
    void run(uint64_t seed, double secs) {
        g.seed(seed);
        pos.assign(N, -1), hit.assign(N, 0), fpos.assign(N, -1);
        lw.assign(N + 2, 0), sum.assign(N + 2, 0), cnt.assign(N + 2, 0), trips.assign(N + 2, 0), ext.assign(N + 2, {});
        for (int i = 0; i < N; i++)
            setfree(i, true);
        auto t0 = chrono::steady_clock::now();
        double f = 1, t = 0;
        bool warm = true;
        int dir = 0;
        for (uint64_t it = 0;; it++) {
            if (it % 4096 == 0) {
                t = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
                if (t > secs)
                    break;
                // Adapt for the first third, then freeze the weights and measure.
                f = warm ? pow(1e-7, t / (secs / 3)) : 0;
                if (warm && t > secs / 3) {
                    warm = false;
                    fill(sum.begin(), sum.end(), 0);
                    fill(cnt.begin(), cnt.end(), 0);
                    fill(trips.begin(), trips.end(), 0);
                }
            }
            int k = S.size(), F = freeList.size();
            double u = unit();
            if (u < .35) {
                if (F && k < kmax) {
                    double a = lw[k] - lw[k + 1] + log(double(F) / (k + 1));
                    if (a >= 0 || unit() < exp(a))
                        add(freeList[g() % F]);
                }
            } else if (u < .7) {
                if (k) {
                    int p = S[g() % k];
                    del(p);
                    double a = lw[k] - lw[k - 1] + log(double(k) / freeList.size());
                    if (!(a >= 0 || unit() < exp(a)))
                        add(p);
                }
            } else if (k) {
                del(S[g() % k]);
                add(freeList[g() % freeList.size()]);
            }
            k = S.size();
            lw[k] += f;
            sum[k] += freeList.size();
            cnt[k]++;
            if (!warm && k >= kmax - 4 && (int)freeList.size() + k >= goal)
                extend(k, 0, 0);
            if (k > top) { // a new size starts from its neighbour's weight
                lw[k] = max(lw[k], lw[k - 1]);
                top = k;
            }
            if (k <= top / 3)
                dir = 1;
            if (dir && k >= top - 2) {
                trips[0]++;
                dir = 0;
            }
        }
    }
};
int main(int c, char **v) {
    n = atoi(v[1]);
    double secs = atof(v[2]);
    int m = atoi(v[3]);
    kmax = atoi(v[4]);
    goal = atoi(v[5]);
    int seed = c > 6 ? atoi(v[6]) : 1;
    N = n * n * n;
    auto xyz = [&](int i) { return array<int, 3>{i / n / n, i / n % n, i % n}; };
    third.assign(N, vector<vector<short>>(N));
    for (int p = 0; p < N; p++)
        for (int q = 0; q < N; q++)
            if (p != q) {
                auto a = xyz(p), b = xyz(q);
                int d[3], h = 0;
                for (int i = 0; i < 3; i++)
                    d[i] = b[i] - a[i], h = gcd(h, abs(d[i]));
                for (int s = -n; s <= n; s++) {
                    int r = 0;
                    bool ok = true;
                    for (int i = 0; i < 3; i++) {
                        int w = a[i] + s * (d[i] / h);
                        ok &= w >= 0 && w < n;
                        r = r * n + w;
                    }
                    if (ok && r != p && r != q)
                        third[p][q].push_back(r);
                }
            }
    vector<Chain> ch(m);
    vector<thread> th;
    for (int i = 0; i < m; i++)
        th.emplace_back([&, i] { ch[i].run(1000 * seed + i, secs); });
    for (auto &t : th)
        t.join();
    vector<vector<double>> L(m, vector<double>(kmax + 1, 0));
    long long trips = 0;
    for (int i = 0; i < m; i++) {
        trips += ch[i].trips[0];
        for (int k = 0; k < kmax; k++)
            L[i][k + 1] = L[i][k] + log10(ch[i].sum[k] / max(1., ch[i].cnt[k]) / (k + 1));
    }
    printf("n %d, %d chains, %lld round trips\n", n, m, trips);
    for (int size = goal; size <= goal + 2; size++)
        for (int k = kmax - 4; k <= kmax; k++) {
            if (size <= k)
                continue;
            double lc = (lgamma(size + 1) - lgamma(k + 1) - lgamma(size - k + 1)) / log(10);
            double mean = 0, sq = 0, total = 0;
            for (int i = 0; i < m; i++) {
                double e = ch[i].cnt[k] ? ch[i].ext[k][size - k] / ch[i].cnt[k] : 0;
                double x = e * pow(10, L[i][k] - lc);
                total += ch[i].ext[k][size - k];
                mean += x / m;
                sq += x * x / m;
            }
            printf("size %d from %d: estimate %.4g +- %.2g, %.0f extensions, one such set would shadow %.2g of level %d\n",
                   size, k, mean, sqrt(max(0., sq - mean * mean) / max(1, m - 1)), total, pow(10, lc - L[0][k]), k);
        }
    // Distinct sets and their classes under the 48 symmetries.
    map<int, set<vector<int>>> all, classes;
    map<int, map<vector<int>, int>> chains;
    for (auto &x : ch)
        for (auto &[size, sets] : x.big) {
            set<vector<int>> mine;
            for (auto &T : sets) {
                all[size].insert(T);
                vector<int> best;
                int p[3] = {0, 1, 2};
                do
                    for (int f = 0; f < 8; f++) {
                        vector<int> U;
                        for (int c : T) {
                            auto a = xyz(c);
                            int z = 0;
                            for (int i = 0; i < 3; i++)
                                z = z * n + (f >> i & 1 ? n - 1 - a[p[i]] : a[p[i]]);
                            U.push_back(z);
                        }
                        sort(U.begin(), U.end());
                        if (best.empty() || U < best)
                            best = U;
                    }
                while (next_permutation(p, p + 3));
                mine.insert(best);
            }
            for (auto &b : mine)
                classes[size].insert(b), chains[size][b]++;
        }
    for (auto &[size, s] : all) {
        printf("size %d: %zu distinct sets, %zu classes\n", size, s.size(), classes[size].size());
        if (size >= 74 && n == 7)
            for (auto &[b, k] : chains[size]) {
                printf("  seen by %d chains:", k);
                for (int c : b)
                    printf(" %d", c);
                puts("");
            }
    }
}
