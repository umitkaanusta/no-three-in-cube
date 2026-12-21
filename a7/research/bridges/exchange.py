"""Uncrossing bound and exchange graph checks for ../BRIDGES.md.

    python3 a7/research/bridges/exchange.py       # from the repository root, about 1 minute
"""
import random
import sys
from collections import Counter
from math import comb
sys.path[:0] = ['.', 'a7/research/elegant', 'a7/research/bridges']
from model import apply, cube_group, grid_lines  # noqa: E402
from nearsym import optima  # noqa: E402
from symmetry import archive  # noqa: E402


def triples(S, lines):
    return sum(comb(len(S.intersection(l)), 3) for l in lines)


def uncross(A, B, lines, rng):
    """T(A + j points of B) <= j k for every j, k = |A - B|, |A| = |B|."""
    new = list(B - A)
    rng.shuffle(new)
    k, U = len(new), set(A)
    for j, x in enumerate(new, 1):
        U.add(x)
        if j in (1, 2, k):
            assert triples(U, lines) <= j * k
    return k, triples(U, lines)


rng = random.Random(3)
five, L5 = [frozenset(s) for s in optima(5, 40)], grid_lines(5)
ratio = Counter()
for _ in range(4000):
    k, t = uncross(*rng.sample(five, 2), L5, rng)
    ratio[round(t / k ** 2, 1)] += 1
print('side five, triples / k^2 over random pairs of optima', dict(sorted(ratio.items())))

by39 = {}
for i, s in enumerate(five):
    for p in s:
        by39.setdefault(s - {p}, []).append(i)
edges = {frozenset(v) for v in by39.values() if len(v) == 2}
assert max(map(len, by39.values())) == 2
nbr = [set() for _ in five]
for e in edges:
    a, b = e
    nbr[a].add(b), nbr[b].add(a)
tri = Counter(len(nbr[a] & nbr[b]) for a, b in map(tuple, edges))
seen, comps = set(), Counter()
for i in range(len(five)):
    if i not in seen:
        stack, size = [i], 0
        seen.add(i)
        while stack:
            size += 1
            for j in nbr[stack.pop()] - seen:
                seen.add(j)
                stack.append(j)
        comps[size] += 1
print('exchange graph: edges', len(edges), 'triangles through each edge', dict(tri),
      'degrees', dict(sorted(Counter(map(len, nbr)).items())), 'component sizes', dict(sorted(comps.items())))

L7, A7 = grid_lines(7), archive()
W = frozenset(next(s for s in A7 if len(s) == 74))
through = {}
for l in L7:
    for x in l:
        through.setdefault(x, []).append(l)
best = {}
for _ in range(400):                                   # greedy upper bounds for M(74 + j)
    U, t = set(W), 0
    for j in range(1, 13):
        cost = {x: sum(comb(len(U.intersection(l)), 2) for l in through[x]) for x in through if x not in U}
        low = min(cost.values())
        x = rng.choice([x for x in cost if cost[x] <= low + (rng.random() < .3)])
        U.add(x)
        t += cost[x]
        best[j] = min(best.get(j, 999), t)
    if _ == 25:
        break
print('upper bounds for M(74+j) from the 74:', best, 'and j^2:', {j: j * j for j in best})
G = cube_group()
out = []
for s in A7:
    S = frozenset(s)
    if len(S) == 73:
        for g in G[1:]:
            T = frozenset(apply(g, p, 7) for p in S)
            if T != S:
                out.append(uncross(S, T, L7, rng))
print('side seven, 73 against its images: bound holds in', len(out), 'cases, largest triples / k^2',
      round(max(t / k ** 2 for k, t in out), 3))
