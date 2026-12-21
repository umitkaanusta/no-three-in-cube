"""SAMPLING / PILOT (agenda item 9): lazy realisability cuts on window 0123.

Model: for every yz site choose an admissible projected pair (D,E), where
D = a+b+c and E = b+c+d for occupancies (a,b,c,d) of planes 0..3 with
a+b+c+d <= 2. Constraints: sum D = s0+s1+s2, sum E = s1+s2+s3, row and
column sums of D and E <= 6 (two per plane), every 3x3 submatrix of D and
of E <= C (boxes with x levels 012 and 123).

Oracle: check_join.search (all-slope lines within the window). An
infeasible proposal is trimmed greedily to an irreducible core of sites,
and the cut "not all these sites take these pairs" is added at every
translate inside the grid and under the window symmetries (y->6-y,
z->6-z, y<->z, and x->3-x, which swaps D and E). This is valid because
the core's infeasibility uses only lines through chosen points at its own
sites, and translation and those symmetries map such lines to lines.

Usage: python3 -m a7.lazy_join s0 s1 s2 s3 C [maxiter] [seconds]
"""
import sys, time
from itertools import product
from ortools.sat.python import cp_model
from a7.check_join import choices, search

L = (0, 1, 2, 3)
PATS = [p for p in product(range(2), repeat=4) if sum(p) <= 2]
PAIRS = sorted({(p[0] + p[1] + p[2], p[1] + p[2] + p[3]) for p in PATS})
SITES = [(y, z) for y in range(7) for z in range(7)]


def fits(items):
    return search(sorted([choices(L, y, z, d, e) for y, z, d, e in items], key=len))


def core(items):
    items = [t for t in items if t[2] or t[3]]
    assert not fits(items)
    for e in items[:]:
        trial = [t for t in items if t != e]
        if not fits(trial):
            items = trial
    return items


def images(cr):
    out = set()
    for sy, sz, tr, sw in product((1, -1), (1, -1), (0, 1), (0, 1)):
        base = []
        for y, z, d, e in cr:
            yy, zz = (y if sy > 0 else 6 - y), (z if sz > 0 else 6 - z)
            if tr:
                yy, zz = zz, yy
            base.append((yy, zz, e, d) if sw else (yy, zz, d, e))
        ys = [t[0] for t in base]; zs = [t[1] for t in base]
        for dy in range(-min(ys), 7 - max(ys)):
            for dz in range(-min(zs), 7 - max(zs)):
                out.add(tuple(sorted((y + dy, z + dz, d, e) for y, z, d, e in base)))
    return out


def main():
    s = list(map(int, sys.argv[1:5])); C = int(sys.argv[5])
    maxit = int(sys.argv[6]) if len(sys.argv) > 6 else 10000
    budget = float(sys.argv[7]) if len(sys.argv) > 7 else 7200
    m = cp_model.CpModel()
    x = {(q, k): m.NewBoolVar('') for q in SITES for k in range(len(PAIRS))}
    for q in SITES:
        m.AddExactlyOne(x[q, k] for k in range(len(PAIRS)))
    D = {q: sum(PAIRS[k][0] * x[q, k] for k in range(len(PAIRS))) for q in SITES}
    E = {q: sum(PAIRS[k][1] * x[q, k] for k in range(len(PAIRS))) for q in SITES}
    m.Add(sum(D.values()) == s[0] + s[1] + s[2])
    m.Add(sum(E.values()) == s[1] + s[2] + s[3])
    for M in (D, E):
        for i in range(7):
            m.Add(sum(M[i, j] for j in range(7)) <= 6)
            m.Add(sum(M[j, i] for j in range(7)) <= 6)
        if C < 99:
            from itertools import combinations
            for R in combinations(range(7), 3):
                for K in combinations(range(7), 3):
                    m.Add(sum(M[i, j] for i in R for j in K) <= C)
    # control: projections of legal windows of the saved 74 must never be cut
    from verify import load
    _, w = load('witnesses/n7_74_c05_ord2_ls.txt')
    ctrl = []
    for lev in [(0, 1, 2, 3), (1, 2, 3, 4), (2, 3, 4, 5), (3, 4, 5, 6), (6, 5, 4, 3), (5, 4, 3, 2), (4, 3, 2, 1), (3, 2, 1, 0)]:
        mp = {}
        for (px, py, pz) in w:
            if px in lev:
                i = lev.index(px); d, e = mp.get((py, pz), (0, 0))
                mp[py, pz] = (d + (i < 3), e + (i > 0))
        ctrl.append({(py, pz, d, e) for (py, pz), (d, e) in mp.items()})
    for c in ctrl:
        assert fits(sorted(c)), 'control window should be realisable'
    seen = set(); t0 = time.time(); cuts = 0; sizes = []
    for it in range(maxit):
        solver = cp_model.CpSolver(); solver.parameters.num_workers = 3
        solver.parameters.max_time_in_seconds = 600
        st = solver.Solve(m)
        if st == cp_model.INFEASIBLE:
            print(f'INFEASIBLE after {it} proposals, {cuts} cut images, {time.time()-t0:.1f}s', flush=True); return
        if st not in (cp_model.OPTIMAL, cp_model.FEASIBLE):
            print('solver status', solver.StatusName(st), flush=True); return
        prop = [(y, z) + PAIRS[k] for (y, z) in SITES for k in range(len(PAIRS)) if solver.Value(x[(y, z), k])]
        items = [t for t in prop if t[2] or t[3]]
        if fits(items):
            print(f'REALISABLE proposal after {it} proposals, {cuts} cut images, {time.time()-t0:.1f}s', flush=True)
            print('  D', [[t[2] for t in prop[r*7:r*7+7]] for r in range(7)])
            print('  E', [[t[3] for t in prop[r*7:r*7+7]] for r in range(7)])
            return
        cr = core(items); sizes.append(len(cr))
        new = 0
        for img in images(cr):
            if img in seen: continue
            seen.add(img); new += 1
            assert not any(set(img) <= c for c in ctrl), 'cut kills a legal 74 window'
            m.AddBoolOr([x[(y, z), PAIRS.index((d, e))].Not() for y, z, d, e in img])
        cuts += new
        if it % 10 == 0 or it < 10:
            print(f'it {it} core {len(cr)} {cr} +{new} images (total {cuts}) t={time.time()-t0:.1f}s', flush=True)
        if time.time() - t0 > budget:
            print(f'TIMEOUT after {it+1} proposals, {cuts} cut images; core sizes {sorted(set(sizes))}', flush=True); return
    print(f'MAXITER {maxit}, {cuts} cut images', flush=True)


if __name__ == '__main__':
    main()
