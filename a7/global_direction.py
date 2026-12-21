"""Cheap direction bounds versus the re-solved LP at depth 2 (sampling only).

Usage: PYTHONPATH=. python3 a7/global_direction.py

For a primitive direction d, the maximal lines of direction d partition
the cube. A completion puts at most min(cap - |L∩S|, |L∩V|) new points on
line L, where cap = 2 for lines of three or more cells and the length for
shorter ones. Summing over the lines of d bounds the new points; the best
direction and the best average of two directions are compared with R.
"""
from itertools import product, combinations
from math import gcd
from a7.global_lp import parse_snaps

n = 7
dirs = [d for d in product(range(-3, 4), repeat=3) if d > (0, 0, 0) and gcd(*d) == 1]


def partition(d):
    out = []
    for p in product(range(n), repeat=3):
        q = tuple(a - b for a, b in zip(p, d))
        if all(0 <= c < n for c in q):
            continue
        L = []
        while all(0 <= c < n for c in p):
            L.append(p)
            p = tuple(a + b for a, b in zip(p, d))
        out.append(L)
    return out


parts = {d: partition(d) for d in dirs}
cells = lambda masks: {(x, i // n, i % n) for x in range(n) for i in range(n * n) if masks[x] >> i & 1}
stats = {}
for seed in (89, 97, 101):
    for j in (0, 1):
        f = f'build/a7/global/s{seed}-{j}'
        D = parse_snaps(f + '.snap')
        cut = {}
        for t in open(f'build/a7/global/lp{seed}-{j}.log'):
            a = t.split(); a = dict(zip(a[::2], a[1::2])); cut[int(a['NODE'])] = (a['cut'][1], float(a['M2']) - int(a['R']))
        for i, d in D.items():
            if d['depth'] != 2:
                continue
            S, V = cells(d['S']), cells(d['F'])
            R = d['goal'] - len(S)
            b = {}
            for dd, P in parts.items():
                tot = 0
                for L in P:
                    cap = 2 if len(L) >= 3 else len(L)
                    tot += min(cap - sum(p in S for p in L), sum(p in V for p in L))
                b[dd] = tot - R
            one = min(b.values())
            two = min((b[x] + b[y]) / 2 for x, y in combinations(dirs, 2))
            lp_cut, lp_gap = cut[i]
            key = (lp_cut, one < 0, two < 0)
            stats[key] = stats.get(key, 0) + 1
            stats.setdefault('gaps', []).append((lp_gap, one, min(b, key=b.get)))
gaps = stats.pop('gaps')
print('(LP M2 cut, best direction cut, best pair cut) -> count')
for k in sorted(stats): print(' ', k, stats[k])
import statistics as st
print('median LP gap', st.median(g for g, _, _ in gaps), 'median best-direction gap', st.median(o for _, o, _ in gaps))
from collections import Counter
print('best directions', Counter(d for _, _, d in gaps).most_common(8))
