#!/usr/bin/env python3
"""Check that no three points of a set lie on a line.

    python3 verify.py FILE...

Standard library only; shares no code with the search. In a file, lines starting with '#' are
comments, the next line is n, and each line after that is a point 'x y z' with coordinates
0 .. n-1.
"""
import sys
from itertools import combinations


def collinear(a, b, c):
    """Three points are on one line exactly when (b - a) x (c - a), the cross product, is zero."""
    ux, uy, uz = b[0] - a[0], b[1] - a[1], b[2] - a[2]
    vx, vy, vz = c[0] - a[0], c[1] - a[1], c[2] - a[2]
    return (uy * vz - uz * vy, uz * vx - ux * vz, ux * vy - uy * vx) == (0, 0, 0)


def check(n, points):
    """Return the number of points, or raise ValueError if the set is not valid."""
    if len(set(points)) != len(points):
        raise ValueError("a point is repeated")
    for p in points:
        if len(p) != 3 or not all(0 <= c < n for c in p):
            raise ValueError(f"not in the grid: {p}")
    for a, b, c in combinations(points, 3):
        if collinear(a, b, c):
            raise ValueError(f"on one line: {a} {b} {c}")
    return len(points)


def load(path):
    """Read a file and return (n, points)."""
    with open(path) as f:
        rows = [tuple(map(int, line.split()))
                for line in f if line.strip() and not line.startswith("#")]
    return rows[0][0], rows[1:]


if __name__ == "__main__":
    for path in sys.argv[1:]:
        n, points = load(path)
        print(f"{path}: OK n={n} points={check(n, points)}")
