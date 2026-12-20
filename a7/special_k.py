"""Exactly k qualifying triples on an axis (box ceiling nine), general k.

1. Families: all k-sets of the 35 level triples meeting each of the 30 labelled Fano
   systems, split into S7 orbits by expanding the orbit of each unvisited set.
   Burnside (one permutation per cycle type) cross-checks the orbit count.
2. Edge model (CP-SAT) over labelled profiles up to the family stabilizer: degrees,
   Q caps on the 35-k bad triples, E >= 26, levels common to all good triples >= 11.
3. Survivors: report whether a pair of levels lies in >= 5 good triples (special pair).
   For special-pair families, relabel the pair to 0,1 and write per-family tables
   (|F|,|G|,m) -> slack (m <= 11) plus their union (max slack per key), and the
   crossing sets (c0,c1) at every slack-0 key.

Usage: python3 -m a7.special_k K OUTDIR
"""
import json, sys
from collections import Counter
from itertools import combinations, permutations, product
from math import factorial
from multiprocessing import Pool
from pathlib import Path
from time import monotonic
from ortools.sat.python import cp_model
from a7.box_pair_budget import caps

Q = caps()
T = list(combinations(range(7), 3)); TI = {t: i for i, t in enumerate(T)}
P = list(permutations(range(7)))
BASE = [(0, 1, 4), (0, 2, 5), (0, 3, 6), (1, 2, 3), (1, 5, 6), (2, 4, 6), (3, 4, 5)]
def img(p, t): return tuple(sorted(p[x] for x in t))
PERM = [[TI[img(p, t)] for t in T] for p in P]
FANO = sorted({sum(1 << TI[img(p, t)] for t in BASE) for p in P})
assert len(FANO) == 30

def apply(k, s):
    r = 0
    while s:
        b = s & -s; r |= 1 << PERM[k][b.bit_length() - 1]; s ^= b
    return r

def families(K):
    hit = [sum(1 << i for i in c) for c in combinations(range(35), K)]
    hit = [s for s in hit if all(s & f for f in FANO)]
    left = set(hit); reps = []
    for s in hit:
        if s not in left: continue
        orb = {apply(k, s) for k in range(len(P))}
        left -= orb; reps.append(min(orb))
    return len(hit), sorted(reps)

def burnside(K):
    def ct(p):
        seen, c = set(), []
        for i in range(7):
            if i not in seen:
                n, j = 0, i
                while j not in seen: seen.add(j); j = p[j]; n += 1
                c.append(n)
        return tuple(sorted(c))
    sizes, rep = Counter(), {}
    for k, p in enumerate(P): c = ct(p); sizes[c] += 1; rep.setdefault(c, k)
    total = 0
    for c, k in rep.items():
        orbs, seen = [], set()
        for i in range(35):
            if i in seen: continue
            o, u = [], i
            while u not in o: o.append(u); u = PERM[k][u]
            seen.update(o); orbs.append(sum(1 << x for x in o))
        sz = [bin(o).count('1') for o in orbs]; fixed = 0
        def rec(i, s, n):
            nonlocal fixed
            if n == K:
                fixed += all(s & f for f in FANO); return
            for j in range(i, len(orbs)):
                if n + sz[j] <= K: rec(j + 1, s | orbs[j], n + sz[j])
        rec(0, 0, 0); total += sizes[c] * fixed
    return total // factorial(7)

def triples(s): return [T[i] for i in range(35) if s >> i & 1]

def profiles(good):
    bad = [t for t in T if t not in good]
    common = set(range(7))
    for t in good: common &= set(t)
    for p in product(range(15), repeat=7):
        if sum(p) != 75 or any(p[i] < 11 for i in common): continue
        if any(sum(p[i] for i in t) not in Q for t in bad): continue
        yield p, bad

def max_edges(p, bad, m=None):
    md = cp_model.CpModel()
    e = {ij: md.NewIntVar(0, 14, '') for ij in combinations(range(7), 2)}
    for i in range(7): md.Add(sum(v for ij, v in e.items() if i in ij) <= p[i])
    for t in bad: md.Add(sum(e[ij] for ij in combinations(t, 2)) <= Q[sum(p[i] for i in t)])
    if m is not None: md.Add(e[0, 1] == m)
    md.Maximize(sum(e.values()))
    s = cp_model.CpSolver(); s.parameters.num_workers = 1
    return round(s.ObjectiveValue()) if s.Solve(md) == cp_model.OPTIMAL else -1

