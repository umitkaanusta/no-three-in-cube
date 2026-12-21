// Paired measurement of oblique plane bounds on one ladder rung. For each sampled
// triple the same middle boards are solved with OBL=0, 1 and 2.
//   obl W SECONDS THREADS SEED          env as ladder.cpp, KEEP, LIMIT
#define main ladder_main
#include "ladder.cpp"
#undef main
int main(int c, char **v) {
  auto env = [](const char *n, int d) { return getenv(n) ? atoi(getenv(n)) : d; };
  K = env("K", K); MX = env("MX", MX); OBLC = env("OBLC", 2);
  init(); initObl(); W = atoi(v[1]); double secs = atof(v[2]); int threads = atoi(v[3]), seed = atoi(v[4]);
  int keep = env("KEEP", 16); double lim = env("LIMIT", 30);
  buildBoards(max(0, W - 2 * MX)); auto gs = groups(threads);
  printf("normals %zu\n", NORM.size());
  vector<double> pick; double tot = 0;
  for (auto &g : gs) pick.push_back(tot += g.compat);
  // per level: weighted time, nodes, starts surviving the root test, cuts
  double T[3] = {}, Nd[3] = {}, Sv[3] = {}, Sv0 = 0, kill[3] = {}, killT[3] = {}, T0surv = 0; long cuts[3] = {}, pairs = 0, mids = 0, sols = 0;
  mutex mu; vector<thread> th; time_t t0 = time(0);
  for (int w = 0; w < threads; w++) th.emplace_back([&, w] {
    mt19937_64 r(seed * 1000 + w); auto uni = [&] { return (r() >> 11) * 0x1p-53; };
    while (time(0) - t0 < secs) {
      size_t gi = min<size_t>(lower_bound(pick.begin(), pick.end(), uni() * tot) - pick.begin(), gs.size() - 1);
      auto &g = gs[gi]; double prob = (pick[gi] - (gi ? pick[gi - 1] : 0)) / tot;
      auto &X = B[g.k[0]], &Y = B[g.k[2]]; if (X.empty() || Y.empty()) continue;
      U a = X[r() % X.size()], b = Y[r() % Y.size()];
      vector<U> mid; double cnt = 0;
      boards(((1ull << C) - 1) & ~secants(g.t[1], g.t[0], a, g.t[2], b), g.k[1], g.k[1], [&](U s, int) {
        cnt++; if ((int)mid.size() < keep) mid.push_back(s); else { U j = r() % (U)cnt; if (j < (U)keep) mid[j] = s; } });
      set<U> o; for (int i = 0; i < 8; i++) o.insert(image(a, i));
      double wt = (double)X.size() * Y.size() / o.size() / prob;
      double t[3] = {}, nd[3] = {}, sv[3] = {}, kl[3] = {}, klT[3] = {}, t0s = 0; long ct[3] = {}, sl = 0;
      for (U m : mid) {
        double tm[3]; long nn[3];
        for (int l = 0; l < 3; l++) {
          Search q; q.obl = l; q.deadline = cpu() + lim; double s0 = cpu();
          q.run(start(g.t, a, m, b), g.ps); tm[l] = cpu() - s0; nn[l] = q.nodes;
          t[l] += tm[l]; nd[l] += q.nodes; sv[l] += q.nodes > 1; ct[l] += q.cut; if (!l) sl += q.sols;
        }
        if (nn[0] > 1) { t0s += tm[0]; for (int l = 1; l < 3; l++) if (nn[l] == 1) kl[l]++, klT[l] += tm[0]; }
      }
      double f = mid.empty() ? 0 : wt * cnt / mid.size();
      lock_guard<mutex> l(mu); pairs++; mids += mid.size(); sols += sl;
      for (int i = 0; i < 3; i++) { T[i] += f * t[i]; Nd[i] += f * nd[i]; Sv[i] += f * sv[i]; cuts[i] += ct[i]; kill[i] += f * kl[i]; killT[i] += f * klT[i]; }
      T0surv += f * t0s;
    }
  });
  for (auto &t : th) t.join();
  if (getenv("SLACK")) { // slack of the oblique bound at sampled root survivors, against the coordinate sections
    map<int, long> h; mt19937_64 r(seed);
    for (int i = 0; i < 4000; i++) {
      auto &g = gs[r() % gs.size()]; auto &X = B[g.k[0]], &Y = B[g.k[2]]; if (X.empty() || Y.empty()) continue;
      U a = X[r() % X.size()], b = Y[r() % Y.size()]; vector<U> mid;
      boards(((1ull << C) - 1) & ~secants(g.t[1], g.t[0], a, g.t[2], b), g.k[1], g.k[1], [&](U s, int) { if (mid.size() < 4) mid.push_back(s); });
      for (U m : mid) { Search q; q.obl = 0; vector<P> al; Node n = start(g.t, a, m, b); if (!q.test(n, g.ps, al)) continue;
        U fr[N]; for (int h = 0; h < N; h++) fr[h] = n.fixed >> h & 1 ? 0 : n.f[h];
        OSLACK[0] = OSLACK[1] = 1 << 20; bool ok = oblique(n.b, fr, ~n.fixed & ROW, 2); h[ok ? OSLACK[1] : -1]++; }
    }
    printf("oblique slack (points above %d) at root survivors:", K); for (auto &x : h) printf(" %d:%ld", x.first, x.second); printf("\n");
  }
  printf("RESULT W %d pairs %ld middles %ld sols %ld | base cpu-years %.4g\n", W, pairs, mids, sols, T[0] / pairs / 3.156e7);
  for (int l = 0; l < 3; l++)
    printf("  OBL=%d time x%.3f nodes x%.3f root survivors x%.3f | root kill of base survivors %.3f (time share %.3f) cuts %ld\n",
           l, T[l] / T[0], Nd[l] / Nd[0], Sv[l] / Sv[0], l ? kill[l] / Sv[0] : 0, l ? killT[l] / T0surv : 0, cuts[l]);
}
