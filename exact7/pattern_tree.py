"""Do count patterns shorten proof trees? Proves a(N) < TARGET by splitting; a case closes when the linear program with all line
capacities and the choices so far has maximum below TARGET. Floating point; the tree sizes are for comparison only.
usage: pattern_tree.py N TARGET MODE exact|SECONDS SEED
Environment: TRY = candidate splits tested per node (16), TRACE=1 prints the bound along unfinished descents.
MODE cells: split on "cell x is used or not".  MODE counts: may also split on "region R holds at most k / at least k+1",
R a line, a piece of an axis line, or a layer. Both modes test the same number of candidate splits at every node."""
import os, random, sys, time
from itertools import product
from math import floor, gcd, log10
from ortools.linear_solver import pywraplp
n, target, mode, how = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3], sys.argv[4]
rng = random.Random(int(sys.argv[5]) if len(sys.argv) > 5 else 1); TRY = int(os.environ.get('TRY', 16))
C = list(product(range(n), repeat=3)); ID = {c: i for i, c in enumerate(C)}
regions = {}                                                    # frozenset of cells -> capacity
for i, a in enumerate(C):
    for d in product(range(1 - n, n), repeat=3):
        if d <= (0, 0, 0) or gcd(*map(abs, d)) != 1 or tuple(x - y for x, y in zip(a, d)) in ID: continue
        l, q = [], a
        while q in ID: l.append(ID[q]); q = tuple(x + y for x, y in zip(q, d))
        if len(l) > 2: regions[frozenset(l)] = 2
lines = set(regions)
if mode == 'counts':
    for l in lines:
        if len(l) == n and sum(len({C[i][k] for i in l}) > 1 for k in range(3)) == 1:
            s = sorted(l)
            for u in range(n):
                for v in range(u + 2, n + 1): regions.setdefault(frozenset(s[u:v]), 2)
    for k in range(3):
        for h in range(n): regions[frozenset(i for i, c in enumerate(C) if c[k] == h)] = 2 * n
s = pywraplp.Solver.CreateSolver('GLOP')
var = [s.NumVar(0, 1, '') for _ in C]; size = [1] * len(C)
for r, cap in regions.items():
    y = s.NumVar(0, cap, ''); s.Add(y == sum(var[i] for i in r)); var.append(y); size.append(len(r))
s.Maximize(sum(var[:len(C)])); solves = 0


def value():
    global solves; solves += 1
    r = s.Solve()
    return s.Objective().Value() if r == pywraplp.Solver.OPTIMAL else -1.0


def choose():
    """None if closed, else (variable, k): split into <= k and >= k+1. Strong branching on the most undecided candidates."""
    v0 = value()
    if v0 < target - 1e-6: return None
    val = [x.solution_value() for x in var]
    def pick(ids, m):
        ids = [i for i in ids if var[i].ub() - var[i].lb() > .5]
        ids.sort(key=lambda i: (abs(val[i] - floor(val[i] + 1e-9) - .5), rng.random())); return ids[:m]
    cells, more = range(len(C)), range(len(C), len(var))
    cand = pick(cells, TRY) if mode == 'cells' else pick(cells, TRY // 2) + pick(more, TRY // 2)
    best = None
    for i in cand:
        lo, hi = var[i].lb(), var[i].ub(); k = min(max(floor(val[i] + 1e-9), lo), hi - 1); drop = []
        var[i].SetBounds(lo, k); drop.append(v0 - value()); var[i].SetBounds(k + 1, hi); drop.append(v0 - value()); var[i].SetBounds(lo, hi)
        need = v0 - target + 1e-6; a, b = (min(max(x, .02) / max(need, .02), 1) for x in drop)
        if best is None or a * b > best[0]: best = (a * b, i, k)
    assert best, 'undecided nothing: a legal set of the target size'
    return best[1:]


used = [0, 0]
if how == 'exact':
    def go():
        c = choose()
        if c is None: return 1
        i, k = c; used[i >= len(C)] += 1; lo, hi = var[i].lb(), var[i].ub()
        var[i].SetBounds(lo, k); t = go(); var[i].SetBounds(k + 1, hi); t += go(); var[i].SetBounds(lo, hi); return t
    t = time.time(); print(f'n={n} target {target} {mode}: {go()} cases, splits on cells {used[0]}, on counts {used[1]}, {time.time() - t:.0f}s', flush=True)
else:
    t = time.time(); D = []
    while time.time() - t < float(how):
        undo, d = [], 0; path = []
        while (c := choose()) is not None:
            i, k = c; used[i >= len(C)] += 1; lo, hi = var[i].lb(), var[i].ub(); undo.append((i, lo, hi)); d += 1
            if os.environ.get('TRACE'): path.append(round(value(), 1))
            var[i].SetBounds(*((lo, k) if rng.random() < .5 else (k + 1, hi)))
            if time.time() - t > 1.5 * float(how): break
        else: D.append(d)
        if path: print('  bound along the descent, every 5 steps:', path[::5], 'depth', d, 'closed' if D and c is None else 'UNFINISHED', flush=True)
        for i, lo, hi in reversed(undo): var[i].SetBounds(lo, hi)
    m = sum(2.0 ** d for d in D) / max(len(D), 1)
    print(f'n={n} target {target} {mode}: {len(D)} descents, mean cases 10^{log10(m) if D else -1:.1f}, depths {min(D, default=0)}..{max(D, default=0)}, '
          f'largest share {2.0 ** max(D, default=0) / max(m * len(D), 1):.2f}, splits on cells {used[0]}, on counts {used[1]}, {solves / (time.time() - t):.0f} LPs/s', flush=True)
