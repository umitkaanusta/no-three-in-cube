"""Exactly six qualifying triples on an axis (box ceiling nine): classify and budget.

1. All 6-sets of the 35 level triples meeting each of the 30 labelled Fano systems,
   up to S7 (1890 labelled sets, 6 orbits).
2. For each family run the edge model (CP-SAT) over labelled size profiles: degrees,
   caps Q on the 29 bad triples, E >= 26, and levels common to all good triples >= 11.
3. For the surviving families (A plus one triple) write special-pair tables (|F|,|G|,m)
   -> slack, with m <= 11, and list the attainable crossing counts (c0,c1) at E = 26.

Usage: python3 -m a7.special_six OUTDIR
"""
import sys
from itertools import combinations, permutations, product
from pathlib import Path
from time import monotonic
from ortools.sat.python import cp_model
from a7.box_pair_budget import caps

Q = caps()
T = list(combinations(range(7), 3)); TI = {t: i for i, t in enumerate(T)}
P = list(permutations(range(7)))
BASE = [(0, 1, 4), (0, 2, 5), (0, 3, 6), (1, 2, 3), (1, 5, 6), (2, 4, 6), (3, 4, 5)]

def img(p, t): return tuple(sorted(p[x] for x in t))

def families():
    fano = {frozenset(img(p, t) for t in BASE) for p in P}
    assert len(fano) == 30
    fm = [sum(1 << TI[t] for t in f) for f in fano]
    perm = [[TI[img(p, t)] for t in T] for p in P]
    reps = {}; n = 0
    for c in combinations(range(35), 6):
        s = sum(1 << i for i in c)
        if all(s & f for f in fm):
            n += 1
            k = min(sum(1 << q[i] for i in c) for q in perm)
            reps.setdefault(k, [T[i] for i in c])
    return n, list(reps.values())

def model(p, bad, m=None):
    md = cp_model.CpModel()
    e = {ij: md.NewIntVar(0, 14, '') for ij in combinations(range(7), 2)}
    for i in range(7): md.Add(sum(v for ij, v in e.items() if i in ij) <= p[i])
    for t in bad: md.Add(sum(e[ij] for ij in combinations(t, 2)) <= Q[sum(p[i] for i in t)])
    if m is not None: md.Add(e[0, 1] == m)
    return md, e

def solve(md):
    s = cp_model.CpSolver(); s.parameters.num_workers = 1
    st = s.Solve(md)
    return s if st in (cp_model.OPTIMAL, cp_model.FEASIBLE) else None

def profiles(good):
    bad = [t for t in T if t not in good]
    common = set(range(7))
    for t in good: common &= set(t)
    for p in product(range(15), repeat=7):
        if sum(p) != 75 or any(p[i] < 11 for i in common): continue
        if any(sum(p[i] for i in t) not in Q for t in bad): continue
        yield p, bad

def max_edges(p, bad, m=None):
    md, e = model(p, bad, m); md.Maximize(sum(e.values()))
    s = solve(md)
    return round(s.ObjectiveValue()) if s else -1

def special_pair(good):
    """Put the pair of levels shared by five good triples at 0,1."""
    from collections import Counter
    c = Counter(ij for t in good for ij in combinations(t, 2))
    (a, b), k = c.most_common(1)[0]
    if k < 5: return None
    rest = [x for x in range(7) if x not in (a, b)]
    p = {a: 0, b: 1, **{x: i + 2 for i, x in enumerate(rest)}}
    return sorted(img([p[i] for i in range(7)], t) for t in good)

def table(good):
    tab = {}
    for p, bad in profiles(set(good)):
        for m in range(0, 12):
            v = max_edges(p, bad, m)
            if v >= 26: tab[p[0], p[1], m] = max(tab.get((p[0], p[1], m), -1), v - 26)
    return tab

def crossings(good, key):
    p0, p1, m = key; res = set()
    for p, bad in profiles(set(good)):
        if p[:2] != (p0, p1): continue
        md, e = model(p, bad, m)
        md.Add(sum(e.values()) >= 26)
        c0 = md.NewIntVar(0, 14, ''); c1 = md.NewIntVar(0, 14, ''); E = md.NewIntVar(0, 80, '')
        md.Add(c0 == sum(e[0, k] for k in range(2, 7))); md.Add(c1 == sum(e[1, k] for k in range(2, 7)))
        md.Add(E == sum(e.values()))
        while (s := solve(md)):
            v = (s.Value(c0), s.Value(c1), s.Value(E)); res.add(v)
            bs = [md.NewBoolVar('') for _ in v]
            for b, var, val in zip(bs, (c0, c1, E), v): md.Add(var != val).OnlyEnforceIf(b)
            md.AddBoolOr(bs)
    return sorted(res)

if __name__ == '__main__':
    start = monotonic(); out = Path(sys.argv[1]); out.mkdir(parents=True, exist_ok=True)
    n, fams = families()
    print('labelled hitting 6-sets', n, 'orbits', len(fams))
    for good in fams:
        t0 = monotonic(); gs = set(good)
        stab = [p for p in P if {img(p, t) for t in gs} == gs]
        seen = set(); live = 0; total = 0
        for p, bad in profiles(gs):
            key = min(tuple(p[s.index(i)] for i in range(7)) for s in stab)
            if key in seen: continue
            seen.add(key); total += 1
            if max_edges(p, bad) >= 26: live += 1
        print(good, 'profiles', total, 'with E>=26:', live, '%.1fs' % (monotonic() - t0), flush=True)
        if live:
            sp = special_pair(good)
            assert sp, 'surviving family without a five-fold pair'
            tab = table(sp)
            name = 'table_' + '_'.join(''.join(map(str, t)) for t in sp if t[:2] != (0, 1)) + '.in'
            small = {k: v for k, v in tab.items()}
            (out / name).write_text('%d\n' % len(small) + ''.join('%d %d %d %d\n' % (k + (v,)) for k, v in sorted(small.items())))
            zero = [k for k, v in sorted(tab.items()) if v == 0]
            print('   special pair form', sp, '-> ', name, 'min m', min(k[2] for k in tab))
            for k in zero: print('   slack-0 key', k, 'crossings (c0,c1,E):', crossings(sp, k), flush=True)
    print('seconds %.1f' % (monotonic() - start))
