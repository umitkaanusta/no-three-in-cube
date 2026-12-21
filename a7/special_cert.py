"""Attack 2 on family A: aggregate tests for the five remaining planes, with exact
rational certificates.

For a special pair (H,F',G') let U=F+G and V=B2+...+B6. Valid constraints:
  0 <= V_ij <= 2-U_ij,  sum V = 75-|F|-|G|,  row and column sums of V <= 10,
  spec:   V[R] <= 5(9-U[R])                          (box {0,1,k} for each k)
  strong: V[R] <= Vmax(min(6,9-U[R]), 9-max(F[R],G[R]))  (adds boxes {0,i,j},{1,i,j},{i,j,k})
  coupled (only (12,12,7), where the edge model allows E=26 only): every site is
  occupied, and exactly (c0,c1)=(3,3) cells of F' and G' are shared with V
  (special_edge.attainable).

A rejection is certified by rational y >= 0 with min over the box of (yA)x > y.b,
checked in Fractions. If the LP point is fractional, branch on a cell; each leaf is
certified the same way. The solver only proposes multipliers.

Usage: python3 -m a7.special_cert survivors.txt [cpsat | COUPLINGS]
COUPLINGS defaults to family A's '12,12,7:3,3'. Each key p0,p1,m:c0,c1 must have
edge-model slack 0 (all sites occupied) and (c0,c1) as its only attainable crossing
counts for the family at hand. Use 'none' for no coupling. A .json file maps 'p0,p1,m' to a list of
[c0,c1,E] triples (all attainable crossing counts and edge totals at that key);
then every triple must be refuted with exactly E-26 empty sites (any slack).
"""
import sys
from collections import Counter
from fractions import Fraction as Fr
from itertools import combinations, product
from functools import partial
from multiprocessing import Pool
from time import monotonic
from ortools.linear_solver import pywraplp

T = list(combinations(range(7), 3))
W = [[(i, j) for i in r for j in c] for r in T for c in T]
CELLS = [(i, j) for i in range(7) for j in range(7)]

def vmax(a, f):
    best = 0
    for b in product(range(a + 1), repeat=5):
        if all(x + y <= f for x, y in combinations(b, 2)) and all(sum(t) <= 9 for t in combinations(b, 3)):
            best = max(best, sum(b))
    return best
VM = {(a, f): vmax(a, f) for a in range(7) for f in range(10)}

def mat(x): return [[(x >> (i * 7 + j)) & 1 for j in range(7)] for i in range(7)]

def unpack(row):
    p0, p1, m, h, fp, gp = row
    assert bin(h).count('1') == m and not (h & fp) and not (h & gp) and not (fp & gp)
    H, Fp, Gp = mat(h), mat(fp), mat(gp)
    F = [[H[i][j] | Fp[i][j] for j in range(7)] for i in range(7)]
    G = [[H[i][j] | Gp[i][j] for j in range(7)] for i in range(7)]
    U = [[F[i][j] + G[i][j] for j in range(7)] for i in range(7)]
    assert sum(map(sum, F)) == p0 and sum(map(sum, G)) == p1
    assert all(sum(r) <= 2 for r in F + G) and all(sum(F[i][j] for i in range(7)) <= 2 and sum(G[i][j] for i in range(7)) <= 2 for j in range(7))
    assert all(sum(U[i][j] for i, j in R) <= 9 for R in W)
    return U, F, G, Fp, Gp

def caps(U, F, G, mode):
    out = []
    for R in W:
        u = sum(U[i][j] for i, j in R); c = 5 * (9 - u)
        if mode != 'spec':
            f = sum(F[i][j] for i, j in R); g = sum(G[i][j] for i, j in R)
            c = min(c, VM[min(6, 9 - u), 9 - max(f, g)])
        out.append(c)
    return out

