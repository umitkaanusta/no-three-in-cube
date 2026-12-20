"""Independent, solver-free checks for special_six.py.

1. Burnside: count Fano-hitting 6-sets of level triples and their S7 orbits from
   fixed points of one permutation per cycle type (no canonical forms).
2. Generic edge-model DFS (no CP-SAT): maximise the number of edges of a multigraph
   on 7 heights with degree <= size and internal edges of each bad triple <= Q.
   Every labelled profile of the four non-A families has maximum < 26.
3. For the two A+1 families recompute (|F|,|G|,m) -> slack for m = 0..14 and the
   crossing sets (c0,c1) at the slack-0 keys used as couplings; compare with the
   CP-SAT tables of special_six.py and write table2_*.in for check_special_pairs.

Usage: python3 -m a7.check_special_six OUTDIR
"""
import sys
from collections import Counter
from itertools import combinations, permutations, product
from math import factorial
from multiprocessing import Pool
from pathlib import Path
from time import monotonic
from a7.test_box_pair_budget import check_caps

Q = check_caps()
T = list(combinations(range(7), 3))
PAIRS = list(combinations(range(7), 2))
BASE = [(0, 1, 4), (0, 2, 5), (0, 3, 6), (1, 2, 3), (1, 5, 6), (2, 4, 6), (3, 4, 5)]
FAMILIES = {   # one representative per orbit, as printed by special_six
    'A+023': [(0, 1, 2), (0, 1, 3), (0, 1, 4), (0, 1, 5), (0, 1, 6), (0, 2, 3)],
    'A+234': [(0, 1, 2), (0, 1, 3), (0, 1, 4), (0, 1, 5), (0, 1, 6), (2, 3, 4)],
    'star5': [(0, 1, 2), (0, 1, 3), (0, 1, 4), (0, 2, 3), (0, 2, 4), (0, 3, 4)],
    'B+a':   [(0, 1, 2), (0, 1, 3), (0, 1, 4), (0, 2, 3), (1, 2, 3), (4, 5, 6)],
    'pairs': [(0, 1, 2), (0, 1, 3), (0, 1, 4), (2, 5, 6), (3, 5, 6), (4, 5, 6)],
    'B+b':   [(0, 1, 2), (0, 1, 3), (0, 2, 3), (0, 4, 5), (1, 2, 3), (4, 5, 6)],
}

def img(p, t): return tuple(sorted(p[x] for x in t))

def burnside():
    fano = {frozenset(img(p, t) for t in BASE) for p in permutations(range(7))}
    fanos = [set(f) for f in fano]
    def cycle_type(p):
        seen, ct = set(), []
        for i in range(7):
            if i not in seen:
                n, j = 0, i
                while j not in seen: seen.add(j); j = p[j]; n += 1
                ct.append(n)
        return tuple(sorted(ct))
    reps, sizes = {}, Counter()
    for p in permutations(range(7)):
        c = cycle_type(p); sizes[c] += 1; reps.setdefault(c, p)
    total = labelled = 0
    for c, p in reps.items():
        orbs, seen = [], set()
        for t in T:
            if t in seen: continue
            o, u = [], t
            while u not in o: o.append(u); u = img(p, u)
            seen.update(o); orbs.append(o)
        fixed = 0
        def rec(i, chosen, n):
            nonlocal fixed
            if n == 6:
                s = set(chosen)
                if all(s & f for f in fanos): fixed += 1
                return
            for j in range(i, len(orbs)):
                if n + len(orbs[j]) <= 6: rec(j + 1, chosen + orbs[j], n + len(orbs[j]))
        rec(0, [], 0)
        total += sizes[c] * fixed
        if c == (1,) * 7: labelled = fixed
    assert total % factorial(7) == 0
    return labelled, total // factorial(7)