def stab(good):
    gs = set(good)
    return [p for p in P if {img(p, t) for t in gs} == gs]

def special_form(good):
    c = Counter(ij for t in good for ij in combinations(t, 2))
    pairs = [ij for ij, n in c.items() if n >= 5]
    if not pairs: return None
    a, b = pairs[0]
    rest = [x for x in range(7) if x not in (a, b)]
    lab = {a: 0, b: 1, **{x: i + 2 for i, x in enumerate(rest)}}
    return sorted(img([lab[i] for i in range(7)], t) for t in good)

def edge_job(s):
    good = triples(s); St = stab(good); seen = set(); live = 0
    for p, bad in profiles(set(good)):
        key = min(tuple(p[g.index(i)] for i in range(7)) for g in St)
        if key in seen: continue
        seen.add(key)
        if max_edges(p, bad) >= 26: live += 1
    return s, len(seen), live

def table_job(form):
    tab = {}
    for p, bad in profiles(set(form)):
        for m in range(12):
            v = max_edges(p, bad, m)
            if v >= 26: tab[p[0], p[1], m] = max(tab.get((p[0], p[1], m), -1), v - 26)
    return form, tab

if __name__ == '__main__':
    start = monotonic(); K = int(sys.argv[1]); out = Path(sys.argv[2]); out.mkdir(parents=True, exist_ok=True)
    n, reps = families(K); b = burnside(K)
    print('k', K, 'labelled hitting sets', n, 'orbits', len(reps), 'Burnside', b, '%.1fs' % (monotonic() - start), flush=True)
    assert b == len(reps)
    with Pool(12) as pool:
        res = sorted(pool.imap_unordered(edge_job, reps), key=lambda r: -r[2])
        live = [r for r in res if r[2]]
        print('families with a profile reaching 26:', len(live), 'of', len(reps), '%.1fs' % (monotonic() - start), flush=True)
        forms = []
        for s, tot, lv in live:
            f = special_form(triples(s))
            print('  live', triples(s), 'profiles', tot, 'live', lv, 'special' if f else 'NO FIVE-FOLD PAIR', flush=True)
            if f: forms.append(f)
        union = {}; fams = []
        for form, tab in pool.imap_unordered(table_job, forms):
            fams.append({'good': form, 'table': {','.join(map(str, k)): v for k, v in tab.items()}})
            for k, v in tab.items(): union[k] = max(union.get(k, -1), v)
    (out / f'families{K}.json').write_text(json.dumps(fams))
    (out / f'table_union{K}.in').write_text('%d\n' % len(union) + ''.join('%d %d %d %d\n' % (k + (v,)) for k, v in sorted(union.items())))
    print('special-pair families', len(forms), 'union table keys', len(union), 'min m', min(k[2] for k in union) if union else None)
    print('seconds %.1f' % (monotonic() - start))

# ---------------------------------------------------------------------------
# Heaviest-pair tables. The aggregate test of special_cert is valid for ANY two
# planes i,j (every box {i,j,k} <= 9). For each live profile and pair (i,j), with
# e_ij = m the largest edge multiplicity, compute max E. Keys (p_i,p_j,m) -> slack.
# Solutions whose largest multiplicity is < MMIN are reported as residual.

def heavy_model(p, bad, i, j, m, ub=None):
    """e_ij = m and every edge <= ub (default m, i.e. ij is a heaviest pair)."""
    md = cp_model.CpModel()
    e = {ij: md.NewIntVar(0, m if ub is None else ub, '') for ij in combinations(range(7), 2)}
    for a in range(7): md.Add(sum(v for ij, v in e.items() if a in ij) <= p[a])
    for t in bad: md.Add(sum(e[ij] for ij in combinations(t, 2)) <= Q[sum(p[a] for a in t)])
    md.Add(e[i, j] == m)
    if ub is None:   # tie-break: pairs of larger total size must be strictly lighter
        for (a, b), v in e.items():
            if p[a] + p[b] > p[i] + p[j]: md.Add(v <= m - 1)
    return md, e

