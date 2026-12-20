"""Faster certifier for special_cert: same systems, same exact check, cheaper LP.

special_cert rebuilds a GLOP model (about 1250 rows) for every LP; that Python
model building is ~95% of its cost. Here one GLOP model per process is kept as a
template: the 1241 rows that every system starts with (windows, row/column sums,
the two `need` rows) are built once, and only right-hand sides and variable bounds
change. The remaining rows (couplings, site indicators) go into reusable slots whose
coefficients are rewritten.

Soundness does not depend on the template. The LP only proposes multipliers y,
indexed by row; the exact Fraction check in check() is done against the canonical
(A, b, lo, hi) built by special_cert.system / system_slack. A template mistake can
only cost completeness (a missed certificate), never give a wrong one.

Usage: python3 -m a7.special_fastcert survivors.txt [COUPLINGS] [workers]
COUPLINGS as in special_cert ('none', 'p0,p1,m:c0,c1;...', or a .json file).
"""
import sys
from collections import Counter
from fractions import Fraction as Fr
from functools import partial
from multiprocessing import Pool
from time import monotonic
from ortools.linear_solver import pywraplp
import a7.special_cert as sc

FIXED = len(sc.W) + 14 + 2
INF = float('inf')

class Template:
    def __init__(self):
        s = self.s = pywraplp.Solver.CreateSolver('GLOP')
        self.keys = list(sc.CELLS) + [('o',) + c for c in sc.CELLS]
        self.x = {k: s.NumVar(0, 0, '') for k in self.keys}
        self.t = s.NumVar(0, INF, '')
        self.rows = []
        A, _, _, _ = sc.system([[0] * 7 for _ in range(7)], [[0] * 7 for _ in range(7)],
                               [[0] * 7 for _ in range(7)], [[0] * 7 for _ in range(7)],
                               [[0] * 7 for _ in range(7)], 0, 'spec', False)
        self.fixed = A[:FIXED]
        for row in self.fixed:
            c = s.Constraint(-INF, 0)
            for k, a in row.items(): c.SetCoefficient(self.x[k], a)
            c.SetCoefficient(self.t, -1)
            self.rows.append(c)
        self.slots = []
        s.Minimize(self.t)

    def slot(self, i):
        while len(self.slots) <= i:
            self.slots.append(self.s.Constraint(-INF, INF))
        return self.slots[i]

    def solve(self, A, b, lo, hi):
        for k, v in self.x.items():
            if k in lo: v.SetBounds(lo[k], hi[k])
            else: v.SetBounds(0, 0)
        for c, bb in zip(self.rows, b): c.SetBounds(-INF, bb)
        used = len(A) - FIXED
        for i in range(max(used, len(self.slots))):
            c = self.slot(i)
            c.Clear()
            if i < used:
                for k, a in A[FIXED + i].items(): c.SetCoefficient(self.x[k], a)
                c.SetCoefficient(self.t, -1)
                c.SetBounds(-INF, b[FIXED + i])
            else:
                c.SetBounds(-INF, INF)
        ok = self.s.Solve() == pywraplp.Solver.OPTIMAL
        if not ok: return False, 0, None, None   # reading values would log per row
        cons = self.rows + self.slots[:used]
        return (ok, self.t.solution_value(), [c.dual_value() for c in cons],
                {k: self.x[k].solution_value() for k in lo})

TPL = None

class Generic:
    """Any system: model built once with the low-level API, reused across the
    branch-and-bound nodes of one system (only variable bounds change there)."""
    def __init__(self, A, b, lo):
        s = self.s = pywraplp.Solver.CreateSolver('GLOP')
        self.A = A
        self.x = {k: s.NumVar(0, 0, '') for k in lo}
        self.t = s.NumVar(0, INF, '')
        self.rows = []
        for row, bb in zip(A, b):
            c = s.Constraint(-INF, bb)
            for k, a in row.items(): c.SetCoefficient(self.x[k], a)
            c.SetCoefficient(self.t, -1)
            self.rows.append(c)
        s.Minimize(self.t)

    def solve(self, A, b, lo, hi):
        for k, v in self.x.items(): v.SetBounds(lo[k], hi[k])
        ok = self.s.Solve() == pywraplp.Solver.OPTIMAL
        if not ok: return False, 0, None, None
        return (ok, self.t.solution_value(), [c.dual_value() for c in self.rows],
                {k: v.solution_value() for k, v in self.x.items()})

GEN = None
STATS = Counter()

def standard(A):
    f = TPL.fixed
    return len(A) >= FIXED and A[0] == f[0] and A[FIXED - 3] == f[FIXED - 3] and A[FIXED - 1] == f[FIXED - 1]

def check(A, b, lo, hi, y):
    """Exact Farkas test: y >= 0 rational, min over the box of (yA)x > y.b."""
    v = {}
    rhs = Fr(0)
    for k, yk in y.items():
        rhs += yk * b[k]
        for c, a in A[k].items(): v[c] = v.get(c, 0) + yk * a
    lhs = sum(min(vc * lo[c], vc * hi[c]) for c, vc in v.items())
    return lhs > rhs

def certify(A, b, lo, hi):
    global TPL
    if any(lo[c] > hi[c] for c in lo): return 'cert'
    global GEN
    if TPL is None: TPL = Template()
    if standard(A) and all(k in TPL.x for k in lo):
        ok, t, duals, point = TPL.solve(A, b, lo, hi)
    else:
        if GEN is None or GEN.A is not A: GEN = Generic(A, b, lo)
        ok, t, duals, point = GEN.solve(A, b, lo, hi)
    if not ok:   # warm re-solve failed: retry on a fresh model
        STATS['retry'] += 1
        GEN = Generic(A, b, lo)
        ok, t, duals, point = GEN.solve(A, b, lo, hi)
        if not ok:
            STATS['fail'] += 1
            return {k: lo[k] for k in lo}   # no certificate from this node
    if t < 1e-7: return point
    y = {}
    for k, d in enumerate(duals):
        if d < -1e-12:
            y[k] = Fr(-d).limit_denominator(10**6)
    return 'cert' if check(A, b, lo, hi, y) else point

def install():
    sc.certify = certify    # refute() and job() look certify up as a module global

def parse(spec):
    COUPLE = {}
    if spec.endswith('.json'):
        import json
        COUPLE = {tuple(map(int, k.split(','))): [tuple(t) for t in v] for k, v in json.load(open(spec)).items()}
    elif spec != 'none':
        for item in spec.split(';'):
            k, v = item.split(':')
            COUPLE[tuple(map(int, k.split(',')))] = tuple(map(int, v.split(',')))
    return COUPLE

if __name__ == '__main__':
    start = monotonic()
    rows = [tuple(map(int, l.split())) for l in open(sys.argv[1])]
    COUPLE = parse(sys.argv[2] if len(sys.argv) > 2 else '12,12,7:3,3')
    workers = int(sys.argv[3]) if len(sys.argv) > 3 else 12
    c = Counter(); nodes = Counter(); left = 0
    with Pool(workers, initializer=install) as pool:
        for row, how, n in pool.imap_unordered(partial(sc.job, couplings=COUPLE), rows, chunksize=200):
            c[row[2], how] += 1; nodes[how] += n
            if how is None: left += 1; print('UNREFUTED', *row, flush=True)
    print('certified (m, stage):', sorted(c.items(), key=str))
    print('nodes by stage:', dict(nodes))
    print('unrefuted', left, 'pairs', len(rows), 'seconds %.1f' % (monotonic() - start))
