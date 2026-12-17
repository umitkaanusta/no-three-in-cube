#!/usr/bin/env python3
"""Turn the best results for n = 7 to 11 into witness files.

Each file name gives n, the number of points, and the set's full symmetry, which is worked out
from the points themselves: n9_117_c05_ord2_ls.txt has symmetry class 5, of order 2.
"""
import glob
import os

from model import apply, conjugate, cube_group, inverses, subgroup_classes
from verify import check, load

FOUND_ON = "17 Dec 2026"


def full_symmetry(n, points):
    """Every symmetry of the cube that leaves the set unchanged."""
    return frozenset(g for g in cube_group() if {apply(g, p, n) for p in points} == points)


def class_number(group):
    inverse = inverses()
    versions = {conjugate(group, g, inverse) for g in cube_group()}
    return next(c for c, other in enumerate(subgroup_classes()) if other in versions)


def main():
    for size in range(7, 12):
        n, points = load(f"results/n{size}.txt")
        count = check(n, points)
        group = full_symmetry(n, set(points))
        c = class_number(group)

        for old in glob.glob(f"witnesses/n{n}_*.txt"):
            os.remove(old)
        path = f"witnesses/n{n}_{count}_c{c:02d}_ord{len(group)}_ls.txt"
        with open(path, "w") as f:
            print(f"# OEIS A399138: n={n}, {count} points, no three collinear", file=f)
            print(f"# full symmetry: class c{c:02d} (numbering of model.py), order {len(group)}", file=f)
            print(f"# found by annealed local search on symmetry orbits (ls.c, run.py), {FOUND_ON}", file=f)
            print(f"# first data line: n; then one point 'x y z' per line, coordinates 0..{n - 1}", file=f)
            print(n, file=f)
            for point in sorted(points):
                print(*point, file=f)
        print(path)


if __name__ == "__main__":
    main()
