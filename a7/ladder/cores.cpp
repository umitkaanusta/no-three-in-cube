// How small are the failing cores of board triples on one ladder rung?
// A core keeps some points of each of the three boards. Every triple of boards
// with the same sizes and heights that contains the core is refuted with it.
//   cores W SECONDS THREADS SEED [SETS]
// SETS (side five only): known sets, one per line, checked against every core.
// env: K, MX, PEN2, PEN3 as in ladder.cpp; ORDERS deletion orders per triple;
//      GROW node budget of a weakened refutation, times the original nodes.
#define main ladder_main
#include "ladder.cpp"
#undef main
struct Part { U b[N], f[N]; int done, part; };  // part: core layers, size known, points partly known
U inplane(U b) { U k = 0; BITS(p, b) { U r = b & ~((2ull << p) - 1); BITS(q, r) k |= L[p][q]; } return k; }
struct CoreSearch {
  long nodes = 0, limit = 1 << 30; bool cut = false, live = false; int k[N];
  int cap(U b, U f) {
    int r = 0, c = 0; U col = 0; for (int y = 0; y < N; y++) col |= 1ull << (N * y);
    for (int i = 0; i < N; i++) {
      int p = pc(b >> (N * i) & ROW), q = pc(b >> i & col);
      r += p + min(2 - p, pc(f >> (N * i) & ROW)); c += q + min(2 - q, pc(f >> i & col));
    }
    return min(r, c);
  }
  bool test(const Part &n, const vector<P> &in, vector<P> &alive) {
    int c[N];
    for (int h = 0; h < N; h++) {
      c[h] = n.done >> h & 1 ? pc(n.b[h]) : cap(n.b[h], n.f[h]);
      if (n.part >> h & 1 && !(n.done >> h & 1)) {
        if (c[h] < k[h] || secmax(n.b[h], n.f[h], ROW) < k[h]) return false;
      }
    }
    alive.clear();
    for (auto &p : in) { bool ok = true; for (int h = 0; h < N && ok; h++) ok = p[h] <= c[h]; if (ok) alive.push_back(p); }
    if (alive.empty()) return false;
    P lo[2], u[2]; U fx[2][N], fs[2][N];
    for (int d = 0; d < 2; d++) {
      for (int i = 0; i < N; i++) { fx[d][i] = section(n.b, d, i); fs[d][i] = section(n.f, d, i); lo[d][i] = pc(fx[d][i]); u[d][i] = cap(fx[d][i], fs[d][i]); }
      if (!feasible(lo[d], u[d])) return false;
    }
    for (int d = 0; d < 2; d++) {
      int s = 0; for (int x : u[d]) s += min(x, MX);
      for (int i = 0; i < N; i++) {
        int v = min(u[d][i], secmax(fx[d][i], fs[d][i], ROW));
        s -= min(u[d][i], MX) - min(v, MX); u[d][i] = v; if (s < K) return false;
      }
      if (!feasible(lo[d], u[d])) return false;
    }
    return true;
  }
  // Sets live when some assignment of the open layers survives every test.
  void run(const Part &n, const vector<P> &in) {
    if (++nodes > limit) { cut = true; return; }
    vector<P> alive; if (!test(n, in, alive)) return;
    int h = -1, score = 1 << 30, sizes = 0;
    for (int o = 0; o < N; o++) if (!((n.done | n.part) >> o & 1)) {
      int m = 0; for (auto &p : alive) m |= 1 << p[o];
      int sc = 64 * pc(n.f[o]) - 200 * __builtin_ctz(m); if (sc < score) score = sc, h = o, sizes = m;
    }
    if (h < 0) { live = true; return; }
    vector<U> list; vector<P> sub;
    long room = limit - nodes;
    boards(n.f[h], __builtin_ctz(sizes), 31 - __builtin_clz(sizes), [&](U s, int c) { if (sizes >> c & 1 && (long)list.size() <= room) list.push_back(s); });
    if ((long)list.size() > room) { cut = true; return; }
    for (U s : list) {
      Part m = n; m.b[h] = s; m.f[h] = 0; m.done |= 1 << h;
      for (int o = 0; o < N; o++) if (!(m.done >> o & 1)) {
        U x = 0; for (int j = 0; j < N; j++) if (j != h && j != o && m.b[j]) x |= secants(o, h, s, j, m.b[j]);
        m.f[o] &= ~x;
      }
      sub.clear(); int c = pc(s); for (auto &p : alive) if (p[h] == c) sub.push_back(p);
      run(m, sub); if (cut || live) return;
    }
  }
};
Part part(const Group &g, const U *c) {
  Part n{}; for (int i = 0; i < 3; i++) { n.b[g.t[i]] = c[i]; n.part |= 1 << g.t[i]; }
  for (int h = 0; h < N; h++) {
    U x = n.b[h] | inplane(n.b[h]);
    for (int i = 0; i < 3; i++) for (int j = i + 1; j < 3; j++) if (g.t[i] != h && g.t[j] != h) x |= secants(h, g.t[i], c[i], g.t[j], c[j]);
    n.f[h] = ((1ull << C) - 1) & ~x;
    if (n.part >> h & 1 && pc(n.b[h]) == g.k[n.b[h] == c[0] && h == g.t[0] ? 0 : h == g.t[1] ? 1 : 2]) n.f[h] = 0, n.done |= 1 << h;
  }
  return n;
}
bool refuted(const Group &g, const U *c, long limit, long &nodes) {
  CoreSearch q; q.limit = limit; for (int i = 0; i < 3; i++) q.k[g.t[i]] = g.k[i];
  q.run(part(g, c), g.ps); nodes = q.nodes; return !q.cut && !q.live;
}
int main(int c, char **v) {
  auto env = [](const char *n, int d) { return getenv(n) ? atoi(getenv(n)) : d; };
  K = env("K", K); MX = env("MX", MX); PEN2 = env("PEN2", 5); PEN3 = env("PEN3", 200);
  int orders = env("ORDERS", 3), grow = env("GROW", 20);
  init(); W = atoi(v[1]); double secs = atof(v[2]); int threads = atoi(v[3]), seed = atoi(v[4]);
  buildBoards(max(0, W - 2 * MX)); auto gs = groups(threads);
  vector<double> pick; double tot = 0;
  for (auto &g : gs) { int s = g.t[1] - g.t[0]; pick.push_back(tot += g.compat / (s == 3 ? PEN3 : s == 2 ? PEN2 : 1)); }
  vector<array<U, N>> known;
  if (c > 5) { ifstream in(v[5]); string l; while (getline(in, l)) { array<U, N> a{}; istringstream ss(l); int x; while (ss >> x) a[x / C] |= 1ull << (x % C);
    // Rung W may reject a set whose heaviest triple on any axis exceeds W.
    P q[3]; for (int i = 0; i < N; i++) q[0][i] = pc(a[i]), q[1][i] = pc(section(a.data(), 0, i)), q[2][i] = pc(section(a.data(), 1, i));
    if (apOK(q[0]) && apOK(q[1]) && apOK(q[2])) known.push_back(a); }
    printf("CONTROL %zu known sets belong to rungs <= W\n", known.size()); }
  struct Rec { double w, t; bool root; int s[3], full; double cov; long nodes; };
  vector<Rec> recs; mutex mu; long bad = 0, checked = 0, live = 0; vector<thread> th; time_t t0 = time(0);
  for (int w = 0; w < threads; w++) th.emplace_back([&, w] {
    mt19937_64 r(seed * 1000 + w); auto uni = [&] { return (r() >> 11) * 0x1p-53; };
    while (time(0) - t0 < secs) {
      size_t gi = min<size_t>(lower_bound(pick.begin(), pick.end(), uni() * tot) - pick.begin(), gs.size() - 1);
      auto &g = gs[gi]; double prob = (pick[gi] - (gi ? pick[gi - 1] : 0)) / tot;
      auto &X = B[g.k[0]], &Y = B[g.k[2]]; if (X.empty() || Y.empty()) continue;
      U b[3] = {X[r() % X.size()], 0, Y[r() % Y.size()]}; double cnt = 0;
      boards(((1ull << C) - 1) & ~secants(1, 0, b[0], 2, b[2]), g.k[1], g.k[1], [&](U s, int) { cnt++; if (r() % (U)cnt == 0) b[1] = s; });
      if (!cnt) continue;
      set<U> o; for (int i = 0; i < 8; i++) o.insert(image(b[0], i));
      Rec q{}; q.w = (double)X.size() * Y.size() / o.size() * cnt / prob; q.full = g.k[0] + g.k[1] + g.k[2];
      double t = cpu(); long base, dummy; bool dead = refuted(g, b, 20000000, base); q.t = cpu() - t; q.nodes = base; q.root = base == 1;
      if (!dead) { lock_guard<mutex> l(mu); live++; continue; }
      U best[3] = {b[0], b[1], b[2]}; int bs = q.full;
      for (int z = 0; z < (base > 2000 ? 1 : orders); z++) {
        vector<pair<int, int>> pt; for (int i = 0; i < 3; i++) BITS(p, b[i]) pt.push_back({i, (int)p}); shuffle(pt.begin(), pt.end(), r);
        U e[3] = {b[0], b[1], b[2]};
        for (auto &p : pt) { e[p.first] ^= 1ull << p.second; if (!refuted(g, e, base == 1 ? 1 : base * grow, dummy)) e[p.first] ^= 1ull << p.second; }
        int s = pc(e[0]) + pc(e[1]) + pc(e[2]); if (s < bs) { bs = s; copy(e, e + 3, best); }
      }
      // Compatible triples containing the core: exact list sizes, sampled joins.
      vector<U> P0, P2; for (U s : X) if ((s & best[0]) == best[0]) P0.push_back(s); for (U s : Y) if ((s & best[2]) == best[2]) P2.push_back(s);
      double m = 0; int J = 100;
      for (int j = 0; j < J; j++) {
        U f = ((1ull << C) - 1) & ~secants(1, 0, P0[r() % P0.size()], 2, P2[r() % P2.size()]); if (best[1] & ~f) continue;
        // boards of the middle size inside f that contain the core part
        f &= ~inplane(best[1]) | best[1];
        boards(f, g.k[1], g.k[1], [&](U s, int) { m += (s & best[1]) == best[1]; });
      }
      q.cov = max(1.0, m / J * P0.size() * P2.size()); for (int i = 0; i < 3; i++) q.s[i] = pc(best[i]);
      long hit = 0, chk = 0;
      for (auto &a : known) {
        P s; for (int h = 0; h < N; h++) s[h] = pc(a[h]); if (find(g.ps.begin(), g.ps.end(), s) == g.ps.end()) continue;
        int in = 0; for (int i = 0; i < 3; i++) in += pc(a[g.t[i]] & best[i]); chk += in >= bs - 2; hit += in == bs;
      }
      lock_guard<mutex> l(mu); recs.push_back(q); bad += hit; checked += chk;
    }
  });
  for (auto &t : th) t.join();
  double Wt = 0, T = 0; for (auto &q : recs) Wt += q.w, T += q.w * q.t;
  printf("samples %zu live %ld triples (self-normalised weights) %.3g mean us %.3g\n", recs.size(), live, Wt / recs.size(), 1e6 * T / Wt);
  if (known.size()) printf("CONTROL near misses %ld violations %ld\n", checked, bad);
  for (int z = 0; z < 2; z++) {
    double w = 0, t = 0, inv = 0, sz = 0, full = 0, s[3] = {}; vector<pair<double, double>> cs, cv; int n = 0; double tsz = 0, tinv = 0;
    for (auto &q : recs) if (q.root == !z) { n++; double a = q.s[0] + q.s[1] + q.s[2]; w += q.w; t += q.w * q.t; inv += q.w / q.cov; tinv += q.w * q.t / q.cov; sz += q.w * a; tsz += q.w * q.t * a; full += q.w * q.full; for (int i = 0; i < 3; i++) s[i] += q.w * q.s[i]; cs.push_back({a, q.w}); cv.push_back({q.cov, q.w}); }
    if (!n) continue;
    auto quant = [&](vector<pair<double, double>> x, double f) { sort(x.begin(), x.end()); double a = 0; for (auto &p : x) if ((a += p.second) >= f * w) return p.first; return x.back().first; };
    printf("%s n %d share of triples %.3f share of time %.3f | core mean %.1f of %.0f (layers %.1f %.1f %.1f) time-weighted %.1f p10 %.0f p50 %.0f p90 %.0f | coverage p10 %.3g p50 %.3g p90 %.3g | fewest cores / triples %.3g time-weighted %.3g\n",
           z ? "DEEP" : "ROOT", n, w / Wt, t / T, sz / w, full / w, s[0] / w, s[1] / w, s[2] / w, tsz / t, quant(cs, .1), quant(cs, .5), quant(cs, .9), quant(cv, .1), quant(cv, .5), quant(cv, .9), inv / w, tinv / t);
  }
}
