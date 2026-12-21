"""Exact check of the pair-and-size inequality of ../BRIDGES.md, Section 4.

    build/a7/research/venv/bin/python a7/research/bridges/plane_cut.py     # from the repository root, needs build/a7/triples.npz

plane_cut.txt holds integers: constant, coefficient of n, then y_c and z_c for the pair orbits c of the
7 x 7 board. For a board with n cells and q_c pairs in orbit c the score is
const + a n + sum_c (y_c + n z_c) q_c. All legal boards are scored in exact integers.
"""
import sys
from fractions import Fraction
from itertools import combinations
import numpy as np
sys.path.insert(0, '.')
from a7.check_plane import moment, repair_bound  # noqa: E402
from a7.check_triples import B, N  # noqa: E402
from a7.plane import Pricer  # noqa: E402

grid = np.arange(49).reshape(7, 7)
square = [g[::u, ::v].ravel().tolist() for g in (grid, grid.T) for u in (1, -1) for v in (1, -1)]
orbit = {}
for a in range(49):
    for b in range(a):
        orbit.setdefault(min(tuple(sorted((g[a], g[b]))) for g in square), len(orbit))
cls = {(b, a): orbit[min(tuple(sorted((g[a], g[b]))) for g in square)] for a in range(49) for b in range(a)}
Y = [int(v) for v in open('a7/research/bridges/plane_cut.txt').read().split()]
K = len(orbit)
assert len(Y) == 2 + 2 * K
y, z = Y[2:2 + K], Y[2 + K:]

w = np.zeros((50, 50, 50))
w[49, 49, 49] = Y[0]
w[np.arange(49), 49, 49] = Y[1]
for i, j in combinations(range(49), 2):
    w[i, j, 49] = y[cls[i, j]] + 2 * z[cls[i, j]]
for i, j, k in combinations(range(49), 3):
    w[i, j, k] = z[cls[i, j]] + z[cls[i, k]] + z[cls[j, k]]
top = int(Pricer()(w, threads=4)[1].max())

with np.load('build/a7/triples.npz') as data:
    r, t = data['r'], data['t']
total, weight = 0, 0
for i, j, k in np.argwhere(w):
    cells = tuple(int(147 + c) for c in (i, j, k) if c < 49)        # the plane x = 3
    total += int(w[i, j, k]) * moment(cells, r, t)
    weight += abs(int(w[i, j, k])) if len(cells) == 3 else 0
# As in check_plane.py, the exact repair moves each triple by at most the bound over B.
value = Fraction(total - weight * 75 * repair_bound(r, t), N * B)
print('largest score of a legal board', top, '| fractional 75 scores at least', float(value))
assert value > top