def system(U, F, G, Fp, Gp, need, mode, coupled, cc=(3, 3)):
    A, b = [], []
    for k, c in enumerate(caps(U, F, G, mode)): A.append({x: 1 for x in W[k]}); b.append(c)
    for i in range(7):
        A.append({(i, j): 1 for j in range(7)}); b.append(10)
        A.append({(j, i): 1 for j in range(7)}); b.append(10)
    A.append({c: 1 for c in CELLS}); b.append(need)
    A.append({c: -1 for c in CELLS}); b.append(-need)
    lo = {c: 0 for c in CELLS}; hi = {c: 2 - U[c[0]][c[1]] for c in CELLS}
    if coupled:
        for c in CELLS:
            if U[c[0]][c[1]] == 0: lo[c] = 1
        for P, k in ((Fp, cc[0]), (Gp, cc[1])):
            s = {c: 1 for c in CELLS if P[c[0]][c[1]]}
            A.append(s); b.append(k); A.append({c: -1 for c in s}); b.append(-k)
    return A, b, lo, hi

def certify(A, b, lo, hi):
    """'cert' if an exact Farkas certificate was found, else the LP point.
    The variables are the keys of lo (cells, or cells plus site indicators)."""
    VARS = list(lo)
    if any(lo[c] > hi[c] for c in VARS): return 'cert'
    s = pywraplp.Solver.CreateSolver('GLOP')
    x = {c: s.NumVar(lo[c], hi[c], '') for c in VARS}; t = s.NumVar(0, s.infinity(), '')
    cons = [s.Add(sum(v * x[c] for c, v in row.items()) - t <= bb) for row, bb in zip(A, b)]
    s.Minimize(t); s.Solve()
    point = {c: x[c].solution_value() for c in VARS}
    if t.solution_value() < 1e-7: return point
    y = [max(Fr(0), Fr(-k.dual_value()).limit_denominator(10**6)) for k in cons]
    v = {c: Fr(0) for c in VARS}
    for yk, row in zip(y, A):
        if yk:
            for c, a in row.items(): v[c] += yk * a
    lhs = sum(min(v[c] * lo[c], v[c] * hi[c]) for c in VARS)
    return 'cert' if lhs > sum(yk * bb for yk, bb in zip(y, b)) else point

