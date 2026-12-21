"""Solver-free necessary test for two projected slabs with disjoint outer boards."""

from itertools import permutations, combinations
from collections import Counter
from pathlib import Path
import numpy as np

R = range(7)
orders = np.array([p for p in permutations(R) if p[0] < p[-1]], dtype=np.int16)
points = [(i, j) for i in R for j in R]


def legal_orders(boards):
    # Delete pairs of permutations that make a triple collinear.
    rows, cols = np.indices((len(orders), len(orders)), dtype=np.int32)
    rows, cols = rows.ravel(), cols.ravel()
    for board in boards:
        for a, b, c in combinations(sorted(board), 3):
            if len({a[0], b[0], c[0]}) < 3 or len({a[1], b[1], c[1]}) < 3:
                continue  # axis caps checked separately
            x, y = orders[:, a[0]], orders[:, a[1]]
            u, v = orders[:, b[0]] - x, orders[:, b[1]] - y
            w, z = orders[:, c[0]] - x, orders[:, c[1]] - y
            ok = u[rows] * z[cols] != w[rows] * v[cols]
            rows, cols = rows[ok], cols[ok]
    return list(zip(rows.tolist(), cols.tolist()))


def lines():
    seen = set()
    for (a, b), (c, d) in combinations(points, 2):
        L = tuple((i, j) for i, j in points if (i - a) * (d - b) == (j - b) * (c - a))
        if len(L) >= 3:
            seen.add(L)
    return sorted(seen)


def check(pts):
    boards = [Counter((y, z) for x, y, z in pts if x == i) for i in R]
    assert all(
        max(Counter(p[k] for p in b).values()) <= 2 for b in boards for k in (0, 1)
    )
    D, E = [boards[2] + boards[4] + boards[i] for i in (0, 1)]
    return obstruction(D, E, 20)


def obstruction(D, E, shared_size):
    # Only the two projections and the combined size of the common planes.
    H = D & E
    assert sum(H.values()) == shared_size
    pairs = legal_orders([D - H, E - H])
    L = lines()
    scores = []
    for i, j in pairs:
        r, c = orders[i], orders[j]
        M = {(r[y], c[z]): n for (y, z), n in H.items()}
        scores.append(max(sum(M.get(p, 0) for p in line) for line in L))
    print("outer orders", len(pairs), "maximum line loads", Counter(scores))
    return all(n > 4 for n in scores)


if __name__ == "__main__":
    assert check(
        [
            (i // 49, i // 7 % 7, i % 7)
            for i in map(int, Path("a7/box_ten_example.txt").read_text().split())
        ]
    )
