"""Offline LP pilot for CC_GLOBAL.md (numerical evidence only, no pruning).

Usage: PYTHONPATH=. .venv/bin/python a7/global_lp.py n snaps lists [--set FILE] [--ids a,b] [--budget SECONDS]

For each snapshot (budget.cpp -DSNAP) and its plane lists (global.cpp),
maximize the number of new points over the free cells V with 0 <= v <= 1:
  M1  plane caps of all 3n planes, residual capacity of every geometric line;
      a line with one fixed point gives every edge of the conflict graph.
  M2  M1 + conflict cliques beyond single lines: triangles whose three edges
      lie on different lines (different fixed witnesses), extended greedily,
      added by separation for at most five rounds (all at once if few).
  M13 M1 + exact board distributions of completely listed planes.
  M123 everything.
A node is a candidate cut when the optimum is below R = goal - |S| - 1e-6.
With --set, the given complete set (containing every prefix) must satisfy
every generated constraint and appear in every complete plane list.
"""
import sys, time
from collections import defaultdict
from ortools.linear_solver import pywraplp
from model import grid_lines

EPS = 1e-6


def parse_snaps(path):
    out = {}
    for text in open(path):
        f = text.split()
        if not f or f[0] != 'SNAP':
            continue
        d = dict(id=int(f[1]), parent=int(f[2]), probe=int(f[3]), depth=int(f[4]), fanout=int(f[5]),
                 goal=int(f[6]), J=int(f[7]), slack=int(f[8]), done=int(f[9]), zcap=int(f[10]), w=float(f[11]))
        rest = f[12:]
        n = (len(rest) - 5) // 5
        for t in range(5):
            tag, vals = rest[t * (n + 1)], rest[t * (n + 1) + 1:(t + 1) * (n + 1)]
            d[tag] = [int(v) for v in vals]
        out[d['id']] = d
    return out


def parse_lists(path):
    out, cur, times = {}, None, {}
    for text in open(path):
        f = text.split()
        if f[0] == 'NODE':
            cur = out.setdefault(int(f[1]), [])
        elif f[0] == 'PL':
            a, k, c, lo, s = map(int, f[1:6])
            cur.append(dict(axis=a, k=k, cap=c, lo=lo, s=s, fixed=int(f[6]), avail=int(f[7]),
                            status=f[8], boards=[int(b) for b in f[10:]]))
            assert f[8] == 'TRUNC' or int(f[9]) == len(f) - 10
        elif f[0] == 'END':
            times[int(f[1])] = float(f[2])
    return out, times


def cell(n, a, k, i):
    r, c = divmod(i, n)
    return (k, r, c) if a == 0 else (r, k, c) if a == 1 else (r, c, k)


def bits(m):
    while m:
        b = m & -m
        yield b.bit_length() - 1
        m ^= b


