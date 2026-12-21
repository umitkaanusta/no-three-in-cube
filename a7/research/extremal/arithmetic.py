"""Congruence lemma of ../EXTREMAL.md for the coordinate mirror t(x,u) = (-x,u) in side seven.

    python3 a7/research/extremal/arithmetic.py       # a second

For depths a, b >= 1 and core depth d the points (-a,u), (b,v), (d,w) can be collinear only if u = v modulo
(a+b)/gcd(a+b, a+d). The formula is checked by listing every collinear triple of that shape. Also checks parity classes.
"""
from itertools import product
from math import gcd

R = range(-3, 4)
U = list(product(R, repeat=2))
print('same side (p, q at depths a, b on one side): modulus for each core coordinate d, and the number of ordered row pairs u != v')
for a, b in [(1, 1), (1, 2), (1, 3), (2, 2), (2, 3), (3, 3)]:
    row = []
    for d in R:
        if d in (-a, b):
            continue
        m = (a + b) // gcd(a + b, a + d)
        found = set()
        for u, v in product(U, repeat=2):
            if u != v:
                w = [(b * x + a * y) + d * (y - x) for x, y in zip(u, v)]           # (a+b) w
                if all(c % (a + b) == 0 and abs(c // (a + b)) <= 3 for c in w):
                    assert all((x - y) % m == 0 for x, y in zip(u, v))
                    found.add((u, v))
                elif all((x - y) % m == 0 for x, y in zip(u, v)):
                    assert any(abs(c) > 3 * (a + b) for c in w)                     # only the box excludes it
        row.append(f'd={d}: mod {m}, {len(found)}')
    print((a, b), '|', '; '.join(row))
print('all ordered row pairs', len(U) * (len(U) - 1))

cells = list(product(R, repeat=3))
flips = [s for s in product((1, -1), repeat=3) if s != (1, 1, 1)]
assert all((s[i] * p[i] - p[i]) % 2 == 0 for s in flips for p in cells for i in range(3))
moved = sum(any((p[i] - q) % 2 for i, q in enumerate((p[1], p[0], p[2]))) for p in cells)
print('the seven sign changes preserve parity classes; the diagonal mirror changes the class of', moved, 'cells')