def max_edges(p, bad, fixed=None, cap_total=None):
    """Maximum total edges (exact DFS). fixed: dict pair -> forced multiplicity."""
    fixed = fixed or {}
    lim = {t: Q[sum(p[i] for i in t)] for t in bad}
    deg = list(p); val = {}
    tri_of = {e: [t for t in bad if e[0] in t and e[1] in t] for e in PAIRS}
    used = {t: 0 for t in bad}
    for e, v in fixed.items():
        val[e] = v; deg[e[0]] -= v; deg[e[1]] -= v
        for t in tri_of[e]: used[t] += v
    if min(deg) < 0 or any(used[t] > lim[t] for t in bad): return -1
    free = [e for e in PAIRS if e not in fixed]
    free.sort(key=lambda e: len(tri_of[e]), reverse=True)
    best = [-1]; base = sum(fixed.values())
    def cap(e): return min([deg[e[0]], deg[e[1]]] + [lim[t] - used[t] for t in tri_of[e]])
    def rec(k, cur):
        if k == len(free):
            best[0] = max(best[0], cur); return
        rest = free[k:]
        ub = min(sum(cap(e) for e in rest), sum(max(0, d) for d in deg) // 2)
        if cur + ub <= best[0]: return
        e = free[k]
        for v in range(cap(e), -1, -1):
            deg[e[0]] -= v; deg[e[1]] -= v
            for t in tri_of[e]: used[t] += v
            rec(k + 1, cur + v)
            deg[e[0]] += v; deg[e[1]] += v
            for t in tri_of[e]: used[t] -= v
    rec(0, base)
    return best[0]

def labelled_profiles(good):
    bad = [t for t in T if t not in good]
    common = set(range(7))
    for t in good: common &= set(t)
    for p in product(range(15), repeat=7):
        if sum(p) != 75 or any(p[i] < 11 for i in common): continue
        if any(sum(p[i] for i in t) not in Q for t in bad): continue
        yield p

def stab(good):
    gs = set(good)
    return [s for s in permutations(range(7)) if {img(s, t) for t in gs} == gs]

def reps(good):
    St = stab(good); seen = {}
    for p in labelled_profiles(set(good)):
        key = min(tuple(p[s.index(i)] for i in range(7)) for s in St)
        seen.setdefault(key, p)
    return list(seen.values()), St

def dead_job(args):
    name, p = args
    bad = [t for t in T if t not in FAMILIES[name]]
    return name, p, max_edges(p, bad)

def table_job(args):
    name, p = args
    bad = [t for t in T if t not in FAMILIES[name]]
    return name, p, [max_edges(p, bad, {(0, 1): m}) for m in range(15)]

def crossing_job(args):
    name, p, m = args
    bad = [t for t in T if t not in FAMILIES[name]]
    Y = range(2, 7); out = set()
    hi = max(p[0], p[1]) - m
    vecs = [v for v in product(range(hi + 1), repeat=5) if sum(v) <= hi]
    for a in vecs:
        fa = {(0, k): x for k, x in zip(Y, a)}
        for b in vecs:
            if sum(a) > p[0] - m: break
            if sum(b) > p[1] - m: continue
            fx = dict(fa); fx.update({(1, k): x for k, x in zip(Y, b)}); fx[0, 1] = m
            if max_edges(p, bad, fx) >= 26: out.add((sum(a), sum(b)))
    return name, p, m, out

def read_table(path):
    lines = Path(path).read_text().split('\n')[1:]
    return {tuple(map(int, l.split()[:3])): int(l.split()[3]) for l in lines if l}

if __name__ == '__main__':
    start = monotonic(); out = Path(sys.argv[1])
    labelled, orbits = burnside()
    print('Burnside: labelled hitting 6-sets', labelled, 'orbits', orbits, flush=True)
    assert (labelled, orbits) == (1890, 6)
    jobs, tjobs, St = [], [], {}
    for name, good in FAMILIES.items():
        R, St[name] = reps(good)
        if name.startswith('A+'): tjobs += [(name, p) for p in R]
        else: jobs += [(name, p) for p in R]
    with Pool(12) as pool:
        worst = Counter()
        for name, p, v in pool.imap_unordered(dead_job, jobs):
            worst[name] = max(worst[name], v)
        print('non-A families, max edges over all profiles:', dict(worst), flush=True)
        assert all(v < 26 for v in worst.values())
        tabs = {n: {} for n in FAMILIES if n.startswith('A+')}
        for name, p, row in pool.imap_unordered(table_job, tjobs):
            for s in St[name]:
                q = tuple(p[s.index(i)] for i in range(7))   # stabilizer image of the profile
                for m, v in enumerate(row):
                    if v >= 26:
                        k = (q[0], q[1], m); tabs[name][k] = max(tabs[name].get(k, -1), v - 26)
        for name, cp in (('A+023', 'table_023.in'), ('A+234', 'table_234.in')):
            mine = tabs[name]
            small = {k: v for k, v in mine.items() if k[2] <= 11}
            assert small == read_table(out / cp), name + ' table differs'
            assert all(12 <= k[0] <= 14 and 12 <= k[1] <= 14 for k in mine)
            (out / ('table2_' + cp[6:])).write_text('%d\n' % len(mine) + ''.join(
                '%d %d %d %d\n' % (k + (v,)) for k, v in sorted(mine.items())))
            print(name, 'table matches CP-SAT for m<=11;', len(mine), 'keys with m<=14, min m', min(k[2] for k in mine), flush=True)
        cj = []
        for name, key in (('A+023', (12, 12, 7)), ('A+234', (12, 12, 7)), ('A+234', (13, 13, 6))):
            assert tabs[name][key] == 0
            for p in labelled_profiles(set(FAMILIES[name])):
                if p[:2] == key[:2]: cj.append((name, p, key[2]))
        cross = {}
        for name, p, m, s in pool.imap_unordered(crossing_job, cj):
            cross.setdefault((name, p[0], p[1], m), set()).update(s)
        print('coupling crossing sets:', {k: sorted(v) for k, v in cross.items()})
        assert cross[('A+023', 12, 12, 7)] == {(3, 3)}
        assert cross[('A+234', 12, 12, 7)] == {(3, 3)}
        assert cross[('A+234', 13, 13, 6)] == {(2, 2)}
    print('seconds %.1f' % (monotonic() - start))
