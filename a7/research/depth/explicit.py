"""Exact checks for the explicit certificates of DEPTH.md, Section 5 (no search)."""
from fractions import Fraction as F
from itertools import product, combinations
from math import comb
from pathlib import Path
import random

M = 74


def omega(s, c, th):
    m = s - c
    return (s * (s - m - m * th) ** 2 - (s - m) - m * th * th) / (s * (s * s - 1) * th * th)


def cost(s, b, th):
    """mean of omega over s-subsets Y of T that hit all b blocking pairs (0 if some pair is missed)"""
    t = F(0)
    for c in range(min(b, s) + 1):
        r = s - c - 2 * (b - c)
        if 0 <= r <= M - 2 * b:
            t += F(comb(b, c) * 2 ** c * comb(M - 2 * b, r), comb(M, s)) * omega(s, c, th)
    return t


TH = {2: F(2), 3: F(1), 4: F(1, 2), 5: F(3, 8), 6: F(2, 7)}
for s, th in TH.items():
    w = max((cost(s, b, th), b) for b in range(1, 38))
    print(f"depth {M-s}: theta {th}, worst b = {w[1]}, 269*max cost = {float(269*w[0]):.4f}")
    assert cost(s, 0, th) == 1 and 269 * w[0] < 1

cells = list(product(range(7), repeat=3))


def col(a, b, c):
    u = [b[i] - a[i] for i in range(3)]
    v = [c[i] - a[i] for i in range(3)]
    return u[1] * v[2] == u[2] * v[1] and u[2] * v[0] == u[0] * v[2] and u[0] * v[1] == u[1] * v[0]


line = next(l for l in open(Path(__file__).parent.parent / "shared/archive7.txt") if l.startswith("74 "))
W = [tuple(map(int, x)) for x in line.split()[3:]]
assert len(W) == M
pairs = {z: [(a, b) for a, b in combinations(W, 2) if col(a, b, z)] for z in cells if z not in W}
hist = {}
for z, p in pairs.items():
    assert len({q for e in p for q in e}) == 2 * len(p)
    hist[len(p)] = hist.get(len(p), 0) + 1
print("blocking counts of W:", dict(sorted(hist.items())))

# the matrix score, from the definition of A_P, against the formula, for random Y
rng = random.Random(1)
for s, th in TH.items():
    for _ in range(4):
        z0 = rng.choice([z for z in pairs if len(pairs[z]) <= s])       # make sure new cells occur
        Y = {rng.choice(e) for e in pairs[z0]}
        while len(Y) < s:
            Y.add(rng.choice(W))
        P = [p for p in W if p not in Y]
        PP = list(combinations(P, 2))
        free = [z for z in cells if z not in P and (z in Y or not any(col(a, b, z) for a, b in pairs[z] if a in P and b in P))]
        def adj(x, q): return not any(col(p, x, q) for p in P)
        score = F(0)
        for x in free:
            g = [s * th if q == x else (-th if adj(x, q) else F(1)) for q in Y]
            score += s * sum(g) ** 2 - sum(v * v for v in g)
        pred = -s * (s * s - 1) * th ** 2 * (1 - sum(
            omega(s, sum((a in Y) != (b in Y) for a, b in pairs[z]), th) for z in free if z not in Y))
        assert score == pred
print("matrix score equals the formula on all samples")

ths = [F(k, 100) for k in range(1, 100)] + [F(k, 10) for k in range(10, 40)]
last = None
for s in range(2, 60):
    v, th = min((sum(h * cost(s, b, th) for b, h in hist.items()), th) for th in ths)
    if v < 1:
        last = (M - s, float(v), th)
    else:
        print(f"W alone: score negative down to depth {last[0]} (value {last[1]:.3f}, theta {last[2]}); at depth {M-s} best {float(v):.3f}")
        break
