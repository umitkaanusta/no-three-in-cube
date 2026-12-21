"""Static parent duals on depth-2 children (sampling only). Run: PYTHONPATH=. .venv/bin/python a7/global_static.py"""
import sys
from ortools.linear_solver import pywraplp
from model import grid_lines
from a7.global_lp import parse_snaps, parse_lists, Instance
lines = grid_lines(7)

def dual(I, caps):
    s = pywraplp.Solver.CreateSolver('GLOP')
    v = [s.NumVar(0, 1, '') for _ in I.V]
    cons = []
    for free, rhs in I.lines:
        cons.append((frozenset(I.V[j] for j in free), rhs, s.Add(sum(v[j] for j in free) <= rhs)))
    for P in I.planes:
        if P['cells'] and caps[P['axis']]:
            cons.append((frozenset(I.V[j] for j in P['cells']), P['cap'] - P['nfixed'], s.Add(sum(v[j] for j in P['cells']) <= P['cap'] - P['nfixed'])))
    for C in I.triangles():
        cons.append((frozenset(I.V[j] for j in C), 1, s.Add(sum(v[j] for j in C) <= 1)))
    s.Maximize(sum(v)); assert s.Solve() == 0
    ub = {I.V[j]: max(0.0, x.reduced_cost()) for j, x in enumerate(v)}
    return s.Objective().Value(), [(c, r, k.dual_value()) for c, r, k in cons if k.dual_value() > 1e-9], ub

tot = {}
for seed in (89, 97, 101):
    for j in (0, 1):
        f = f'build/a7/global/s{seed}-{j}'
        D = parse_snaps(f + '.snap'); L, _ = parse_lists(f + '.lists')
        cut = {}
        for t in open(f'build/a7/global/lp{seed}-{j}.log'):
            a = t.split(); a = dict(zip(a[::2], a[1::2])); cut[int(a['NODE'])] = a['cut']
        cache = {}
        for i, d in D.items():
            if d['depth'] != 2 or d['parent'] not in D or D[d['parent']]['depth'] != 1:
                continue
            p = d['parent']
            if p not in cache:
                Ip = Instance(7, D[p], L[p], lines)
                cache[p] = (Ip, {name: dual(Ip, caps) for name, caps in [('lines', (0, 0, 0)), ('nox', (0, 1, 1)), ('all', (1, 1, 1))]})
            Ip, duals = cache[p]
            Ic = Instance(7, d, L[i], lines)
            new = Ic.S - Ip.S
            assert Ip.S <= Ic.S and new <= set(Ip.V)
            row = [cut[i][1]]
            for name in ('lines', 'nox', 'all'):
                opt, ys, ub = duals[name]
                b = opt - sum(y * len(c & new) for c, r, y in ys) - sum(ub[q] for q in new)
                row.append('1' if b < Ic.R - 1e-6 else '0')
            key = ''.join(row)
            tot[key] = tot.get(key, 0) + 1
print('resolvedM2 lines nox all -> count', sorted(tot.items()))