def refute(A, b, lo, hi, nodes, cap=20000, mostfrac=False):
    """True if certified infeasible by exact branch and bound; None if capped/feasible."""
    nodes[0] += 1
    if nodes[0] > cap: return None
    VARS = list(lo)
    r = certify(A, b, lo, hi)
    if r == 'cert': return True
    frac = [c for c in VARS if abs(r[c] - round(r[c])) > 1e-6]
    if not frac:
        xv = {c: round(r[c]) for c in VARS}
        if all(sum(a * xv[c] for c, a in row.items()) <= bb for row, bb in zip(A, b)): return None
        frac = [c for c in VARS if lo[c] < hi[c]]
    if mostfrac:   # prefer 0/1 indicators, then the most fractional value
        c = min(frac, key=lambda c: (hi[c] - lo[c] > 1, -min(r[c] % 1, 1 - r[c] % 1)))
    else:
        c = frac[0]
    f = max(lo[c], int(r[c] // 1))
    h2 = dict(hi); h2[c] = f
    if not refute(A, b, lo, h2, nodes, cap, mostfrac): return None
    l2 = dict(lo); l2[c] = f + 1
    return refute(A, b, l2, hi, nodes, cap, mostfrac)

def system_slack(U, F, G, Fp, Gp, need, c0, c1, E):
    """Strong system plus: exactly E-26 empty sites (site indicators o on U-empty
    cells, o <= V <= 2o), and exactly c0, c1 cells of F', G' shared with V."""
    A, b, lo, hi = system(U, F, G, Fp, Gp, need, 'strong', False)
    zero = [c for c in CELLS if U[c[0]][c[1]] == 0]
    for c in zero:
        o = ('o',) + c; lo[o] = 0; hi[o] = 1
        A.append({o: 1, c: -1}); b.append(0)          # o <= V
        A.append({c: 1, o: -2}); b.append(0)          # V <= 2o
    occ = len(zero) - (E - 26)
    A.append({('o',) + c: 1 for c in zero}); b.append(occ)
    A.append({('o',) + c: -1 for c in zero}); b.append(-occ)
    for P, k in ((Fp, c0), (Gp, c1)):
        sh = {c: 1 for c in CELLS if P[c[0]][c[1]]}
        A.append(sh); b.append(k); A.append({c: -1 for c in sh}); b.append(-k)
    return A, b, lo, hi

def job(row, couplings={(12, 12, 7): (3, 3)}):
    U, F, G, Fp, Gp = unpack(row)
    p0, p1, m = row[:3]
    stages = [('spec', False), ('strong', False)]
    cc = couplings.get((p0, p1, m))
    if cc and isinstance(cc[0], int): stages.append(('strong', True))
    elif cc:   # list of (c0, c1, E): every attainable triple must be refuted
        stages = stages + [('slack', None)]
    for mode, coupled in stages:
        if mode == 'slack':
            nodes = [0]
            if all(refute(*system_slack(U, F, G, Fp, Gp, 75 - p0 - p1, *t), nodes) for t in cc):
                return row, 'strong+slack-coupled', nodes[0]
            continue
        nodes = [0]
        if refute(*system(U, F, G, Fp, Gp, 75 - p0 - p1, mode, coupled, cc), nodes):
            return row, mode + ('+coupled' if coupled else ''), nodes[0]
    return row, None, 0

def cpsat(row):
    """Solver-only rejection rates (not used as proof)."""
    from ortools.sat.python import cp_model
    U, F, G, Fp, Gp = unpack(row); p0, p1, m = row[:3]
    res = []
    for mode in ('spec', 'strong'):
        md = cp_model.CpModel()
        V = {c: md.NewIntVar(0, 2 - U[c[0]][c[1]], '') for c in CELLS}
        md.Add(sum(V.values()) == 75 - p0 - p1)
        for k, cap in enumerate(caps(U, F, G, mode)): md.Add(sum(V[c] for c in W[k]) <= cap)
        for i in range(7):
            md.Add(sum(V[i, j] for j in range(7)) <= 10); md.Add(sum(V[j, i] for j in range(7)) <= 10)
        s = cp_model.CpSolver(); s.parameters.num_workers = 1
        res.append(s.Solve(md) != cp_model.INFEASIBLE)
    return row, tuple(res)

if __name__ == '__main__':
    start = monotonic()
    rows = [tuple(map(int, l.split())) for l in open(sys.argv[1])]
    spec = sys.argv[2] if len(sys.argv) > 2 else '12,12,7:3,3'
    COUPLE = {}
    if spec.endswith('.json'):
        import json
        COUPLE = {tuple(map(int, k.split(','))): [tuple(t) for t in v] for k, v in json.load(open(spec)).items()}
    elif spec not in ('none', 'cpsat'):
        for item in spec.split(';'):
            k, v = item.split(':')
            COUPLE[tuple(map(int, k.split(',')))] = tuple(map(int, v.split(',')))
    with Pool(12) as pool:
        if len(sys.argv) > 2 and sys.argv[2] == 'cpsat':
            c = Counter()
            for row, res in pool.imap_unordered(cpsat, rows, chunksize=100): c[row[2], res] += 1
            print('cpsat (m, spec feasible, strong feasible):', sorted(c.items()))
        else:
            c = Counter(); nodes = Counter(); left = 0
            for row, how, n in pool.imap_unordered(partial(job, couplings=COUPLE), rows, chunksize=100):
                c[row[2], how] += 1; nodes[how] += n
                if how is None: left += 1; print('UNREFUTED', *row, flush=True)
            print('certified (m, stage):', sorted(c.items(), key=str))
            print('B&B nodes by stage:', dict(nodes))
            print('unrefuted', left)
    print('pairs', len(rows), 'seconds %.1f' % (monotonic() - start))
