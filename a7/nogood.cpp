// Offline nogood pilot (sampling only). Reads SNAP lines of depth-1
// parents (budget.cpp -DSNAP) on stdin, regenerates their children with
// the unchanged adaptive branch, and measures how small an explanation of
// each immediate test() failure can be, and how many siblings it covers.
//
// A family is one band of Choices: one plane h, one target size v, one
// pre-selection node. The oracle for a subset C of a board's new points
// rebuilds the band's node with plane h holding its inherited points plus
// C, plane h left open with cap v, all other state recomputed by test.
// If |inherited|+|C| = v, plane h can hold nothing else and is closed.
// test() only uses upper bounds and is monotone in the fixed points, so a
// rejection holds for every sibling containing C.
//
//   nogood M [samples] [seed] < parents.snap     (env CHECK=1 PASSBRANCH=k)
#define BUDGET_LIBRARY
#include "budget.cpp"
#include <iostream>
#include <sstream>
using namespace budget;

// Copy of pp::test (CENTRAL unset) recording where it fails and counting
// capacity calls. Cross-checked against pp::test on every child.
struct Why { int code = 3, axis = -1, plane = -1, shortage = 0; long caps = 0; };
int test2(const Node &u, Mask free[N], int cap[N], Why &w) {
    int left = -goal;
    for (int h = 0; h < N; h++) left += (u.done >> h & 1) ? pop(u.s[h]) : u.xcap[h];
    if (left < 0) return w.code = 0, w.shortage = -left, 0;
    for (int h = 0; h < N; h++) {
        if (u.done >> h & 1) { free[h] = 0, cap[h] = pop(u.s[h]); continue; }
        if (!allowed(u, h, free[h])) return w.code = 0, w.plane = h, w.shortage = 99, 0;
        int c = u.xcap[h];
        if (pop(u.s[h]) > c) return w.code = 0, w.plane = h, w.shortage = 98, 0;
        w.caps++;
        cap[h] = capacity(u.s[h], free[h], c, max(pop(u.s[h]), c - left));
        left -= c - cap[h];
        if (left < 0) return w.code = 0, w.plane = h, w.shortage = -left, 0;
    }
    for (int axis = 0; axis < 2; axis++) {
        Stack fixed{}, avail{};
        for (int h = 0; h < N; h++) {
            EACH(p, u.s[h]) { int j = axis ? p % N : p / N, k = axis ? p / N : p % N; fixed[j] |= bit(N * h + k); }
            EACH(p, free[h]) { int j = axis ? p % N : p / N, k = axis ? p / N : p % N; avail[j] |= bit(N * h + k); }
        }
        int l = -goal;
        for (int j = 0; j < N; j++) l += axis ? u.zcap : u.ycap[j];
        for (int j = 0; j < N; j++) {
            int c = axis ? u.zcap : u.ycap[j];
            Mask f = avail[j];
            EACH(p, fixed[j]) EACH(q, fixed[j] & (bit(p) - 1)) f &= ~line[p][q];
            w.caps++;
            int t = capacity(fixed[j], f, c, max(0, c - l));
            l -= c - t;
            if (l < 0) return w.code = 1 + axis, w.axis = axis, w.plane = j, w.shortage = -l, 1 + axis;
        }
    }
    return w.code = 3, 3;
}
long oracleCalls = 0;
bool rejects(const Node &before, int h, Mask C, int v, long *caps = nullptr) {
    Node w = before;
    w.s[h] |= C;
    if (pop(w.s[h]) == v) w.done |= 1 << h;
    Mask f[N]; int c[N]; Why why;
    oracleCalls++;
    bool r = test2(w, f, c, why) < 3;
    if (caps) *caps += why.caps;
    return r;
}
// One level of lookahead: w passes test only if some child of the complete
// adaptive branch of w also passes test. Every alternative is enumerated.
long branchKids = 0;
bool rejects2(const Node &before, int h, Mask C, int v) {
    if (rejects(before, h, C, v)) return true;
    Node w = before;
    w.s[h] |= C;
    if (pop(w.s[h]) == v) w.done |= 1 << h;
    Choices cc;
    branch(w, cc, true);
    for (size_t i = 0; i < cc.boards.size(); i++) {
        branchKids++;
        Mask f[N]; int c[N]; Why why;
        if (test2(cc.at(i), f, c, why) == 3) return false;
    }
    return true;
}
// Blocking contribution of a new point i of plane h: free cells of other
// open planes on secants through i and a fixed point of a third plane.
int blocking(const Node &u, const Mask free[], int h, int i) {
    int n = 0;
    for (int x = 0; x < N; x++) {
        if ((u.done >> x & 1) || x == h) continue;
        Mask ban = 0;
        for (int a = 0; a < N; a++) if (a != h && a != x && u.s[a]) EACH(j, u.s[a]) ban |= proj[h][a][x][i][j];
        n += pop(ban & free[x]);
    }
    return n;
}
Mask minimize(const Node &before, int h, Mask C, int v, const vector<int> &order, long *caps) {
    for (int i : order) if (C >> i & 1 && rejects(before, h, C & ~bit(i), v, caps)) C &= ~bit(i);
    return C;
}
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main(int argc, char **argv) {
    M = argc > 1 ? atoi(argv[1]) : 12;
    int samples = argc > 2 ? atoi(argv[2]) : 500;
    mt19937_64 rng(argc > 3 ? atoi(argv[3]) : 1);
    const bool check = getenv("CHECK") != nullptr;
    const int passBranch = getenv("PASSBRANCH") ? atoi(getenv("PASSBRANCH")) : 50;
    setup(); scores();
    string text;
    while (getline(cin, text)) {
        istringstream in(text);
        string tag, t;
        long id, parent, probe; int depth, J, slack, done, zcap; size_t fanout; double wgt;
        in >> tag;
        if (tag != "SNAP") continue;
        in >> id >> parent >> probe >> depth >> fanout >> goal >> J >> slack >> done >> zcap >> wgt;
        unsigned long long S[N], F[N]; int C[N], X[N], Y[N];
        auto read = [&](const char *want, auto *a) { in >> t; if (t != want) abort(); for (int x = 0; x < N; x++) in >> a[x]; };
        read("S", S), read("F", F), read("C", C), read("X", X), read("Y", Y);
        Node u;
        u.J = J, u.done = done, u.zcap = zcap;
        for (int x = 0; x < N; x++) u.s[x] = S[x], u.xcap[x] = X[x], u.ycap[x] = Y[x];
        { Mask f[N]; int c[N]; Why w;   // reconstruction check
          if (test2(u, f, c, w) != 3) abort();
          for (int x = 0; x < N; x++) if (f[x] != F[x] || c[x] != C[x]) abort(); }
        double t0 = now();
        Choices ch;
        branch(u, ch, true);
        double parentSecs = now() - t0;
        if (ch.boards.size() != fanout) abort();
        // Children: immediate test, with failure location.
        size_t n = ch.boards.size();
        vector<char> fail(n);
        vector<Why> why(n);
        long baseCaps = 0, mismatch = 0;
        double testSecs = 0;
        int codes[4]{};
        size_t begin = 0;
        struct Fam { size_t begin, end; int h, v; Node before; };
        vector<Fam> fams;
        for (auto &b : ch.bands) {
            int v = pop(ch.boards[begin]);
            fams.push_back({begin, b.end, b.h, v, b.before});
            begin = b.end;
        }
        vector<size_t> passing;
        for (size_t i = 0; i < n; i++) {
            Node c = ch.at(i);
            Mask f[N]; int cp[N];
            double s0 = now();
            test2(c, f, cp, why[i]);
            testSecs += now() - s0;
            if (check) { Mask f2[N]; int c2[N]; if ((pp::test(c, f2, c2) == 3) != (why[i].code == 3)) mismatch++; }
            baseCaps += why[i].caps;
            fail[i] = why[i].code < 3;
            codes[why[i].code]++;
            if (!fail[i]) passing.push_back(i);
        }
        // Cost of children that pass test: their own branch, sampled.
        double passSecs = 0; size_t passKids = 0;
        shuffle(passing.begin(), passing.end(), rng);
        size_t np = min(passing.size(), size_t(passBranch));
        for (size_t k = 0; k < np; k++) {
            Choices cc;
            double s0 = now();
            branch(ch.at(passing[k]), cc, true);
            passSecs += now() - s0;
            passKids += cc.boards.size();
        }
        double passEst = np ? passSecs / np * passing.size() : 0;
        printf("PARENT %ld fanout %zu families %zu pass %zu fail x:%d y:%d z:%d parent %.3fs childtests %.3fs passbranch~%.3fs (kids/pass %.1f) mismatch %ld\n",
               id, n, fams.size(), passing.size(), codes[0], codes[1], codes[2], parentSecs, testSecs, passEst,
               np ? double(passKids) / np : 0.0, mismatch);
        auto famOf = [&](size_t i) { for (auto &f : fams) if (i < f.end) return &f; abort(); };
        // Phase 1: minimize explanations for a sample of failures.
        vector<size_t> failed;
        for (size_t i = 0; i < n; i++) if (fail[i]) failed.push_back(i);
        shuffle(failed.begin(), failed.end(), rng);
        failed.resize(min(failed.size(), size_t(samples)));
        int hist[CELLS + 1]{}, histOrder[3][CELLS + 1]{};
        long calls0 = oracleCalls, fullMiss = 0;
        double e0 = now();
        long origSize = 0, newCount = 0;
        vector<pair<Fam *, Mask>> sampled;
        for (size_t i : failed) {
            Fam &f = *famOf(i);
            Mask board = ch.boards[i], base = f.before.s[f.h], all = board & ~base;
            origSize += pop(board), newCount += pop(all);
            if (!rejects(f.before, f.h, all, f.v)) { fullMiss++; continue; }
            vector<int> asc, rnd, blk;
            EACH(p, all) asc.push_back(p);
            rnd = asc; shuffle(rnd.begin(), rnd.end(), rng);
            Mask fr[N]; int cp[N]; Why w;
            test2(f.before, fr, cp, w);
            blk = asc;
            sort(blk.begin(), blk.end(), [&](int a, int b) { return blocking(f.before, fr, f.h, a) < blocking(f.before, fr, f.h, b); });
            Mask best = all;
            const vector<int> *orders[3] = {&asc, &rnd, &blk};
            for (int o = 0; o < 3; o++) {
                Mask m = minimize(f.before, f.h, all, f.v, *orders[o], nullptr);
                histOrder[o][pop(m)]++;
                if (pop(m) < pop(best)) best = m;
            }
            hist[pop(best)]++;
            sampled.push_back({&f, best});
        }
        double eSecs = now() - e0;
        size_t ns = failed.size();
        printf("  EXPLAIN samples %zu board %.2f new %.2f oraclemiss %ld calls/expl %.1f ms/expl %.3f hist",
               ns, ns ? double(origSize) / ns : 0, ns ? double(newCount) / ns : 0, fullMiss,
               ns ? double(oracleCalls - calls0) / ns : 0, ns ? 1000 * eSecs / ns : 0);
        for (int k = 0; k <= CELLS; k++) if (hist[k]) printf(" %d:%d", k, hist[k]);
        int cum = 0;
        printf(" |");
        for (int k = 0; k <= 6; k++) { cum += hist[k]; if (k >= 3) printf(" <=%d:%.3f", k, ns ? double(cum) / ns : 0); }
        for (int o = 0; o < 3; o++) {
            double mean = 0; int cnt = 0;
            for (int k = 0; k <= CELLS; k++) mean += k * histOrder[o][k], cnt += histOrder[o][k];
            printf(" order%d %.2f", o, cnt ? mean / cnt : 0);
        }
        puts("");
        static const int look = getenv("LOOKAHEAD") ? atoi(getenv("LOOKAHEAD")) : 0;
        if (look) {
            shuffle(passing.begin(), passing.end(), rng);
            int dies = 0, tried = 0, hist2[CELLS + 1]{};
            long calls = 0; double secs = 0;
            vector<char> cov(n);
            vector<pair<Fam *, Mask>> expl;
            for (size_t k = 0; k < passing.size() && tried < look; k++, tried++) {
                size_t i = passing[k];
                Fam &f = *famOf(i);
                Mask all = ch.boards[i] & ~f.before.s[f.h];
                double s0 = now();
                long c0 = oracleCalls;
                bool d = rejects2(f.before, f.h, all, f.v);
                if (d) {
                    dies++;
                    vector<int> order;
                    EACH(p, all) order.push_back(p);
                    Mask fb[N]; int cb[N]; Why wb;
                    test2(f.before, fb, cb, wb);
                    sort(order.begin(), order.end(), [&](int a, int b) { return blocking(f.before, fb, f.h, a) < blocking(f.before, fb, f.h, b); });
                    Mask C2 = all;
                    for (int p : order) if (C2 >> p & 1 && rejects2(f.before, f.h, C2 & ~bit(p), f.v)) C2 &= ~bit(p);
                    hist2[pop(C2)]++;
                    for (size_t j = f.begin; j < f.end; j++) if ((ch.boards[j] & C2) == C2) cov[j] = 1;
                    expl.push_back({&f, C2});
                }
                secs += now() - s0; calls += oracleCalls - c0;
            }
            long covered = 0, coveredPass = 0;
            for (size_t j = 0; j < n; j++) covered += cov[j], coveredPass += cov[j] && !fail[j];
            printf("  LOOKAHEAD tried %d die-at-next %d hist", tried, dies);
            for (int k = 0; k <= CELLS; k++) if (hist2[k]) printf(" %d:%d", k, hist2[k]);
            printf(" | union of %zu covers %.4f of all, %.4f of passing | calls/expl %.0f s/expl %.3f kids %ld\n",
                   expl.size(), double(covered) / n, double(coveredPass) / passing.size(), dies ? double(calls) / dies : 0,
                   dies ? secs / dies : 0, branchKids);
            fflush(stdout);
            continue;
        }
        // Phase 2: online learning in original order within each family.
        long skipped = 0, skippedFail = 0, learned = 0, unique = 0, liveCaps = 0, bad = 0;
        double l0 = now();
        set<pair<int, Mask>> seen;
        double indexSecs = 0, extractSecs = 0, killSecs = 0;
        vector<long> marginal;
        for (auto &f : fams) {
            size_t m = f.end - f.begin, words = (m + 63) / 64;
            double i0 = now();
            vector<vector<uint64_t>> index(CELLS, vector<uint64_t>(words));
            for (size_t k = 0; k < m; k++) EACH(p, ch.boards[f.begin + k]) index[p][k / 64] |= 1ull << (k % 64);
            vector<uint64_t> dead(words);
            indexSecs += now() - i0;
            Mask base = f.before.s[f.h];
            for (size_t k = 0; k < m; k++) {
                size_t i = f.begin + k;
                if (dead[k / 64] >> (k % 64) & 1) {
                    skipped++;
                    if (!fail[i]) bad++;  // a killed board must fail test
                    else skippedFail++;
                    continue;
                }
                Node c = ch.at(i);
                Mask fr[N]; int cp[N]; Why w;
                if (test2(c, fr, cp, w) == 3) { liveCaps += w.caps; continue; }
                liveCaps += w.caps;
                double x0 = now();
                Mask all = ch.boards[i] & ~base;
                vector<int> order;
                EACH(p, all) order.push_back(p);
                Mask fb[N]; int cb[N]; Why wb;
                test2(f.before, fb, cb, wb);
                sort(order.begin(), order.end(), [&](int a, int b) { return blocking(f.before, fb, f.h, a) < blocking(f.before, fb, f.h, b); });
                if (!rejects(f.before, f.h, all, f.v, &liveCaps)) { extractSecs += now() - x0; continue; }
                Mask C = minimize(f.before, f.h, all, f.v, order, &liveCaps);  // C = 0 kills the family
                extractSecs += now() - x0;
                learned++;
                if (seen.insert({int(&f - &fams[0]), C}).second) unique++;
                double k0 = now();
                vector<uint64_t> kill(words, ~0ull);
                EACH(p, C) for (size_t q = 0; q < words; q++) kill[q] &= index[p][q];
                long add = 0;
                for (size_t q = 0; q < words; q++) add += __builtin_popcountll(kill[q] & ~dead[q]), dead[q] |= kill[q];
                killSecs += now() - k0;
                marginal.push_back(add);
            }
        }
        double lSecs = now() - l0;
        long nfail = n - passing.size();
        sort(marginal.begin(), marginal.end());
        double mean = 0; for (long a : marginal) mean += a;
        printf("  ONLINE skipped %ld (%.3f of all, %.3f of failures) bad %ld learned %ld unique %ld marginal mean %.1f median %ld "
               "caps %ld vs base %ld (avoided %.3f) time %.3fs vs childtests %.3fs (index %.3f extract %.3f kill %.3f)\n",
               skipped, double(skipped) / n, nfail ? double(skippedFail) / nfail : 0, bad, learned, unique,
               marginal.empty() ? 0 : mean / marginal.size(), marginal.empty() ? 0 : marginal[marginal.size() / 2],
               liveCaps, baseCaps, 1 - double(liveCaps) / baseCaps, lSecs, testSecs, indexSecs, extractSecs, killSecs);
        // Offline optimistic coverage: union of sampled explanations' kill sets.
        {
            vector<char> covered(n);
            vector<vector<size_t>> sets;
            for (auto &[f, Cm] : sampled) {
                vector<size_t> s;
                for (size_t i = f->begin; i < f->end; i++) if ((ch.boards[i] & Cm) == Cm) s.push_back(i);
                sets.push_back(move(s));
            }
            long total = 0; vector<long> curve;
            vector<char> used(sets.size());
            for (size_t round = 0; round < sets.size(); round++) {
                long best = 0; size_t bi = 0;
                for (size_t k = 0; k < sets.size(); k++) if (!used[k]) {
                    long g = 0; for (size_t i : sets[k]) g += !covered[i];
                    if (g > best) best = g, bi = k;
                }
                if (!best) break;
                used[bi] = 1; total += best; curve.push_back(total);
                for (size_t i : sets[bi]) covered[i] = 1;
            }
            printf("  OFFLINE sampled %zu union %.3f of failures; greedy top1 %.3f top10 %.3f top100 %.3f\n", sets.size(),
                   nfail ? double(total) / nfail : 0, curve.size() ? double(curve[0]) / nfail : 0,
                   curve.size() ? double(curve[min<size_t>(9, curve.size() - 1)]) / nfail : 0,
                   curve.size() ? double(curve[min<size_t>(99, curve.size() - 1)]) / nfail : 0);
        }
        fflush(stdout);
    }
}