class Instance:
    def __init__(self, n, d, planes, lines):
        self.n, self.d = n, d
        self.S = {(x, i // n, i % n) for x in range(n) for i in bits(d['S'][x])}
        self.V = sorted((x, i // n, i % n) for x in range(n) for i in bits(d['F'][x]))
        assert not self.S & set(self.V)
        self.idx = {p: j for j, p in enumerate(self.V)}
        self.R = d['goal'] - len(self.S)
        self.lines = []    # (free indices, rhs)
        self.edge_line = {}
        self.adj = [0] * len(self.V)
        for L in lines:
            k = sum(p in self.S for p in L)
            free = [self.idx[p] for p in L if p in self.idx]
            assert k <= 2, 'prefix has three collinear points'
            assert not (k == 2 and free), 'free cell on a line with two fixed points'
            if len(free) > 2 - k:
                self.lines.append((free, 2 - k))
            if k == 1:
                for a in free:
                    for b in free:
                        if a < b:
                            self.edge_line[a, b] = id(L)
                            self.adj[a] |= 1 << b
                            self.adj[b] |= 1 << a
        self.planes = []
        for P in planes:
            members = [cell(n, P['axis'], P['k'], i) for i in bits(P['avail'])]
            fixed = [cell(n, P['axis'], P['k'], i) for i in bits(P['fixed'])]
            assert set(fixed) == {p for p in self.S if p[P['axis']] == P['k']}
            vin = [p for p in self.V if p[P['axis']] == P['k']]
            # avail is V in this plane minus in-plane secants of fixed points
            assert set(members) <= set(vin)
            P = dict(P, cells=[self.idx[p] for p in vin], avail_cells=[self.idx[p] for p in members],
                     removed=len(vin) - len(members), nfixed=len(fixed))
            self.planes.append(P)

    def triangles(self):
        tri = []
        for (a, b), la in self.edge_line.items():
            common = self.adj[a] & self.adj[b] & ~((1 << (b + 1)) - 1)
            for c in bits(common):
                if self.edge_line[a, c] != la:
                    tri.append((a, b, c))
        return tri

    def extend(self, clique, v):
        cand = -1
        for a in clique:
            cand &= self.adj[a]
        clique = list(clique)
        while cand:
            best = max(bits(cand), key=lambda j: v[j])
            clique.append(best)
            cand &= self.adj[best]
        return tuple(sorted(clique))


def solve(I, cliques, dist):
    s = pywraplp.Solver.CreateSolver('GLOP')
    v = [s.NumVar(0, 1, f'v{j}') for j in range(len(I.V))]
    cons = []
    for free, rhs in I.lines:
        cons.append(('line', (tuple(free), rhs), s.Add(sum(v[j] for j in free) <= rhs)))
    for P in I.planes:
        if P['cells']:
            cons.append(('cap', (P['axis'], P['k']), s.Add(sum(v[j] for j in P['cells']) <= P['cap'] - P['nfixed'])))
        if P['removed']:
            for j in set(P['cells']) - set(P['avail_cells']):
                cons.append(('zero', j, s.Add(v[j] <= 0)))
    for C in cliques:
        cons.append(('clique', C, s.Add(sum(v[j] for j in C) <= 1)))
    covered = 0
    if dist:
        for P in I.planes:
            if P['status'] != 'LIST' or not P['cells']:
                continue
            covered += 1
            if not P['boards']:
                return dict(opt=-1, status='empty', covered=covered)
            lam = [s.NumVar(0, 1, '') for _ in P['boards']]
            s.Add(sum(lam) == 1)
            members = defaultdict(list)
            for b, m in zip(lam, P['boards']):
                for i in bits(m & ~P['fixed']):
                    members[I.idx[cell(I.n, P['axis'], P['k'], i)]].append(b)
            for j in P['cells']:
                s.Add(v[j] == sum(members[j]))
    s.Maximize(sum(v))
    r = s.Solve()
    if r != pywraplp.Solver.OPTIMAL:
        return dict(opt=-1, status='infeasible' if r == pywraplp.Solver.INFEASIBLE else f'code{r}', covered=covered)
    return dict(opt=s.Objective().Value(), status='ok', covered=covered, v=[x.solution_value() for x in v],
                duals=[(t, key, c.dual_value()) for t, key, c in cons])


def with_cliques(I, dist, tri_all, rounds=5):
    tri = I.triangles()
    cliques = set(tri) if len(tri) <= tri_all else set()
    res = solve(I, cliques, dist)
    for _ in range(rounds):
        if res['status'] != 'ok':
            break
        v = res['v']
        bad = {I.extend(t, v) for t in tri if v[t[0]] + v[t[1]] + v[t[2]] > 1 + EPS}
        bad -= cliques
        if not bad:
            break
        cliques |= bad
        res = solve(I, cliques, dist)
    res['ntri'] = len(tri)
    res['ncliques'] = len(cliques)
    res['cliques'] = cliques
    return res


def check_completion(I, T, cliques):
    """The complete set T must satisfy every constraint of the full model."""
    assert I.S <= T, 'prefix not contained in the set'
    x = [1 if p in T else 0 for p in I.V]
    assert sum(x) == len(T) - len(I.S) == I.R, (sum(x), I.R)
    for free, rhs in I.lines:
        assert sum(x[j] for j in free) <= rhs
    for C in cliques:
        assert sum(x[j] for j in C) <= 1
    for P in I.planes:
        assert sum(x[j] for j in P['cells']) <= P['cap'] - P['nfixed']
        if P['status'] == 'LIST':
            a, k, n = P['axis'], P['k'], I.n
            board = 0
            for p in T:
                if p[a] == k:
                    r, c = [p[t] for t in range(3) if t != a]
                    board |= 1 << (n * r + c)
            assert board in P['boards'], ('completion board missing', a, k)


def main():
    n, snaps, lists = int(sys.argv[1]), sys.argv[2], sys.argv[3]
    opts = dict(zip(sys.argv[4::2], sys.argv[5::2]))
    budget = float(opts.get('--budget', 300))
    tri_all = int(opts.get('--triall', 20000))
    D = parse_snaps(snaps)
    L, ltimes = parse_lists(lists)
    ids = [int(t) for t in opts['--ids'].split(',')] if '--ids' in opts else sorted(L)
    T = None
    if '--set' in opts:
        T = {tuple(map(int, t)) for t in open(opts['--set']).read().split()}
    lines = grid_lines(n)
    start = time.time()
    for i in ids:
        if time.time() - start > budget:
            print(f'NODE {i} unknown timeout', flush=True)
            continue
        t0 = time.time()
        d = D[i]
        I = Instance(n, d, L[i], lines)
        r1 = solve(I, (), False)
        r2 = with_cliques(I, False, tri_all)
        r13 = solve(I, (), True)
        r123 = with_cliques(I, True, tri_all)
        if T is not None:
            check_completion(I, T, r2['cliques'] | r123['cliques'])
            for r in (r1, r2, r13, r123):
                assert r['status'] == 'ok' and r['opt'] >= I.R - EPS, ('known completion cut', i, r['status'], r['opt'])
        listed = sum(P['status'] == 'LIST' for P in I.planes)
        trunc = [f"{P['axis']}{P['k']}" for P in I.planes if P['status'] == 'TRUNC']
        cut = lambda r: r['status'] != 'ok' or r['opt'] < I.R - EPS
        fmt = lambda r: f"{r['opt']:.4f}" if r['status'] == 'ok' else r['status']
        print(f"NODE {i} depth {d['depth']} slack {d['slack']} fanout {d['fanout']} w {d['w']:.6g} R {I.R} V {len(I.V)} "
              f"lines {len(I.lines)} edges {len(I.edge_line)} tri {r2['ntri']} cliques {r2['ncliques']}/{r123['ncliques']} "
              f"listed {listed} trunc {','.join(trunc) or '-'} M1 {fmt(r1)} M2 {fmt(r2)} M13 {fmt(r13)} M123 {fmt(r123)} "
              f"cut {int(cut(r1))}{int(cut(r2))}{int(cut(r13))}{int(cut(r123))} lists {ltimes.get(i, 0):.2f}s lp {time.time() - t0:.2f}s",
              flush=True)


if __name__ == '__main__':
    main()
