"""Pair moments (Lasserre level 2) plus exact coordinate-plane distributions.

Variables: the moment matrix M = [[1, x^T], [x, Y]] is PSD, with Y_pp = x_p.
* Every coordinate plane has a distribution over its legal n x n boards whose
  cell and pair marginals equal x and Y on that plane (boards are priced in
  by column generation, or all listed with --full).
* Every line leaving the coordinate planes has sum x <= 2, and the same
  constraint multiplied by x_p and by 1 - x_p for each of its points.
* 0 <= Y_pq <= x_p and x_p + x_q - Y_pq <= 1.
--noplanes drops the plane distributions and puts every line in the
linear part instead (the plain pair model). Prints the upper bound.

    venv/bin/python a7/lasserre_planes.py N [--full] [--noplanes]
"""
import sys, time
from itertools import combinations
from math import gcd
import numpy as np
import cvxpy as cp

sys.path.insert(0, __file__.rsplit("/", 2)[0])
from model import grid_lines

n = int(sys.argv[1]); FULL = "--full" in sys.argv; NOPLANES = "--noplanes" in sys.argv
N = n ** 3
cid = lambda p: (p[0] * n + p[1]) * n + p[2]


def boards(n):
    """All no-three-in-line subsets of the n x n grid, as 0/1 rows over cells u*n+v."""
    cells = [(u, v) for u in range(n) for v in range(n)]
    out, chosen = [], []
    def col(a, b, c): return (b[0] - a[0]) * (c[1] - a[1]) == (b[1] - a[1]) * (c[0] - a[0])
    def rec(i):
        if i == len(cells):
            row = np.zeros(n * n, np.int8)
            for c in chosen: row[c[0] * n + c[1]] = 1
            out.append(row); return
        rec(i + 1)
        c = cells[i]
        if any(col(a, b, c) for a, b in combinations(chosen, 2)): return
        chosen.append(c); rec(i + 1); chosen.pop()
    rec(0)
    return np.array(out)


lines = grid_lines(n)
inplane = lambda L: any(L[0][d] == L[1][d] for d in range(3))
oblique = [L for L in lines if not inplane(L)] if not NOPLANES else lines
planes = []  # global cell ids of each plane, in local order u*n+v
for d in range(3):
    for a in range(n):
        g = []
        for u in range(n):
            for v in range(n):
                p = [u, v]; p.insert(d, a); g.append(cid(p))
        planes.append(np.array(g))
lpairs = list(combinations(range(n * n), 2))
B = boards(n) if not NOPLANES else None
if B is not None: print(f"n {n}: {len(B)} legal boards, {len(planes)} planes, {len(oblique)} oblique lines", flush=True)


def pairfeat(rows):  # rows: boards x n^2 -> boards x pairs (both cells in board)
    i = np.array([a for a, b in lpairs]); j = np.array([b for a, b in lpairs])
    return (rows[:, i] & rows[:, j]).astype(float)


cols = [[np.zeros(n * n, np.int8)] for _ in planes]  # start with the empty board
if FULL: cols = [list(B) for _ in planes]
# --seed FILE: start every plane with the slices of known legal sets (lines whose
# three-digit tokens are points xyz), so consistent columns exist from the start.
if "--seed" in sys.argv:
    for line in open(sys.argv[sys.argv.index("--seed") + 1]):
        pts = {cid(tuple(map(int, t))) for t in line.split() if len(t) == 3 and t.isdigit()}
        for k, g in enumerate(planes):
            cols[k].append(np.array([1 if c in pts else 0 for c in g], np.int8))
    cols = [list({r.tobytes(): r for r in c}.values()) for c in cols]


def solve():
    M = cp.Variable((N + 1, N + 1), PSD=True)
    x = M[0, 1:]; Y = M[1:, 1:]
    vecY = cp.vec(Y, order="F")
    cons = [M[0, 0] == 1, cp.diag(Y) == x, Y >= 0]
    xc = cp.reshape(x, (N, 1), order="F"); xr = cp.reshape(x, (1, N), order="F")
    one = np.ones((1, N))
    cons += [Y <= xc @ one, xc @ one + (xc @ one).T - Y <= 1]
    for L in oblique:
        ids = [cid(p) for p in L]
        cons.append(sum(x[i] for i in ids) <= 2)
        for i in ids:
            others = [j for j in ids if j != i]
            cons.append(sum(Y[i, j] for j in others) <= x[i])
            cons.append(sum(x[j] - Y[i, j] for j in others) <= 2 * (1 - x[i]))
    duals = []
    if not NOPLANES:
        for k, g in enumerate(planes):
            R = np.array(cols[k])
            lam = cp.Variable(len(R), nonneg=True)
            c1 = cp.sum(lam) == 1
            c2 = R.T.astype(float) @ lam == x[g]
            gi = np.array([g[a] for a, b in lpairs]); gj = np.array([g[b] for a, b in lpairs])
            c3 = pairfeat(R).T @ lam == vecY[gi + gj * N]
            cons += [c1, c2, c3]
            duals.append((c1, c2, c3))
    prob = cp.Problem(cp.Maximize(cp.sum(x)), cons)
    prob.solve(solver=cp.CLARABEL)
    return prob, duals


t0 = time.time(); it = 0
while True:
    prob, duals = solve(); it += 1
    if NOPLANES or FULL:
        break
    added = 0
    for k, (c1, c2, c3) in enumerate(duals):
        # Reduced value of a board under this sign convention; a board in use scores ~0.
        s = -float(c1.dual_value) - B @ np.asarray(c2.dual_value) - pairfeat(B) @ np.asarray(c3.dual_value)
        R = np.array(cols[k])
        cur = -float(c1.dual_value) - R @ np.asarray(c2.dual_value) - pairfeat(R) @ np.asarray(c3.dual_value)
        if k == 0 and it == 1: print(f"  sign check: current columns score max {cur.max():.2e}", flush=True)
        top = np.argsort(s)[::-1][:30]
        for j in top:
            if s[j] > 1e-6 * max(1, abs(prob.value)):
                cols[k].append(B[j]); added += 1
    print(f"it {it} bound {prob.value:.5f} added {added} cols {sum(map(len, cols))} {time.time() - t0:.0f}s", flush=True)
    if not added: break
print(f"FINAL n {n} {'noplanes' if NOPLANES else 'full' if FULL else 'colgen'} bound {prob.value:.5f} status {prob.status}")
