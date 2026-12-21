"""Check in exact arithmetic that whole planes exclude the saved fractional 75.

Run python -m a7.plane 0 1 2 3, then python -m a7.check_plane 0 1 2 3.
The separator is rounded to integers. Every board score is then an integer
below 2^53, so the double precision pricing over all legal boards is exact.
The margin also covers the repair of the rounded moments in TRIPLES.md.
"""

from fractions import Fraction
import sys

import numpy as np

from a7.check_triples import B, K, N, WHERE
from a7.plane import Pricer, orbits


def repair_bound(r, t):
    """The entrywise bound of TRIPLES.md, recomputed from the stored arrays."""
    total = 0
    for a, g in WHERE:
        total += int(np.abs(t[a].sum(axis=1) - K * t[a].diagonal()).sum())
    return -(-total // 6)


def moment(cells, r, t):
    """Numerator of a moment over the common denominator N * B."""
    if not cells:
        return N * B
    if len(cells) == 1:
        return K * B
    if len(cells) == 2:
        return K * int(r[cells])
    a, g = WHERE[cells[0]]
    return K * int(t[a, g[cells[1]], g[cells[2]]])


def check(x0, r, t, bound, pricer):
    label, terms, _ = orbits()
    y = np.load(f"build/a7/planecut{x0}.npz")["y"]
    scale = 2**40 / np.abs(y).max()
    y = [int(v) for v in np.rint(y * scale)]
    weights = np.zeros((50, 50, 50))
    value = slack = 0
    for c, orbit in enumerate(terms):
        for cells in orbit:
            weights[cells + (49,) * (3 - len(cells))] = y[c]
            value += y[c] * moment(tuple(49 * x0 + i for i in cells), r, t)
            if len(cells) == 3:
                slack += abs(y[c])
    # At most 14 points, so at most 1 + 14 + 91 + 364 = 470 terms.
    assert 470 * max(map(abs, y)) < 2**53
    _, scores = pricer(weights)
    best = int(scores.max())
    margin = Fraction(value - slack * K * bound, N * B) - best
    print(f"x={x0} best board {best} margin {float(margin):.6g}", flush=True)
    if margin <= 0:
        raise ValueError("not separated")


def main():
    with np.load("build/a7/triples.npz", allow_pickle=False) as data:
        r, t = data["r"], data["t"]
    bound = repair_bound(r, t)
    print("repair bound", bound, "/", B)
    pricer = Pricer()
    for x0 in map(int, sys.argv[1:] or "0123"):
        check(x0, r, t, bound, pricer)
    print("The saved fractional 75 fails on every tested plane.")


if __name__ == "__main__":
    main()
