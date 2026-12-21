// Cost sampler for the extremal ladder on equally spaced layer triples.
// Rung W: x has a triple (a,a+d,a+2d) holding exactly W points and no equally
// spaced triple on ANY axis holds more than W. Every plane holds <= MX.
//   ladder sample W SECONDS THREADS SEED   cost estimate (CPU time)
//   ladder exact W THREADS                 full run (small N only)
//   ladder replay FILE                     completeness control on known sets
// env: K target, MX plane ceiling, CAPS=0 drops the W caps on y and z,
// PEN2, PEN3 weights for assigning profiles to spacing 2 and 3, KEEP middles per pair,
// OBL=1|2 oblique plane bounds (caps or exact), OBLC their largest coefficient,
// LIMIT CPU seconds per pair (a cut makes the estimate a lower bound).
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <map>
#include <mutex>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>
#ifndef N
#define N 7
#endif
using namespace std;
typedef uint64_t U;
typedef array<int, N> P;
const int C = N * N, ROW = (1 << N) - 1;
int K = 75, MX = 13, W, CAPS = 1;
double PEN2 = 5, PEN3 = 200;
int OBLG = 0, OBLC = 2;  // oblique plane bounds: 0 off, 1 row and column caps, 2 exact maxima  // cost weights of spacing 2 and 3 when assigning profiles
U L[C][C];                 // cells of the board on the line through two cells
U E[N][N][N][C][C];        // E[h][i][j][p][q]: cell of layer h on the line (i,p)(j,q)
vector<array<int, 3>> AP;
vector<U> B[2 * N + 1];
#define BITS(v, m) for (U v##_ = (m), v = 0; v##_ && ((v = __builtin_ctzll(v##_)), 1); v##_ &= v##_ - 1)
int pc(U x) { return __builtin_popcountll(x); }
double cpu() { timespec t; clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t); return t.tv_sec + 1e-9 * t.tv_nsec; }

