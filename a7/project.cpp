// Numerical helper for triples.py. The integer verifier is independent
// of the search and does not load this library.
#include <algorithm>
#include <cstdlib>
#include <vector>
using namespace std;
constexpr int N = 343, M = N * (N - 1) * (N - 2) / 6;

int images[48][N], indexer[M];
// Dense index of an unordered triple of distinct cells.
int idx(int a, int b, int c) {
    if (a > b)
        swap(a, b);
    if (b > c)
        swap(b, c);
    if (a > b)
        swap(a, b);
    return c * (c - 1) * (c - 2) / 6 + b * (b - 1) / 2 + a;
}
int var(int a, int b, int c) { return indexer[idx(a, b, c)]; }
constexpr int K = 75;
double R[N][N];
constexpr double p = double(K) / N;
vector<vector<int>> lines;
vector<pair<int, int>> pairs;

vector<double> x, cap;
void init(int n, const int *data, const int *sym, const double *r) {
    for (int s = 0; s < n; s++) {
        int l = *data++;
        lines.emplace_back(l);
        auto &v = lines.back();
        for (int &i : v)
            i = *data++;
        for (int i : v)
            for (int j : v)
                if (i < j)
                    for (int z : v)
                        if (j < z)
                            indexer[idx(i, j, z)] = -1;
    }
    for (auto &g : images)
        for (int &i : g)
            i = *sym++;
    for (auto &row : R)
        for (double &value : row)
            value = *r++;
    x.push_back(0);
    cap.push_back(0);
    bool seen[N][N] = {};
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++) {
            if (!seen[i][j]) {
                pairs.emplace_back(i, j);
                for (auto &g : images)
                    seen[g[i]][g[j]] = seen[g[j]][g[i]] = true;
            }
            for (int h = j + 1; h < N; h++)
                if (!indexer[idx(i, j, h)]) {
                    for (auto &g : images)
                        indexer[idx(g[i], g[j], g[h])] = x.size();
                    x.push_back(R[i][j] * R[i][h] * R[j][h] / p);
                    cap.push_back(min({R[i][j], R[i][h], R[j][h]}));
                }
        }
    for (int &v : indexer)
        if (v < 0)
            v = 0;
}
struct Row {
    int start, end;
    double lo, hi, scale;
};
vector<int> terms;
vector<Row> rows;
// Orthogonal projection onto an interval of permitted sums. An orbit
// repeated m times contributes m^2 to the squared norm of the row.
void constraint(vector<int> &v, double lo, double hi) {
    sort(v.begin(), v.end());
    int cost = 0, j = 0, first = terms.size();
    for (int i : v)
        if (i) {
            if (!terms.empty() && i == terms.back() && first < (int)terms.size())
                j++;
            else
                j = 1;
            cost += 2 * j - 1;
            terms.push_back(i);
        }
    if (!cost || lo > hi)
        abort();
    rows.push_back({first, (int)terms.size(), lo, hi, 1. / cost});
}
bool canonical(int a, const vector<int> &l) {
    for (auto &g : images) {
        if (g[a] < a)
            return false;
        if (g[a] != a)
            continue;
        vector<int> m;
        for (int i : l)
            m.push_back(g[i]);
        sort(m.begin(), m.end());
        if (m < l)
            return false;
    }
    return true;
}
// Fix the pair totals. For each outside cell a, require that every
// singleton and empty-line event has nonnegative mass both with a and
// without a. Leave a small numerical margin on the singleton constraints.
void build() {
    for (auto [i, j] : pairs) {
        vector<int> a;
        for (int h = 0; h < N; h++)
            if (h != i && h != j)
                a.push_back(var(i, j, h));
        constraint(a, (K - 2) * R[i][j], (K - 2) * R[i][j]);
    }
    for (int pass = 0; pass < 2; pass++) {
        for (auto &l : lines)
            for (int a = 0; a < N; a++)
                if (!binary_search(l.begin(), l.end(), a) && canonical(a, l)) {
                    vector<int> all;
                    double empty = 1 / p - l.size(), total = 0;
                    for (int i : l) {
                        double single = 1;
                        vector<int> v;
                        for (int j : l)
                            if (j != i) {
                                v.push_back(var(a, i, j));
                                single -= R[i][j];
                                if (i < j) {
                                    all.push_back(var(a, i, j));
                                    empty += R[i][j];
                                }
                            }
                        total += R[a][i];
                        if (!pass)
                            constraint(v, R[a][i] - single + 1e-6, R[a][i] - 1e-6);
                    }
                    if (pass)
                        constraint(all, total - 1, total - 1 + empty);
                }
    }
}
extern "C" int prepare(int n, const int *lines_data, const int *sym, const double *r, int *labels) {
    if (!x.empty())
        return -1;
    init(n, lines_data, sym, r);
    build();
    int count = 0;
    for (int i = 0; i < N; i++) {
        int m = N;
        for (auto &g : images)
            m = min(m, g[i]);
        if (i != m)
            continue;
        if (++count > 20)
            return -1;
        for (int j = 0; j < N; j++)
            for (int h = 0; h < N; h++)
                *labels++ = (i == j || j == h || i == h) ? 0 : var(i, j, h);
    }
    return count == 20 ? int(x.size()) : -1;
}
extern "C" void project(double *values, int steps, int initial) {
    if (!initial)
        copy(values, values + x.size(), x.begin());
    for (int z = 0; z < steps; z++) {
        for (auto &r : rows) {
            double sum = 0;
            for (int j = r.start; j < r.end; j++)
                sum += x[terms[j]];
            double delta = (clamp(sum, r.lo, r.hi) - sum) * r.scale;
            if (delta)
                for (int j = r.start; j < r.end; j++)
                    x[terms[j]] += delta;
        }
        for (size_t i = 1; i < x.size(); i++)
            x[i] = clamp(x[i], 0., cap[i]);
    }
    copy(x.begin(), x.end(), values);
}
// Nonnegativity of a cell indicator times two unused line capacities.
// Repeated indices reduce to entries of the fixed pair matrix.
extern "C" void point_lines(int n, const int *data) {
    for (int m = 0; m < n; m++) {
        int a = *data++, i = *data++, j = *data++;
        double lo = -4;
        vector<int> v;
        for (int b : lines[i])
            lo += 2 * R[a][b];
        for (int c : lines[j])
            lo += 2 * R[a][c];
        for (int b : lines[i])
            for (int c : lines[j]) {
                if (a == b)
                    lo -= R[a][c];
                else if (a == c || b == c)
                    lo -= R[a][b];
                else
                    v.push_back(var(a, b, c));
            }
        constraint(v, lo + 1.e-6, 50);
    }
}
// Expanding three unused capacities gives an upper bound on a sum of triples.
extern "C" void triples_of_lines(int n, const int *data) {
    for (int h = 0; h < n; h++) {
        int ids[3];
        for (int &i : ids)
            i = *data++;
        double hi = 8 / p;
        for (int i = 0; i < 3; i++) {
            hi -= 4 * lines[ids[i]].size();
            for (int j = 0; j < i; j++)
                for (int a : lines[ids[i]])
                    for (int b : lines[ids[j]])
                        hi += 2 * R[a][b];
        }
        vector<int> v;
        for (int a : lines[ids[0]])
            for (int b : lines[ids[1]])
                for (int c : lines[ids[2]]) {
                    if (a == b)
                        hi -= R[a][c];
                    else if (a == c || b == c)
                        hi -= R[a][b];
                    else
                        v.push_back(var(a, b, c));
                }
        constraint(v, 0, hi - 1.e-5);
    }
}
