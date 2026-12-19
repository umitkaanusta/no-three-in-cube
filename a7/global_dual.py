"""Dual study of the global LP at expensive nodes (sampling only).

Usage: PYTHONPATH=. .venv/bin/python a7/global_dual.py snaps lists [depth]

For each snapshot at the given depth (default 1), solve the M2 model of
global_lp.py (lines, all 21 plane caps, cross-witness cliques) and
report, relative to R = goal - |S|:
  full    the optimum; dual weight times RHS by constraint family
  -x/-y/-z  the optimum without that axis's plane caps
  lines   lines and cliques only, no plane caps
  frac    how many v lie strictly between 0.01 and 0.99
Line families by primitive direction: axis, face diagonal (two nonzero
components), space diagonal (three nonzero), split by step size.
"""
import sys
from collections import defaultdict
from ortools.linear_solver import pywraplp
from model import grid_lines
from a7.global_lp import parse_snaps, parse_lists, Instance, EPS


def family(L):
    d = tuple(b - a for a, b in zip(L[0], L[1]))
    nz = sum(x != 0 for x in d)
    big = max(map(abs, d))
    return ('axis', 'face', 'space')[nz - 1] + ('' if big == 1 else str(big))


def solve(I, cliques, use_caps, fam):
    s = pywraplp.Solver.CreateSolver('GLOP')
    v = [s.NumVar(0, 1, '') for _ in I.V]
    cons = []
    for (free, rhs), f in zip(I.lines, fam):
        cons.append((f, rhs, s.Add(sum(v[j] for j in free) <= rhs)))
    for P in I.planes:
        if P['cells'] and use_caps[P['axis']]:
            rhs = P['cap'] - P['nfixed']
            cons.append(('cap' + 'xyz'[P['axis']], rhs, s.Add(sum(v[j] for j in P['cells']) <= rhs)))
    for C in cliques:
        cons.append(('clique', 1, s.Add(sum(v[j] for j in C) <= 1)))
    s.Maximize(sum(v))
    assert s.Solve() == pywraplp.Solver.OPTIMAL
    by = defaultdict(float)
    for f, rhs, c in cons:
        by[f] += c.dual_value() * rhs
    # bound constraints v <= 1 show up as reduced costs
    ub = sum(max(0.0, x.reduced_cost()) for x in v)
    if ub > 1e-9:
        by['v<=1'] = ub
    vals = [x.solution_value() for x in v]
    return s.Objective().Value(), by, vals


def main():
    snaps, lists = sys.argv[1:3]
    depth = int(sys.argv[3]) if len(sys.argv) > 3 else 1
    D = parse_snaps(snaps)
    L, _ = parse_lists(lists)
    lines = grid_lines(7)
    totals = defaultdict(float)
    count = 0
    for i in sorted(L):
        d = D[i]
        if d['depth'] != depth:
            continue
        I = Instance(7, d, L[i], lines)
        # family of every kept residual line, matched by its free set
        keyfam = {}
        for Lg in lines:
            free = tuple(I.idx[p] for p in Lg if p in I.idx)
            keyfam[free] = family(Lg)
        fam = [keyfam[tuple(f)] for f, _ in I.lines]
        cl = set(I.triangles())
        full, by, vals = solve(I, cl, (1, 1, 1), fam)
        frac = sum(0.01 < x < 0.99 for x in vals)
        drop = [solve(I, cl, tuple(int(a != b) for b in range(3)), fam)[0] for a in range(3)]
        bare = solve(I, cl, (0, 0, 0), fam)[0]
        top = sorted(by.items(), key=lambda t: -t[1])
        print(f"NODE {i} slack {d['slack']} R {I.R} V {len(I.V)} full {full - I.R:+.2f} "
              f"-x {drop[0] - I.R:+.2f} -y {drop[1] - I.R:+.2f} -z {drop[2] - I.R:+.2f} lines {bare - I.R:+.2f} "
              f"frac {frac} dual " + ' '.join(f'{k}:{w:.1f}' for k, w in top if w > 0.05), flush=True)
        for k, w in by.items():
            totals[k] += w / full
        count += 1
    print('MEAN dual share', ' '.join(f'{k}:{w / count:.3f}' for k, w in sorted(totals.items(), key=lambda t: -t[1])))


if __name__ == '__main__':
    main()
