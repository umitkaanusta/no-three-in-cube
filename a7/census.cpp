// Estimate how many legal sets of each size exist in the n-cube (Monte Carlo).
// If N(k) counts legal k-sets then (k+1) N(k+1) = sum of free cells over k-sets,
// so N(k+1)/N(k) = mean number of free cells / (k+1). Flat-histogram sampling
// visits every size. Independent chains show the spread. Evidence, not proof.
// At n = 7 chains can get stuck at 72 or 73 and the known 74 was never reached,
// so the counts near the top there are unreliable.
// Usage: census n seconds chains
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <thread>
#include <vector>
using namespace std;
int n, N;
vector<vector<vector<short>>> third;
struct Chain {
    mt19937_64 g;
    vector<int> S, pos, hit, freeList, fpos;
    vector<double> lw, sum, cnt; // log of the estimated N(k), and statistics
    vector<long long> trips;
    int top = 0;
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
        lw.assign(N + 2, 0), sum.assign(N + 2, 0), cnt.assign(N + 2, 0), trips.assign(N + 2, 0);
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
                }
            }
            int k = S.size(), F = freeList.size();
            double u = unit();
            if (u < .35) {
                if (F) {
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
        th.emplace_back([&, i] { ch[i].run(1000 + i, secs); });
    for (auto &t : th)
        t.join();
    int top = 0;
    for (auto &x : ch)
        top = max(top, x.top);
    printf("n %d, largest size reached per chain:", n);
    for (auto &x : ch)
        printf(" %d(%lld trips)", x.top, x.trips[0]);
    puts("\nsize  log10 count  spread  mean free cells  visits");
    vector<double> L(m, 0);
    for (int k = 0; k <= top; k++) {
        double s = 0, w = 0, mean = 0, sq = 0;
        int z = 0;
        for (int i = 0; i < m; i++) {
            s += ch[i].sum[k], w += ch[i].cnt[k];
            if (isfinite(L[i]) && ch[i].cnt[k] > 0)
                mean += L[i], sq += L[i] * L[i], z++;
        }
        mean /= max(z, 1);
        if (k % 5 == 0 || k > top - 14)
            printf("%3d  %9.2f  %6.2f  %.3g  %.3g  (%d chains)\n", k, mean, sqrt(max(0., sq / max(z, 1) - mean * mean)), s / max(w, 1.), w, z);
        for (int i = 0; i < m; i++)
            L[i] += ch[i].cnt[k] > 0 ? log10(ch[i].sum[k] / ch[i].cnt[k] / (k + 1)) : -INFINITY;
    }
}
