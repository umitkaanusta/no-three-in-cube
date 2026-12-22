"""Checks for MULTIPLICATIVE.md: the squares xyz = c (mod p) in {1..p-1}^3, p = 5, 7."""
import sys
from itertools import combinations, product
sys.setrecursionlimit(10000)


def col(a, b, c):
    u = [b[i] - a[i] for i in range(3)]; v = [c[i] - a[i] for i in range(3)]
    return u[0] * v[1] == u[1] * v[0] and u[0] * v[2] == u[2] * v[0] and u[1] * v[2] == u[2] * v[1]


def best(P, F):
    """largest legal superset of P inside P + F, exact branch and bound"""
    ban = {f: [] for f in F}; top = [0, []]
    def go(S, C):
        if len(S) > top[0]: top[:] = [len(S), S]
        for i, f in enumerate(C):
            if len(S) + len(C) - i <= top[0]: return
            T = [g for g in C[i + 1:] if not any(col(f, g, s) for s in S)]
            go(S + [f], T)
    go(list(P), list(F)); return top


for p in (5, 7):
    # step 1: the conic has only the six trivial points
    con = sorted((a, b) for a in range(p) for b in range(p) if (a * a + a * b + b * b - 1) % p == 0)
    assert con == sorted((a % p, b % p) for a, b in [(1, 0), (0, 1), (-1, 0), (0, -1), (1, -1), (-1, 1)])
    # step 2: triples of residues that are not progressions
    non = [t for t in combinations(range(p), 3) if not any((2 * t[i] - t[i - 1] - t[i - 2]) % p == 0 for i in range(3))]
    if p == 5: assert not non
    else: assert sorted(non) == sorted(tuple(sorted((s * t + r) % 7 for t in (1, 2, 4))) for s in (1, -1) for r in range(7))
    for c in range(1, p):
        P = [q for q in product(range(1, p), repeat=3) if (q[0] * q[1] * q[2] - c) % p == 0]
        bad = [t for t in combinations(P, 3) if col(*t)]
        assert bool(bad) == (p == 7 and c in (1, 6))
        if bad: print(f'n={p-1} c={c}: {len(bad)} collinear triples'); continue
        F = [q for q in product(range(1, p), repeat=3) if q not in P and not any(col(q, a, b) for a, b in combinations(P, 2))]
        cls = {}
        for q in F: k = q[0] * q[1] * q[2] % p; cls[k] = cls.get(k, 0) + 1
        m, S = best(P, F)
        print(f'n={p-1} c={c}: legal, {len(P)} points, free cells {len(F)} by xyz {cls}, largest legal superset {m}, added xyz', sorted(q[0] * q[1] * q[2] % p for q in S[len(P):]))
