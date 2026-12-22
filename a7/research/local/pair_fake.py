"""Check the explicit fake pair distribution of LOCAL.md, Section 4 (no search)."""
from fractions import Fraction as Fr
from itertools import product
from math import gcd
import numpy as np

n = 7
rho = Fr(75, 343)
QUEEN, A, B, C, E = Fr(1, 6), Fr(6, 25), Fr(1, 4), Fr(23, 100), Fr(229, 1200)


def kappa(d):
    """Pr(p+d present | p present) for d != 0 modulo 7."""
    m = [min(t % 7, -t % 7) for t in d]
    nz = [t for t in m if t]
    if len(set(nz)) == 1:
        return QUEEN
    if len(nz) == 2:
        return A
    if len(set(nz)) == 3:
        return E
    eq = next(t for t in nz if nz.count(t) == 2)
    odd = next(t for t in nz if nz.count(t) == 1)
    return B if min(2 * eq % 7, -2 * eq % 7) == odd else C


cells = list(product(range(n), repeat=3))
idx = {c: i for i, c in enumerate(cells)}
off = [d for d in cells if any(d)]
assert sum(map(kappa, off)) == 74

# Exact eigenvalues/rho: 1 - 74/6 + 7*(sum of kappa over directions in the kernel plane).
eig = {}
for u in off:
    plane = sum(kappa(d) for d in off if sum(a * b for a, b in zip(u, d)) % 7 == 0) / 6
    eig[1 - Fr(74, 6) + 7 * plane] = eig.get(1 - Fr(74, 6) + 7 * plane, 0) + 1
print("eigenvalues / rho:", {str(k): v for k, v in sorted(eig.items())})
assert min(eig) >= 0

# Integer pair matrix: Y = M * rho / 1200.
M = np.array([[1200 if p == q else int(1200 * kappa([a - b for a, b in zip(p, q)]))
               for q in cells] for p in cells], dtype=np.int64)
lines = []
for v in product(range(-6, 7), repeat=3):
    if v <= (0, 0, 0) or gcd(*v) != 1:
        continue
    for p in cells:
        if tuple(a - b for a, b in zip(p, v)) in idx:
            continue
        l, q = [], p
        while q in idx:
            l.append(idx[q])
            q = tuple(a + b for a, b in zip(q, v))
        if len(l) >= 3:
            lines.append(l)
I = np.zeros((len(lines), 343), dtype=np.int64)
for i, l in enumerate(lines):
    I[i, l] = 1
size = I.sum(1)
print(len(lines), "lines")
# All quantities below are scaled by 343*1200 (rho = 75/343).
xd = 75 * (2 * 1200 - I @ M)                      # x_c * slack
d = 1200 * (686 - 75 * size)                      # slack
dd = 4 * 343 * 1200 - 2 * 75 * 1200 * (size[:, None] + size[None, :]) + 75 * (I @ M @ I.T)
s = 343 * 1200
print("min E[x_c d_l]      ", xd.min() / s)
print("min E[(1-x_c) d_l]  ", (d[:, None] - xd).min() / s)
print("min E[d_l d_l']     ", dd.min() / s)
assert xd.min() >= 0 and (d[:, None] - xd).min() >= 0 and dd.min() >= 0
