"""Lower bound over the whole torus for F(t) = mean over the 48 cube symmetries of |sum_{p in W} exp(i t.gp)|^2.

F is even and symmetric in the coordinates, so t in [0,pi]^3 suffices. sqrt(F) is an L2 norm of vectors, hence
Lipschitz, with constant at most sqrt(max_u mean_g |sum_p |gp.u||^2) <= sum_p |p|. On a cube of half side h around c,
sqrt F >= sqrt F(c) - sqrt(3) h sum_p|p|. Cubes that do not reach the target are split.
    build/a7/research/venv/bin/python a7/research/oblique/spectrum_floor.py [target for F]
"""
import sys
from collections import Counter
from itertools import permutations
import numpy as np

line = next(l for l in open('a7/research/shared/archive7.txt') if l.split()[0] == '74').split()
W = [tuple(int(c) - 3 for c in w) for w in line[3:]]
assert len(set(W)) == 74
L = sum((x*x + y*y + z*z) ** .5 for x, y, z in W)
A = np.zeros((7, 7, 7))                       # sign- and permutation-averaged autocorrelation
for p in W:
    for q in W:
        d = [abs(a - b) for a, b in zip(p, q)]
        for s in permutations(d):
            A[s] += 1 / 6


def F(t):
    c = [np.cos(np.outer(t[:, i], np.arange(7))) for i in range(3)]
    return np.einsum('abc,ka,kb,kc->k', A, *c, optimize=['einsum_path', (0, 1), (0, 2), (0, 1)])


assert abs(F(np.zeros((1, 3)))[0] - 74 ** 2) < 1e-6
target = float(sys.argv[1]) if len(sys.argv) > 1 else 1.0
m = 32; h = np.pi / (2 * m)
g = (np.arange(m) * 2 + 1) * h
C = np.array([(x, y, z) for x in g for y in g if y >= x - 1e-9 for z in g if z >= y - 1e-9])
low = (1e9, None); total = 0
off = np.array([(a, b, c) for a in (-1, 1) for b in (-1, 1) for c in (-1, 1)])
for depth in range(12):
    keep = []
    for part in np.array_split(C, max(1, len(C) // 200000)):
        v = F(part); i = v.argmin()
        if v[i] < low[0]: low = (v[i], part[i])
        r = np.sqrt(np.maximum(v, 0)) - 3 ** .5 * h * L
        keep.append(part[r <= target ** .5 + 1e-6])
    total += len(C); K = np.concatenate(keep)
    print('depth', depth, 'cubes', len(C), 'open', len(K), 'least centre value %.4f' % low[0], 'at', low[1], flush=True)
    if not len(K): print('CERTIFIED F >', target, 'cubes', total); break
    if len(K) > 6e6: print('gave up'); break
    h /= 2
    C = (K[:, None, :] + off[None] * h).reshape(-1, 3)