void init() {
  for (int d = 1; 2 * d < N; d++) for (int a = 0; a + 2 * d < N; a++) AP.push_back({a, a + d, a + 2 * d});
  for (int p = 0; p < C; p++) for (int q = 0; q < C; q++) {
    int x = p / N, y = p % N, u = q / N, v = q % N;
    if (p != q) for (int c = 0; c < C; c++)
      if ((u - x) * (c % N - y) == (v - y) * (c / N - x)) L[p][q] |= 1ull << c;
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) if (i != j) for (int h = 0; h < N; h++) {
      if (h == i || h == j) continue;
      int e = j - i, a = x * e + (u - x) * (h - i), b = y * e + (v - y) * (h - i);
      if (a % e || b % e) continue;
      a /= e; b /= e;
      if (a >= 0 && a < N && b >= 0 && b < N) E[h][i][j][p][q] = 1ull << (a * N + b);
    }
  }
}
U secants(int h, int i, U a, int j, U b) {
  U r = 0;
  BITS(p, a) { const U *t = E[h][i][j][p]; BITS(q, b) r |= t[q]; }
  return r;
}
// All legal boards inside `free` with lo..hi points.
template <class F> void boards(U free, int lo, int hi, F f, int r = 0, U s = 0, int n = 0) {
  if (n > hi) return;
  int ub = n;
  for (int i = r; i < N; i++) ub += min(2, pc(free >> (N * i) & ROW));
  if (ub < lo) return;
  if (r == N) { f(s, n); return; }
  U row = free & ((U)ROW << (N * r)), rest = free & ~row;
  boards(rest, lo, hi, f, r + 1, s, n);
  BITS(a, row) {
    U k = 0; BITS(t, s) k |= L[a][t];
    U f1 = free & ~k, s1 = s | 1ull << a;
    boards(f1 & rest, lo, hi, f, r + 1, s1, n + 1);
    U more = f1 & row & ~((2ull << a) - 1);
    BITS(b, more) {
      U k2 = 0; BITS(t, s1) k2 |= L[b][t];
      boards(f1 & rest & ~k2, lo, hi, f, r + 1, s1 | 1ull << b, n + 2);
    }
  }
}
bool apOK(const P &p) { for (auto &t : AP) if (p[t[0]] + p[t[1]] + p[t[2]] > W) return false; return true; }
// Is there a size vector lo <= p <= u with sum K and every triple <= W?
bool feasible(const P &lo, P u) {
  int s = 0;
  for (int i = 0; i < N; i++) { u[i] = min(u[i], MX); if (u[i] < lo[i]) return false; s += u[i]; }
  int slack = s - K;
  if (slack < 0) return false;
  if (!CAPS || apOK(u)) return true;  // decreasing entries keeps the caps
  P p;
  auto rec = [&](auto &self, int i, int sl) -> bool {
    if (i == N) return sl >= 0;       // spare slack can be removed further below
    for (int v = u[i]; v >= lo[i] && u[i] - v <= sl; v--) {
      p[i] = v; bool ok = true;
      for (auto &t : AP) if (t[2] == i && p[t[0]] + p[t[1]] + v > W) { ok = false; break; }
      if (ok && self(self, i + 1, sl - (u[i] - v))) return true;
    }
    return false;
  };
  int low = 0; for (int x : lo) low += x;
  return low <= K && rec(rec, 0, slack);
}
struct Node { U b[N], f[N]; int fixed; };
// Every plane a x + b y + c z = d not parallel to the layers meets layer x = u in a line.
// With c = +-1 its lattice points are (u, v, c(d - a u - b v)), with b = +-1 they are
// (u, b(d - a u - c v), v). Both maps are affine lattice bijections, so the section is a
// board in (u, v) coordinates with the same lines. The planes of one normal partition the cube.
struct OPlane { signed char m[N][N]; };
vector<vector<OPlane>> NORM;
thread_local int OSLACK[2];  // smallest remaining slack over normals at the last call
void initObl() {
  NORM.clear();
  for (int a = -OBLC; a <= OBLC; a++) for (int b = -OBLC; b <= OBLC; b++) for (int c = -OBLC; c <= OBLC; c++) {
    if (!b && !c) continue;
    int g = abs(a); for (int x : {abs(b), abs(c)}) { int y = x; while (y) { int t = g % y; g = y; y = t; } }
    if (g != 1 || (a ? a : b ? b : c) < 0) continue;
    if (!a && ((b == 1 && !c) || (!b && c == 1))) continue;  // coordinate sections, already bounded
    if (abs(c) != 1 && abs(b) != 1) continue;
    int lo = 1 << 30, hi = -lo;
    for (int x = 0; x < N; x++) for (int y = 0; y < N; y++) for (int z = 0; z < N; z++) lo = min(lo, a * x + b * y + c * z), hi = max(hi, a * x + b * y + c * z);
    vector<OPlane> ps; int total = 0;
    for (int d = lo; d <= hi; d++) {
      OPlane p; int k = 0;
      for (int u = 0; u < N; u++) for (int t = 0; t < N; t++) {
        int y, z;
        if (abs(c) == 1) y = t, z = c * (d - a * u - b * y); else z = t, y = b * (d - a * u - c * z);
        p.m[u][t] = y >= 0 && y < N && z >= 0 && z < N ? (k++, y * N + z) : -1;
      }
      total += k; if (k) ps.push_back(p);
    }
    if (total != C * N) { fprintf(stderr, "normal %d %d %d does not partition\n", a, b, c); exit(1); }
    NORM.push_back(ps);
  }
}
int secmax(U fx, U fr, int openrows) {
  // Largest legal board containing fx plus cells of fr (rows in openrows).
  int best = 0, base = pc(fx);
  auto rec = [&](auto &self, int r, U s, U f, int n) -> void {
    int ub = n;
    for (int i = r; i < N; i++) if (openrows >> i & 1) ub += min(2, pc(f >> (N * i) & ROW));
    if (ub <= best) return;
    while (r < N && !(openrows >> r & 1)) r++;
    if (r == N) { best = n; return; }
    U row = f & ((U)ROW << (N * r)), rest = f & ~row;
    BITS(a, row) {
      U k = 0; BITS(t, s) k |= L[a][t];
      U s1 = s | 1ull << a, f1 = f & ~k;
      U more = f1 & row & ~((2ull << a) - 1);
      BITS(b, more) { U k2 = 0; BITS(t, s1) k2 |= L[b][t]; self(self, r + 1, s1 | 1ull << b, f1 & rest & ~k2, n + 2); }
      self(self, r + 1, s1, f1 & rest, n + 1);
    }
    self(self, r + 1, s, rest, n);
  };
  rec(rec, 0, fx, fr, 0);
  return base + best;
}
int capRC(U fx, U fs, int open) {
  int r = 0, c = 0;
  for (int i = 0; i < N; i++) {
    int k = pc(fx >> (N * i) & ROW); r += k + (open >> i & 1 ? min(2, pc(fs >> (N * i) & ROW)) : 0);
    U col = 0; for (int y = 0; y < N; y++) col |= 1ull << (N * y + i);
    k = pc(fx & col); c += k + min(max(0, 2 - k), pc(fs & col));
  }
  return min(r, c);
}
// Some normal whose planes cannot hold K points refutes the node.
bool oblique(const U *b, const U *fr, int open, int level) {
  U FX[2 * N * 3 + 1], FS[2 * N * 3 + 1]; int ub[2 * N * 3 + 1];
  for (auto &ps : NORM) {
    int tot = 0, n = ps.size();
    for (int i = 0; i < n; i++) {
      U fx = 0, fs = 0;
      for (int u = 0; u < N; u++) { U src = open >> u & 1 ? fr[u] : b[u]; U &dst = open >> u & 1 ? fs : fx;
        for (int t = 0; t < N; t++) { int m = ps[i].m[u][t]; if (m >= 0 && (src >> m & 1)) dst |= 1ull << (N * u + t); } }
      FX[i] = fx; FS[i] = fs; tot += ub[i] = capRC(fx, fs, open);
    }
    if (tot < K) return false;
    if (level < 2) { OSLACK[0] = min(OSLACK[0], tot - K); continue; }
    for (int i = 0; i < n; i++) {
      if (ub[i] <= pc(FX[i])) continue;
      int v = min(ub[i], secmax(FX[i], FS[i], open));
      tot -= ub[i] - v; if (tot < K) return false;
    }
    OSLACK[1] = min(OSLACK[1], tot - K);
  }
  return true;
}
U section(const U *b, int dir, int c) {
  U r = 0;
  for (int h = 0; h < N; h++) {
    if (!dir) r |= (b[h] >> (N * c) & ROW) << (N * h);
    else for (int y = 0; y < N; y++) r |= (b[h] >> (N * y + c) & 1) << (N * h + y);
  }
  return r;
}
struct Search {
  long nodes = 0, starts = 0, sols = 0; int obl = OBLG;
  double deadline = 1e99; bool cut = false;
  vector<array<U, N>> *out = nullptr;
  bool test(const Node &n, const vector<P> &in, vector<P> &alive) {
    int cap[N];
    for (int h = 0; h < N; h++) {
      if (n.fixed >> h & 1) { cap[h] = pc(n.b[h]); continue; }
      int r = 0, c = 0;
      for (int i = 0; i < N; i++) {
        r += min(2, pc(n.f[h] >> (N * i) & ROW));
        U col = 0; for (int y = 0; y < N; y++) col |= 1ull << (N * y);
        c += min(2, pc(n.f[h] >> i & col));
      }
      cap[h] = min(r, c);
    }
    alive.clear();
    for (auto &p : in) {
      bool ok = true;
      for (int h = 0; h < N && ok; h++) ok = p[h] <= cap[h];
      if (ok) alive.push_back(p);
    }
    if (alive.empty()) return false;
    U fr[N]; for (int h = 0; h < N; h++) fr[h] = n.fixed >> h & 1 ? 0 : n.f[h];
    int open = ~n.fixed & ROW;
    P lo[2], u[2]; U fx[2][N], fs[2][N];
    for (int d = 0; d < 2; d++) {
      for (int c = 0; c < N; c++) {
        fx[d][c] = section(n.b, d, c); fs[d][c] = section(fr, d, c);
        lo[d][c] = u[d][c] = pc(fx[d][c]);
        for (int h = 0; h < N; h++) if (open >> h & 1) u[d][c] += min(2, pc(fs[d][c] >> (N * h) & ROW));
        int q = 0;
        for (int i = 0; i < N; i++) { U col = 0; for (int y = 0; y < N; y++) col |= 1ull << (N * y + i);
          int k = pc(fx[d][c] & col); q += k + min(max(0, 2 - k), pc(fs[d][c] & col)); }
        u[d][c] = min(u[d][c], q);
      }
      if (!feasible(lo[d], u[d])) return false;
    }
    for (int d = 0; d < 2; d++) {
      int s = 0; for (int x : u[d]) s += min(x, MX);
      for (int c = 0; c < N; c++) {
        int v = min(u[d][c], secmax(fx[d][c], fs[d][c], open));
        s -= min(u[d][c], MX) - min(v, MX); u[d][c] = v;
        if (s < K) return false;
      }
      if (!feasible(lo[d], u[d])) return false;
    }
    return !obl || oblique(n.b, fr, open, obl);
  }
  void run(const Node &n, const vector<P> &in) {
    nodes++;
    if (cut || ((nodes & 63) == 0 && cpu() > deadline)) { cut = true; return; }
    vector<P> alive;
    if (n.fixed == ROW) {
      P s[2];
      for (int d = 0; d < 2; d++) { for (int c = 0; c < N; c++) s[d][c] = pc(section(n.b, d, c)); if (!feasible(s[d], s[d])) return; }
      sols++;
      if (out) { array<U, N> a; copy(n.b, n.b + N, a.begin()); out->push_back(a); }
      return;
    }
    if (!test(n, in, alive)) return;
    if (pc(n.fixed) == 3) starts++;
    // Open layer with the least room above its smallest admissible size.
    int best = -1, score = 1 << 30, sizes = 0;
    for (int h = 0; h < N; h++) if (!(n.fixed >> h & 1)) {
      int m = 0; for (auto &p : alive) m |= 1 << p[h];
      int sc = 64 * pc(n.f[h]) - 200 * __builtin_ctz(m);
      if (sc < score) { score = sc; best = h; sizes = m; }
    }
    int h = best;
    vector<U> list;
    boards(n.f[h], __builtin_ctz(sizes), 31 - __builtin_clz(sizes), [&](U s, int k) { if (sizes >> k & 1) list.push_back(s); });
    vector<P> sub;
    for (U s : list) {
      Node m = n; m.b[h] = s; m.f[h] = 0; m.fixed |= 1 << h;
      for (int o = 0; o < N; o++) if (!(m.fixed >> o & 1)) {
        U k = 0;
        for (int j = 0; j < N; j++) if (n.fixed >> j & 1) k |= secants(o, h, s, j, n.b[j]);
        m.f[o] &= ~k;
      }
      sub.clear(); int k = pc(s);
      for (auto &p : alive) if (p[h] == k) sub.push_back(p);
      run(m, sub);
      if (cut) return;
    }
  }
};
Node start(const array<int, 3> &t, U a, U m, U c) {
  Node n{}; U b[3] = {a, m, c};
  for (int i = 0; i < 3; i++) { n.b[t[i]] = b[i]; n.fixed |= 1 << t[i]; }
  for (int h = 0; h < N; h++) if (!(n.fixed >> h & 1))
    n.f[h] = ((1ull << C) - 1) & ~(secants(h, t[0], a, t[1], m) | secants(h, t[0], a, t[2], c) | secants(h, t[1], m, t[2], c));
  return n;
}
U image(U b, int g) {
  U r = 0;
  BITS(p, b) { int y = p / N, z = p % N; if (g & 1) y = N - 1 - y; if (g & 2) z = N - 1 - z; if (g & 4) swap(y, z); r |= 1ull << (y * N + z); }
  return r;
}
struct Group { array<int, 3> t, k; vector<P> ps; double compat = 0; };
double sz(int k) { return B[k].size(); }
vector<Group> groups(int threads) {
  vector<P> all; P p;
  auto rec = [&](auto &self, int i, int s) -> void {
    if (i == N) { if (s == K && apOK(p)) { P r = p; reverse(r.begin(), r.end());
        bool hit = false; for (auto &t : AP) hit |= p[t[0]] + p[t[1]] + p[t[2]] == W;
        if (hit && p <= r) all.push_back(p); } return; }
    for (int v = 0; v <= MX; v++) if (s + v <= K && s + v + MX * (N - 1 - i) >= K) { p[i] = v; self(self, i + 1, s + v); }
  };
  rec(rec, 0, 0);
  set<array<int, 3>> types;
  for (auto &q : all) for (auto &t : AP) if (q[t[0]] + q[t[1]] + q[t[2]] == W) types.insert({q[t[0]], q[t[1]], q[t[2]]});
  // Mean number of compatible middle boards per type, 24 random outer pairs.
  vector<array<int, 3>> tv(types.begin(), types.end()); vector<double> mean(tv.size());
  atomic<size_t> next{0}; vector<thread> th;
  for (int w = 0; w < threads; w++) th.emplace_back([&] {
    for (size_t i; (i = next++) < tv.size();) {
      auto k = tv[i]; mt19937_64 g(1000 + i); double s = 0;
      if (B[k[0]].empty() || B[k[2]].empty()) continue;
      for (int n = 0; n < 24; n++) {
        U f = ((1ull << C) - 1) & ~secants(1, 0, B[k[0]][g() % B[k[0]].size()], 2, B[k[2]][g() % B[k[2]].size()]);
        boards(f, k[1], k[1], [&](U, int) { s++; });
      }
      mean[i] = max(s, 1.0) / 24;
    }
  });
  for (auto &t : th) t.join();
  map<array<int, 3>, double> cost;
  for (size_t i = 0; i < tv.size(); i++) cost[tv[i]] = mean[i] * sz(tv[i][0]) * sz(tv[i][2]) / 8;
  // Assign every profile to its cheapest triple.
  map<pair<array<int, 3>, array<int, 3>>, Group> m;
  for (auto &q : all) {
    double best = 1e300; array<int, 3> bt{}, bk{};
    for (auto &t : AP) { array<int, 3> k = {q[t[0]], q[t[1]], q[t[2]]};
      // wider triples block fewer cells in the open layers, so each start costs more
      double e = cost[k] * (t[1] - t[0] == 3 ? PEN3 : t[1] - t[0] == 2 ? PEN2 : 1);
      if (k[0] + k[1] + k[2] == W && e < best) best = e, bt = t, bk = k; }
    auto &g = m[{bt, bk}]; g.t = bt; g.k = bk; g.ps.push_back(q); g.compat = best;
  }
  vector<Group> r; for (auto &x : m) r.push_back(x.second);
  printf("K=%d W=%d MX=%d caps=%d profiles %zu groups %zu\n", K, W, MX, CAPS, all.size(), r.size());
  return r;
}
void buildBoards(int lo) { boards((1ull << C) - 1, lo, 2 * N, [&](U s, int k) { B[k].push_back(s); }); }

