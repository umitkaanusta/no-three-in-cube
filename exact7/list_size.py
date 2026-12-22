"""Heuristic: (legal k-sets at side 7) / (k-subsets of one 75), the rough length of the best possible list of k-point sets.
Legal k-sets are counted by random sequential building. Sampling only. usage: list_size.py SECONDS SEED"""
import random, sys, time
from functools import lru_cache
from itertools import product
from math import comb, gcd, log10
C = list(product(range(7), repeat=3)); ID = {c: i for i, c in enumerate(C)}


@lru_cache(None)
def line(i, j):
    a, b = C[i], C[j]; d = [y - x for x, y in zip(a, b)]; g = gcd(*map(abs, d)); d = [v // g for v in d]; r = []
    for s in (1, -1):
        q = tuple(x + s * v for x, v in zip(a, d))
        while q in ID: r.append(ID[q]); q = tuple(x + s * v for x, v in zip(q, d))
    return r


K = (10, 15, 20, 25, 28, 30, 35, 40); acc = dict.fromkeys(K, 0.0); n = 0; t = time.time(); rng = random.Random(int(sys.argv[2]))
while time.time() - t < float(sys.argv[1]):
    free, P, w = set(range(343)), [], 1.0; n += 1
    while free and len(P) < 40:
        w *= len(free); x = rng.choice(tuple(free)); free.discard(x)
        for p in P: free.difference_update(line(p, x))
        P.append(x); w /= len(P)
        if len(P) in acc: acc[len(P)] += w
for k in K:
    print(f'k={k}: 10^{log10(acc[k] / n):.1f} legal sets, list about 10^{log10(acc[k] / n / comb(75, k) / 48):.1f} up to symmetry')
