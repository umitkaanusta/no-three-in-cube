"""Can one distribution on legal boards realize all moments of a whole plane?

Run python -m a7.plane [x] with SciPy after generating the triple certificate.
The distance from the target to the convex hull of legal boards is minimized
by column generation. Every round prices all 101,612,896 legal boards.
"""

from itertools import combinations, product
from pathlib import Path
import ctypes as ct
import subprocess
import sys
import time

import numpy as np
import scipy.linalg as la

from a7.check_triples import B
from a7.four import target

LEGAL = 101612896


def orbits():
    grid = np.arange(49).reshape(7, 7)
    group = [
        g[::u, ::v].ravel().tolist()
        for g in (grid, grid.T)
        for u, v in product((1, -1), repeat=2)
    ]
    label = np.zeros((50, 50, 50), dtype=np.int64)
    seen, terms = {}, []
    for n in range(4):
        for cells in combinations(range(49), n):
            if cells not in seen:
                orbit = {tuple(sorted(g[i] for i in cells)) for g in group}
                seen.update((c, len(terms)) for c in orbit)
                terms.append(orbit)
            label[cells + (49,) * (3 - n)] = seen[cells]
    return label, terms, group


class Pricer:
    def __init__(self):
        out = Path("build/a7/pricelib.so")
        subprocess.run(
            ["clang++", "-O3", "-mcpu=native", "-std=c++17", "-shared", "-fPIC"]
            + ["-pthread", "a7/pricelib.cpp", "-o", str(out)],
            check=True,
        )
        self.lib = ct.CDLL(str(out.resolve()))
        self.lib.price.restype = ct.c_longlong

    def __call__(self, weights, keep=12, threads=10):
        size = 29 * 29 * keep
        boards, scores = np.zeros(size, np.uint64), np.zeros(size)
        leaves = ct.c_longlong()
        w = np.ascontiguousarray(weights, dtype=np.float64)
        ptr = lambda a: a.ctypes.data_as(ct.c_void_p)
        n = self.lib.price(
            ptr(w), keep, threads, ptr(boards), ptr(scores), ct.byref(leaves)
        )
        assert leaves.value == LEGAL
        return boards[:n], scores[:n]


def columns(boards, label, size):
    out = np.zeros((size, len(boards)))
    for c, b in enumerate(boards):
        p = [i for i in range(49) if int(b) >> i & 1]
        i = [q + (49,) * (3 - n) for n in range(4) for q in combinations(p, n)]
        out[:, c] = np.bincount(label[tuple(np.array(i).T)], minlength=size)
    return out


def canonical(boards, group):
    cells = (boards[:, None] >> np.arange(49, dtype=np.uint64)) & np.uint64(1)
    power = np.uint64(1) << np.arange(49, dtype=np.uint64)
    return np.unique(np.min([(cells[:, g] * power).sum(1) for g in group], axis=0))


def nnls(g, h, x):
    """Minimize x'gx/2 - h'x over x >= 0 by an active set method."""
    on = x > 0
    while True:
        while True:
            ids = np.flatnonzero(on)
            c = la.cho_factor(g[np.ix_(ids, ids)], check_finite=False)
            z = la.cho_solve(c, h[ids], check_finite=False)
            if len(z) == 0 or z.min() > 0:
                break
            bad = z <= 0
            old = x[ids]
            step = np.min(old[bad] / np.maximum(old[bad] - z[bad], 1e-300))
            new = old + step * (z - old)
            new[bad & (new <= 1e-14)] = 0
            x[ids] = new
            on[ids[new <= 0]] = False
        x[:] = 0
        x[ids] = z
        grad = h - g @ x
        grad[on] = 0
        add = np.flatnonzero(grad > 1e-10)
        if not len(add):
            return x
        add = add[np.argsort(grad[add])[-60:]]
        on[add] = True
        x[add] = 1e-13


def solve(x0, r, t, rounds=400, limit=1e-9):
    label, terms, group = orbits()
    goal = target(range(7), x0, terms, r, t)
    # Scale each orbit sum so that its typical size is comparable.
    scale = 1 / np.sqrt([max(len(o), 1) for o in terms])
    scale[0] = 3
    pricer = Pricer()
    b = goal * scale
    boards = np.array([], dtype=np.uint64)
    a = np.zeros((len(b), 0))
    x = np.zeros(0)
    start = time.time()
    for it in range(rounds):
        res = b - a @ x
        error = np.abs(res / scale).max()
        y = res * scale
        w = np.zeros((50, 50, 50))
        cells = np.array(
            [c + (49,) * (3 - len(c)) for o in terms for c in o], dtype=int
        )
        idx = tuple(cells.T)
        w[idx] = y[label[idx]]
        new, scores = pricer(w)
        gap = goal @ y - scores.max()
        print(
            f"x={x0} round {it} cols {len(boards)} used {(x > 0).sum()} "
            f"dist {np.linalg.norm(res):.3e} max {error:.3e} "
            f"gap {gap:.3e} t {time.time() - start:.0f}",
            flush=True,
        )
        if error < limit:
            print("FEASIBLE numerically", x0, flush=True)
            np.savez(f"build/a7/plane{x0}.npz", boards=boards[x > 0], x=x[x > 0])
            return True
        if gap > 1e-9:
            print("SEPARATED", x0, "relative gap", gap / (goal @ y), flush=True)
            np.savez(f"build/a7/planecut{x0}.npz", y=y, goal=goal)
            return False
        new = new[scores > 0]
        order = np.argsort(-scores[scores > 0])[:3000]
        new = np.setdiff1d(canonical(new[order], group), boards)
        if not len(new):
            print("STALLED: no new column", flush=True)
            return None
        keep = x > 0 if len(boards) > 5000 else np.ones(len(x), bool)
        boards = np.r_[boards[keep], new]
        a = np.hstack((a[:, keep], columns(new, label, len(b)) * scale[:, None]))
        x = np.r_[x[keep], np.zeros(len(new))]
        g = a.T @ a
        g[np.diag_indices(len(g))] += 1e-11
        x = nnls(g, a.T @ b, x)
    raise RuntimeError("round limit")


if __name__ == "__main__":
    with np.load("build/a7/triples.npz", allow_pickle=False) as data:
        r, t = data["r"] / B, data["t"] / B
    for x0 in map(int, sys.argv[1:] or ["3"]):
        solve(x0, r, t)