struct Acc { double n = 0, s = 0, s2 = 0, nodes = 0, triples = 0, starts = 0, sols = 0, gen = 0, top = 0; long cuts = 0;
  double mean() const { return s / n; } double se() const { return n > 1 ? sqrt(max(0.0, s2 / n - mean() * mean()) / (n - 1)) : 1e300; } };

int main(int c, char **v) {
  auto env = [](const char *n, int d) { return getenv(n) ? atoi(getenv(n)) : d; };
  K = env("K", K); MX = env("MX", MX); CAPS = env("CAPS", 1); PEN2 = env("PEN2", 5); PEN3 = env("PEN3", 200);
  OBLG = env("OBL", 0); OBLC = env("OBLC", 2);
  init(); initObl();
  string mode = c > 1 ? v[1] : "";
  if (mode == "replay") {
    // Every orientation with x planes <= MX must be recovered from its own heaviest x triple.
    ifstream in(v[2]); string l; vector<array<int, 3>> pts; bool first = true;
    while (getline(in, l)) { if (l.empty() || l[0] == '#') continue; if (first) { first = false; continue; } array<int, 3> p; istringstream(l) >> p[0] >> p[1] >> p[2]; pts.push_back(p); }
    K = pts.size(); int ok = 0, tried = 0, skip = 0;
    for (int ax = 0; ax < 3; ax++) for (int fl = 0; fl < 2; fl++) {
      U b[N] = {}; for (auto &p : pts) { int x = fl ? N - 1 - p[ax] : p[ax]; b[x] |= 1ull << (p[(ax + 1) % 3] * N + p[(ax + 2) % 3]); }
      P s[3]; for (int i = 0; i < N; i++) s[0][i] = pc(b[i]), s[1][i] = pc(section(b, 0, i)), s[2][i] = pc(section(b, 1, i));
      auto top = [&](const P &p) { int m = 0; for (auto &t : AP) m = max(m, p[t[0]] + p[t[1]] + p[t[2]]); return m; };
      W = max(top(s[0]), max(top(s[1]), top(s[2])));
      if (top(s[0]) < W) { skip++; continue; }
      for (auto &t : AP) if (s[0][t[0]] + s[0][t[1]] + s[0][t[2]] == W) {
        tried++; Search q; vector<array<U, N>> out; q.out = &out; q.run(start(t, b[t[0]], b[t[1]], b[t[2]]), {s[0]});
        array<U, N> a; copy(b, b + N, a.begin()); bool f = find(out.begin(), out.end(), a) != out.end(); ok += f;
        printf("axis %d flip %d W=%d triple %d%d%d solutions %ld nodes %ld %s\n", ax, fl, W, t[0], t[1], t[2], q.sols, q.nodes, f ? "found" : "MISSED");
      }
    }
    printf("recovered %d of %d (%d orientations without the heaviest triple)\n", ok, tried, skip);
    return ok != tried || !tried;
  }
  if (c < 4) { fprintf(stderr, "usage in source\n"); return 1; }
  W = atoi(v[2]);
  int threads = atoi(v[mode == "exact" ? 3 : 4]);
  buildBoards(max(0, W - 2 * MX));
  auto gs = groups(threads);
  auto value = [&](const Group &g, U a, U b, int keep, mt19937_64 &r, Search &q, double &cnt, double &gen) {
    double t = cpu(); vector<U> mid; cnt = 0;
    U f = ((1ull << C) - 1) & ~secants(g.t[1], g.t[0], a, g.t[2], b);
    boards(f, g.k[1], g.k[1], [&](U s, int) { cnt++; if ((int)mid.size() < keep) mid.push_back(s); else { U j = r() % (U)cnt; if (j < (U)keep) mid[j] = s; } });
    gen = cpu() - t; t = cpu();
    for (U m : mid) q.run(start(g.t, a, m, b), g.ps);
    return make_pair(mid.size() ? cnt / mid.size() : 0.0, cpu() - t);
  };
  vector<Acc> acc(gs.size()); mutex mu; vector<thread> th;
  if (mode == "exact") {
    set<vector<int>> sets; double triples = 0, nodes = 0, starts = 0, time = 0;
    struct Job { int g; U a; double w; }; vector<Job> jobs;
    for (size_t i = 0; i < gs.size(); i++) for (U a : B[gs[i].k[0]]) { bool can = true; for (int g = 1; g < 8 && can; g++) can = image(a, g) >= a; if (can) jobs.push_back({(int)i, a, 1}); }
    atomic<size_t> next{0};
    for (int w = 0; w < threads; w++) th.emplace_back([&] {
      mt19937_64 r(w); vector<array<U, N>> out;
      for (size_t i; (i = next++) < jobs.size();) {
        auto &g = gs[jobs[i].g]; Search q; q.out = &out; double tr = 0, tm = 0;
        for (U b : B[g.k[2]]) { double cnt, gen; auto x = value(g, jobs[i].a, b, 1 << 30, r, q, cnt, gen); tr += cnt; tm += gen + x.second; }
        lock_guard<mutex> l(mu); triples += tr; nodes += q.nodes; starts += q.starts; time += tm;
      }
      lock_guard<mutex> l(mu);
      for (auto &a : out) for (int ax = 0; ax < 3; ax++) for (int g = 0; g < 16; g++) {
        vector<int> s;
        for (int x = 0; x < N; x++) BITS(p, a[x]) { int q[3] = {x, (int)p / N, (int)p % N}; int u = q[ax], y = q[(ax + 1) % 3], z = q[(ax + 2) % 3];
          if (g & 1) u = N - 1 - u; if (g & 2) y = N - 1 - y; if (g & 4) z = N - 1 - z; if (g & 8) swap(y, z); s.push_back((u * N + y) * N + z); }
        sort(s.begin(), s.end()); sets.insert(s);
      }
    });
    for (auto &t : th) t.join();
    printf("exact triples %.6g nodes %.6g starts %.6g cpu %.4g s sets %zu\n", triples, nodes, starts, time, sets.size());
    if (getenv("OUT")) { ofstream o(getenv("OUT")); for (auto &s : sets) { for (int x : s) o << x << ' '; o << '\n'; } }
    return 0;
  }
  double secs = atof(v[3]); int seed = c > 5 ? atoi(v[5]) : 1, keep = env("KEEP", 32); double lim = env("LIMIT", 60);
  time_t t0 = time(0); long picks = 0;
  for (int w = 0; w < threads; w++) th.emplace_back([&, w] {
    mt19937_64 r(seed * 1000 + w);
    while (time(0) - t0 < secs) {
      size_t gi;
      { lock_guard<mutex> l(mu); long k = picks++;
        // four passes over all groups, then the largest marginal variance gain; 1 in 5 by size
        if (k < 4 * (long)gs.size()) gi = k % gs.size();
        else if (k % 5 == 0) { double tot = 0; for (auto &g : gs) tot += g.compat; double x = tot * (r() % 1000003) / 1000003.0; gi = 0; while (gi + 1 < gs.size() && x > gs[gi].compat) x -= gs[gi++].compat; }
        else { double b = -1; gi = 0; for (size_t i = 0; i < gs.size(); i++) { double e = acc[i].se(), g = e / sqrt(acc[i].n + 1); if (g > b) b = g, gi = i; } } }
      auto &g = gs[gi]; auto &X = B[g.k[0]], &Y = B[g.k[2]]; if (X.empty() || Y.empty()) continue;
      U a = X[r() % X.size()], b = Y[r() % Y.size()];
      int orb = 0; { set<U> o; for (int i = 0; i < 8; i++) o.insert(image(a, i)); orb = o.size(); }
      Search q; q.deadline = cpu() + lim; double cnt, gen; auto x = value(g, a, b, keep, r, q, cnt, gen);
      double scale = (double)X.size() * Y.size() / orb, val = scale * (gen + x.first * x.second);
      lock_guard<mutex> l(mu); auto &A = acc[gi];
      A.n++; A.s += val; A.s2 += val * val; A.top = max(A.top, val); A.gen += scale * gen; A.triples += scale * cnt;
      A.nodes += scale * x.first * q.nodes; A.starts += scale * x.first * q.starts; A.sols += q.sols; A.cuts += q.cut;
    }
  });
  for (auto &t : th) t.join();
  double T = 0, V = 0, G = 0, R = 0, Z = 0, S = 0, top = 0, sols = 0; long pairs = 0, cuts = 0, un = 0;
  vector<pair<double, size_t>> ord;
  for (size_t i = 0; i < gs.size(); i++) { auto &a = acc[i]; if (!a.n) { un++; continue; }
    T += a.mean(); if (a.n > 1) V += a.se() * a.se(); G += a.gen / a.n; R += a.triples / a.n; Z += a.nodes / a.n; S += a.starts / a.n; top = max(top, a.top / a.n); sols += a.sols; pairs += a.n; cuts += a.cuts; ord.push_back({a.mean(), i}); }
  sort(ord.rbegin(), ord.rend());
  for (size_t i = 0; i < ord.size() && i < 5; i++) { auto &g = gs[ord[i].second]; auto &a = acc[ord[i].second];
    printf("  heights %d%d%d sizes %d,%d,%d profiles %zu pairs %.0f cpu-years %.3g +- %.2g\n", g.t[0], g.t[1], g.t[2], g.k[0], g.k[1], g.k[2], g.ps.size(), a.n, a.mean() / 3.156e7, a.se() / 3.156e7); }
  printf("RESULT W %d caps %d cpu_years %.4g se %.2g gen_share %.2f triples %.4g us_per_triple %.4g starts %.4g nodes %.4g pairs %ld cut %ld unsampled %ld top_share %.2f sols %.0f\n",
         W, CAPS, T / 3.156e7, sqrt(V) / 3.156e7, G / T, R, 1e6 * T / R, S, Z, pairs, cuts, un, top / T, sols);
}
