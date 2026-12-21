"""Edge-model limits for family A (good triples 01k), two independent computations.

For each A size profile and special multiplicity m = |F&G| = e01, find the largest
possible number E of doubled axis lines. E = 75 - (occupied yz sites), so E >= 26
and the number of EMPTY sites equals E - 26. Writes, for each (|F|,|G|,m) with
max E >= 26, the slack max E - 26.

  cp_table:   CP-SAT maximisation (21 integer edge counts).
  pure_table: solver-free enumeration of crossing vectors plus DFS on internal edges.

Usage: python3 -m a7.special_edge OUTDIR      (writes OUTDIR/table.in, OUTDIR/table2.in)
"""
import sys
from itertools import combinations, product
from pathlib import Path
from time import monotonic
from a7.box_pair_budget import caps, profiles
from a7.test_box_pair_budget import check_caps

Y = (2, 3, 4, 5, 6)
IN = list(combinations(Y, 2))

def cp_table(Q, ms=range(7, 15)):
    from ortools.sat.python import cp_model
    out = {}
    for p, lim in profiles(2, Q):
        for m in ms:
            md = cp_model.CpModel()
            e = {ij: md.NewIntVar(0, 14, '') for ij in combinations(range(7), 2)}
            for i in range(7): md.Add(sum(v for ij, v in e.items() if i in ij) <= p[i])
            for t, b in lim.items(): md.Add(sum(e[ij] for ij in combinations(t, 2)) <= b)
            md.Add(e[0, 1] == m); md.Maximize(sum(e.values()))
            s = cp_model.CpSolver(); s.parameters.num_workers = 1
            st = s.Solve(md)
            out[p, m] = round(s.ObjectiveValue()) if st == cp_model.OPTIMAL else -1
    return out

def inner_max(p, lim, x0, x1):
    """Max number of edges inside {2..6} given crossing edge counts x0, x1."""
    cap = {}
    for i, j in IN:
        cap[i, j] = min(lim[(0, i, j)] - x0[i] - x0[j], lim[(1, i, j)] - x1[i] - x1[j])
        if cap[i, j] < 0: return -1
    deg = {i: p[i] - x0[i] - x1[i] for i in Y}
    if min(deg.values()) < 0: return -1
    tri = list(combinations(Y, 3)); best = [-1]; val = {}
    def rec(k, cur):
        if k == len(IN):
            best[0] = max(best[0], cur); return
        if cur + sum(cap[e] for e in IN[k:]) <= best[0]: return
        i, j = IN[k]
        for v in range(cap[i, j], -1, -1):
            if v > deg[i] or v > deg[j]: continue
            val[i, j] = v; deg[i] -= v; deg[j] -= v
            if all(sum(val[e] for e in combinations(t, 2)) <= lim[t] for t in tri
                   if (i, j) in combinations(t, 2) and all(e in val for e in combinations(t, 2))):
                rec(k + 1, cur + v)
            deg[i] += v; deg[j] += v; del val[i, j]
    rec(0, 0)
    return best[0]

def crossings(p, lim, m):
    r0 = [range(min(lim[(0, min(k, l), max(k, l))] for l in Y if l != k) + 1) for k in Y]
    for a in product(*r0):
        if m + sum(a) > p[0]: continue
        for b in product(*r0):
            if m + sum(b) > p[1]: continue
            yield dict(zip(Y, a)), dict(zip(Y, b))

def pure_table(Q, ms=range(7, 15)):
    out = {}
    for p, lim in profiles(2, Q):
        for m in ms:
            best = -1
            for x0, x1 in crossings(p, lim, m):
                r = inner_max(p, lim, x0, x1)
                if r >= 0: best = max(best, m + sum(x0.values()) + sum(x1.values()) + r)
            out[p, m] = best
    return out

def attainable(Q, p0, p1, m, E):
    """All (c0, c1, r) with total exactly E, over profiles starting (p0, p1)."""
    res = {}
    for p, lim in profiles(2, Q):
        if p[:2] != (p0, p1): continue
        S = set()
        for x0, x1 in crossings(p, lim, m):
            r = inner_max(p, lim, x0, x1)
            c0, c1 = sum(x0.values()), sum(x1.values())
            if r >= 0 and m + c0 + c1 + r >= E: S.add((c0, c1, E - m - c0 - c1))
        res[p] = sorted(S)
    return res

def slack(table):
    out = {}
    for (p, m), v in table.items():
        if v >= 26:
            for k in ((p[0], p[1], m), (p[1], p[0], m)):
                out[k] = max(out.get(k, -1), v - 26)
    return out

def write(path, sl):
    Path(path).write_text('%d\n' % len(sl) + ''.join('%d %d %d %d\n' % (k + (v,)) for k, v in sorted(sl.items())))

if __name__ == '__main__':
    start = monotonic()
    Q = check_caps(); assert Q == caps()
    a = pure_table(Q); b = cp_table(Q)
    assert a == b, 'edge tables disagree'
    for p, lim in profiles(2, Q):
        print(p, [a[p, m] for m in range(7, 15)])
    dead = [p for p, _ in profiles(2, Q) if max(a[p, m] for m in range(7, 15)) < 26]
    print('profiles', len(list(profiles(2, Q))), 'without any m in 7..14 reaching 26:', len(dead))
    full = slack(a)
    small = {k: v for k, v in full.items() if k[2] <= 11}
    out = Path(sys.argv[1]); out.mkdir(parents=True, exist_ok=True)
    write(out / 'table.in', small)    # m <= 11 (|H| <= 11 by the 3x3 bound on H)
    write(out / 'table2.in', full)    # all m, for the independent enumerator
    print('allowed (p0,p1,m) with m<=11:', len(small), ' all m:', len(full))
    print('attainable (c0,c1,r) at (12,12,7), E=26:', attainable(Q, 12, 12, 7, 26))
    print('seconds %.1f' % (monotonic() - start))