def heavy_job(args):
    good, p, mmin = args
    bad = [t for t in T if t not in good]
    tab, cross = {}, {}
    for i, j in combinations(range(7), 2):
        for m in range(mmin, 15):
            md, e = heavy_model(p, bad, i, j, m); md.Maximize(sum(e.values()))
            s = cp_model.CpSolver(); s.parameters.num_workers = 1
            if s.Solve(md) != cp_model.OPTIMAL: continue
            v = round(s.ObjectiveValue())
            if v < 26: continue
            for a, b in ((i, j), (j, i)):
                k = (p[a], p[b], m); tab[k] = max(tab.get(k, -1), v - 26)
            # all attainable (c_i, c_j, E) with E >= 26 (complete coupling data)
            md, e = heavy_model(p, bad, i, j, m)
            Et = md.NewIntVar(26, 80, ''); md.Add(Et == sum(e.values()))
            ci = md.NewIntVar(0, 14, ''); cj = md.NewIntVar(0, 14, '')
            md.Add(ci == sum(e[min(i, k), max(i, k)] for k in range(7) if k not in (i, j)))
            md.Add(cj == sum(e[min(j, k), max(j, k)] for k in range(7) if k not in (i, j)))
            while True:
                s = cp_model.CpSolver(); s.parameters.num_workers = 1
                if s.Solve(md) not in (cp_model.OPTIMAL, cp_model.FEASIBLE): break
                x, y, z = s.Value(ci), s.Value(cj), s.Value(Et)
                cross.setdefault((p[i], p[j], m), set()).add((x, y, z))
                cross.setdefault((p[j], p[i], m), set()).add((y, x, z))
                bs = [md.NewBoolVar('') for _ in range(3)]
                for bb, var, val in zip(bs, (ci, cj, Et), (x, y, z)): md.Add(var != val).OnlyEnforceIf(bb)
                md.AddBoolOr(bs)
    return tab, cross

def heavy(K, out, mmin=6, exclude=()):
    """exclude: (good, profile representative) pairs handled by another pair rule."""
    n, reps = families(K)
    jobs = []
    for s in reps:
        good = triples(s); St = stab(good); seen = set()
        for p, bad in profiles(set(good)):
            key = min(tuple(p[g.index(i)] for i in range(7)) for g in St)
            if key in seen: continue
            seen.add(key)
            if (tuple(good), p) in exclude: continue
            jobs.append((good, p, mmin))
    tab, cross = {}, {}
    with Pool(12) as pool:
        for t, c in pool.imap_unordered(heavy_job, jobs, chunksize=4):
            for k, v in t.items(): tab[k] = max(tab.get(k, -1), v)
            for k, v in c.items(): cross.setdefault(k, set()).update(v)
    cross = {k: sorted(v) for k, v in cross.items()}
    (out / f'table_heavy{K}.in').write_text('%d\n' % len(tab) + ''.join('%d %d %d %d\n' % (k + (v,)) for k, v in sorted(tab.items())))
    (out / f'cross_heavy{K}.json').write_text(json.dumps({','.join(map(str, k)): v for k, v in cross.items()}))
    return tab, cross

# Profiles whose solutions are all handled by their two largest planes instead.
LARGEST = {7: [((( 0, 1, 2), (0, 1, 3), (0, 1, 4), (0, 1, 5), (0, 1, 6), (0, 2, 3), (1, 2, 3)),
                (14, 14, 10, 10, 9, 9, 9))]}

def largest(K, out):
    """All solutions of the LARGEST profiles with pair (0,1), any m: table + couplings."""
    tab, cross = {}, {}
    for good, p in LARGEST.get(K, []):
        bad = [t for t in T if t not in good]
        for m in range(15):
            md, e = heavy_model(p, bad, 0, 1, m, ub=14)
            Et = md.NewIntVar(26, 80, ''); md.Add(Et == sum(e.values()))
            ci = md.NewIntVar(0, 14, ''); cj = md.NewIntVar(0, 14, '')
            md.Add(ci == sum(e[0, k] for k in range(2, 7))); md.Add(cj == sum(e[1, k] for k in range(2, 7)))
            while True:
                sv = cp_model.CpSolver(); sv.parameters.num_workers = 1
                if sv.Solve(md) not in (cp_model.OPTIMAL, cp_model.FEASIBLE): break
                x, y, z = sv.Value(ci), sv.Value(cj), sv.Value(Et)
                for k2, t in (((p[0], p[1], m), (x, y, z)), ((p[1], p[0], m), (y, x, z))):
                    tab[k2] = max(tab.get(k2, -1), z - 26); cross.setdefault(k2, set()).add(t)
                bs = [md.NewBoolVar('') for _ in range(3)]
                for bb, var, val in zip(bs, (ci, cj, Et), (x, y, z)): md.Add(var != val).OnlyEnforceIf(bb)
                md.AddBoolOr(bs)
    (out / f'table_largest{K}.in').write_text('%d\n' % len(tab) + ''.join('%d %d %d %d\n' % (k + (v,)) for k, v in sorted(tab.items())))
    (out / f'cross_largest{K}.json').write_text(json.dumps({','.join(map(str, k)): sorted(v) for k, v in cross.items()}))
    return tab

