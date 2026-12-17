#!/usr/bin/env python3
"""Independent checker (stdlib only): verify.py FILE...
File: first line n, then one 'x y z' per line, coordinates in 0..n-1.
Checks every triple by cross product; shares no code with the search."""
import sys
from itertools import combinations

def check(n, pts):
    assert len(set(pts)) == len(pts), "duplicate point"
    assert all(len(p) == 3 and all(0 <= c < n for c in p) for p in pts), "out of range"
    for a, b, c in combinations(pts, 3):
        u = [b[i] - a[i] for i in range(3)]
        v = [c[i] - a[i] for i in range(3)]
        if (u[1]*v[2] == u[2]*v[1] and u[2]*v[0] == u[0]*v[2]
                and u[0]*v[1] == u[1]*v[0]):
            raise AssertionError(f"collinear: {a} {b} {c}")
    return len(pts)

def load(path):
    rows = [tuple(map(int, l.split())) for l in open(path) if l.strip() and l[0] != '#']
    return rows[0][0], rows[1:]

if __name__ == "__main__":
    for f in sys.argv[1:]:
        n, pts = load(f)
        print(f"{f}: OK n={n} points={check(n, pts)}")
