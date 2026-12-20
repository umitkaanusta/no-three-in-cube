"""SAMPLING ONLY (CP-SAT optimum, not a certificate): maximum Fano slab score
(test_box_recurrence weights) of a 3x7x7 slab at real x-levels, with axis caps,
every 3x3x3 box <= CEIL, and optionally no three collinear at any slope in the slab.
The score sums w[(h,q)] over the 7 rows y (h = points with that y, q = doubled z sites).
Usage: python3 -m a7.slab10_probe"""
import sys, itertools, time
from math import gcd
from ortools.sat.python import cp_model
from a7.test_box_recurrence import weights
from a7.test_box_many import types
W = dict(zip(types, weights))

def lines_in(cells):
    S = set(cells); out = set()
    for a, b in itertools.combinations(cells, 2):
        d = [b[i] - a[i] for i in range(3)]
        g = gcd(gcd(abs(d[0]), abs(d[1])), abs(d[2])); d = [x // g for x in d]
        L = []
        for t in range(-14, 15):
            p = tuple(a[i] + t * d[i] for i in range(3))
            if p in S: L.append(p)
        if len(L) >= 3: out.add(tuple(sorted(L)))
    return out

def solve(X, ceil, legal, tl=120):
    cells = [(x, y, z) for x in X for y in range(7) for z in range(7)]
    md = cp_model.CpModel(); v = {c: md.NewBoolVar('') for c in cells}
    for x in X:
        for y in range(7): md.Add(sum(v[x, y, z] for z in range(7)) <= 2)
        for z in range(7): md.Add(sum(v[x, y, z] for y in range(7)) <= 2)
    for y in range(7):
        for z in range(7): md.Add(sum(v[x, y, z] for x in X) <= 2)
    for R in itertools.combinations(range(7), 3):
        for C in itertools.combinations(range(7), 3):
            md.Add(sum(v[x, y, z] for x in X for y in R for z in C) <= ceil)
    if legal:
        for L in lines_in(cells):
            md.Add(sum(v[p] for p in L) <= 2)
    score = []
    for y in range(7):
        t = {k: md.NewBoolVar('') for k in types}; md.AddExactlyOne(t.values())
        dbl = []
        for z in range(7):
            d = md.NewBoolVar(''); s = sum(v[x, y, z] for x in X)
            md.Add(s == 2).OnlyEnforceIf(d); md.Add(s <= 1).OnlyEnforceIf(d.Not()); dbl.append(d)
        md.Add(sum(k[0] * b for k, b in t.items()) == sum(v[x, y, z] for x in X for z in range(7)))
        md.Add(sum(k[1] * b for k, b in t.items()) == sum(dbl))
        score.append(sum(W[k] * b for k, b in t.items()))
    md.Maximize(sum(score))
    s = cp_model.CpSolver(); s.parameters.num_workers = 8; s.parameters.max_time_in_seconds = tl
    st = s.Solve(md)
    return s.StatusName(st), round(s.ObjectiveValue()), round(s.BestObjectiveBound())

if __name__ == '__main__':
    for X in [(0, 1, 2), (0, 2, 4), (0, 3, 6), (0, 1, 3), (1, 3, 6)]:
        for ceil in (9, 10):
            for legal in (False, True):
                t = time.time(); r = solve(X, ceil, legal)
                print(X, 'ceil', ceil, 'legal' if legal else 'axis-only', r, '%.0fs' % (time.time() - t), flush=True)
