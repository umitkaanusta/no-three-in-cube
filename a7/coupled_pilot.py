"""SAMPLING ONLY (CP-SAT feasibility, not certificates). How much does real collinearity
inside a slab shrink weave's combined row+column histogram catalogues?
For each histogram in weave's catalogue at key (T,q) and each real level triple X, ask
whether some slab at levels X with: axis caps, every 3x3x3 box <= 9, no three collinear at
any slope inside the slab, total T, q doubled sites, realises that combined histogram
(7 row codes + 7 column codes, code = 10*sum + number of twos). The qualifying-overlap
condition of bad slabs is NOT imposed (so kills are conservative).
Usage: python3 -m a7.coupled_pilot T q X1X2X3 [X1X2X3 ...]"""
import sys, itertools
from collections import Counter
from multiprocessing import Pool
from ortools.sat.python import cp_model
from a7.slab10_probe import lines_in
import a7.weave as wv

def feasible(args):
    X, T, q, hist, tl = args
    cells = [(x, y, z) for x in X for y in range(7) for z in range(7)]
    md = cp_model.CpModel(); v = {c: md.NewBoolVar('') for c in cells}
    for x in X:
        for y in range(7): md.Add(sum(v[x, y, z] for z in range(7)) <= 2)
        for z in range(7): md.Add(sum(v[x, y, z] for y in range(7)) <= 2)
    M = {}; D = {}
    for y in range(7):
        for z in range(7):
            s = sum(v[x, y, z] for x in X); md.Add(s <= 2)
            m = md.NewIntVar(0, 2, ''); md.Add(m == s); M[y, z] = m
            d = md.NewBoolVar(''); md.Add(m == 2).OnlyEnforceIf(d); md.Add(m <= 1).OnlyEnforceIf(d.Not()); D[y, z] = d
    for R in itertools.combinations(range(7), 3):
        for C in itertools.combinations(range(7), 3):
            md.Add(sum(M[y, z] for y in R for z in C) <= 9)
    for L in lines_in(cells): md.Add(sum(v[p] for p in L) <= 2)
    md.Add(sum(M.values()) == T); md.Add(sum(D.values()) == q)
    codes = sorted(set(hist)); cnt = Counter(hist)
    ind = {c: [] for c in codes}
    for k in range(14):
        line = [(k, z) for z in range(7)] if k < 7 else [(y, k - 7) for y in range(7)]
        h = sum(M[c] for c in line); w = sum(D[c] for c in line)
        b = {c: md.NewBoolVar('') for c in codes}; md.AddExactlyOne(b.values())
        for c, bb in b.items():
            md.Add(h == c // 10).OnlyEnforceIf(bb); md.Add(w == c % 10).OnlyEnforceIf(bb); ind[c].append(bb)
    for c in codes: md.Add(sum(ind[c]) == cnt[c])
    s = cp_model.CpSolver(); s.parameters.num_workers = 1; s.parameters.max_time_in_seconds = tl
    return X, hist, s.StatusName(s.Solve(md))

if __name__ == '__main__':
    T, q = int(sys.argv[1]), int(sys.argv[2])
    Xs = [tuple(map(int, a)) for a in sys.argv[3:]]
    cat = wv.catalogue()[T, q]
    jobs = [(X, T, q, h, 60) for X in Xs for h in cat]
    res = Counter()
    with Pool(12) as p:
        for X, h, st in p.imap_unordered(feasible, jobs):
            res[X, st] += 1
    print('key', (T, q), 'histograms', len(cat))
    for X in Xs: print('  levels', X, {st: n for (x, st), n in res.items() if x == X})
