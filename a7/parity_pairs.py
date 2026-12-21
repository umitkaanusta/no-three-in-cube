"""Agenda item 13 (sampling for the dead/alive verdict): maximum legal subsets of
unions of two parity classes in the 7-grid, then the LP max sum x_C subject to
x_A + x_B <= b_AB, x_A <= b_A. Uses best found solutions (lower bounds on the
true maxima); if the LP still reaches 75 the decomposition cannot exclude 75.
Usage: python3 -m a7.parity_pairs [seconds]"""
import sys
from itertools import product, combinations
from ortools.sat.python import cp_model
from ortools.linear_solver import pywraplp
from model import grid_lines
T = float(sys.argv[1]) if len(sys.argv) > 1 else 120
CL = list(product((0, 1), repeat=3))
cls = lambda p: tuple(c % 2 for c in p)
LINES = grid_lines(7)
def best(classes):
    cells = [p for p in product(range(7), repeat=3) if cls(p) in classes]
    m = cp_model.CpModel(); v = {p: m.NewBoolVar('') for p in cells}
    for L in LINES:
        q = [p for p in L if p in v]
        if len(q) >= 3: m.Add(sum(v[p] for p in q) <= 2)
    m.Maximize(sum(v.values()))
    s = cp_model.CpSolver(); s.parameters.max_time_in_seconds = T; s.parameters.num_workers = 8
    st = s.Solve(m)
    return len(cells), int(s.ObjectiveValue()), int(s.BestObjectiveBound()), s.StatusName(st)
def key(cs):  # canonical under coordinate permutations
    from itertools import permutations
    return min(tuple(sorted(tuple(c[i] for i in pm) for c in cs)) for pm in permutations(range(3)))
memo = {}
b = {}
for cs in [(c,) for c in CL] + list(combinations(CL, 2)):
    k = key(cs)
    if k not in memo:
        memo[k] = best(set(cs)); print(k, 'cells %d found %d bound %d %s' % memo[k], flush=True)
    b[cs] = memo[k]
for idx, name in ((1, 'found (lower bounds)'), (2, 'proven upper bounds')):
    lp = pywraplp.Solver.CreateSolver('GLOP'); x = {c: lp.NumVar(0, lp.infinity(), '') for c in CL}
    for cs, r in b.items():
        lp.Add(sum(x[c] for c in cs) <= r[idx])
    lp.Maximize(sum(x.values())); lp.Solve()
    print('LP max with', name, ':', round(lp.Objective().Value(), 3), {c: round(x[c].solution_value(), 2) for c in CL})