if __name__ == '__main__' and len(sys.argv) > 3 and sys.argv[3] == 'largest':
    print('largest-pair table', sorted(largest(K, out).items()))

if __name__ == '__main__' and len(sys.argv) > 3 and sys.argv[3] == 'heavy':
    t0 = monotonic()
    tab, cross = heavy(K, out, exclude=set(LARGEST.get(K, [])))
    print('heavy table keys', len(tab), 'sizes', sorted({k[0] for k in tab}), 'm range', min(k[2] for k in tab), max(k[2] for k in tab))
    print('slack-0 keys with crossing sets:', {k: [t[:2] for t in v] for k, v in cross.items() if tab[k] == 0})
    print('coupling triples per key: max', max(len(v) for v in cross.values()))
    print('heavy seconds %.1f' % (monotonic() - t0))

# ---------------------------------------------------------------------------
# Spread solutions: every edge multiplicity <= MMIN-1. For each live profile admitting
# such a solution, fix the pair (i,j) of its two largest planes (first in index order)
# and tabulate (p_i,p_j,m) -> slack with ALL edges <= MMIN-1, plus coupling triples.

def spread(K, out, mmin=6):
    n, reps = families(K)
    tab, cross, profs = {}, {}, []
    for s in reps:
        good = triples(s); St = stab(good); seen = set()
        for p, bad in profiles(set(good)):
            key = min(tuple(p[g.index(i)] for i in range(7)) for g in St)
            if key in seen: continue
            seen.add(key)
            i, j = sorted(sorted(range(7), key=lambda a: -p[a])[:2])
            hit = False
            for m in range(mmin):
                md, e = heavy_model(p, bad, i, j, m, ub=mmin - 1)   # e_ij = m, all edges <= mmin-1
                Et = md.NewIntVar(26, 80, ''); md.Add(Et == sum(e.values()))
                ci = md.NewIntVar(0, 14, ''); cj = md.NewIntVar(0, 14, '')
                md.Add(ci == sum(e[min(i, k), max(i, k)] for k in range(7) if k not in (i, j)))
                md.Add(cj == sum(e[min(j, k), max(j, k)] for k in range(7) if k not in (i, j)))
                while True:
                    sv = cp_model.CpSolver(); sv.parameters.num_workers = 1
                    if sv.Solve(md) not in (cp_model.OPTIMAL, cp_model.FEASIBLE): break
                    hit = True
                    x, y, z = sv.Value(ci), sv.Value(cj), sv.Value(Et)
                    for a, b, u, w in ((i, j, x, y), (j, i, y, x)):
                        k2 = (p[a], p[b], m)
                        tab[k2] = max(tab.get(k2, -1), z - 26)
                        cross.setdefault(k2, set()).add((u, w, z))
                    bs = [md.NewBoolVar('') for _ in range(3)]
                    for bb, var, val in zip(bs, (ci, cj, Et), (x, y, z)): md.Add(var != val).OnlyEnforceIf(bb)
                    md.AddBoolOr(bs)
            if hit: profs.append((good, p, (i, j)))
    (out / f'table_spread{K}.in').write_text('%d\n' % len(tab) + ''.join('%d %d %d %d\n' % (k + (v,)) for k, v in sorted(tab.items())))
    (out / f'cross_spread{K}.json').write_text(json.dumps({','.join(map(str, k)): sorted(v) for k, v in cross.items()}))
    return tab, profs

if __name__ == '__main__' and len(sys.argv) > 3 and sys.argv[3] == 'spread':
    t0 = monotonic()
    tab, profs = spread(K, out)
    for good, p, ij in profs: print('spread profile', p, 'pair', ij, good)
    print('spread table', sorted(tab.items()))
    print('spread seconds %.1f' % (monotonic() - t0))
