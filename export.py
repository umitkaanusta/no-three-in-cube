#!/usr/bin/env python3
"""export.py: turn results/n*.txt (n >= 7) into witness files with provenance headers,
computing each configuration's full symmetry group directly from its points."""
import glob, os
from model import apply, cube_group, subgroup_classes, mul
from verify import load, check
E = cube_group(); G = subgroup_classes()
inv = {a: b for a in E for b in E if mul(a, b) == ((0,1,2),(1,1,1))}
for n in range(7, 13):
    n, pts = load(f"results/n{n}.txt"); m = check(n, pts); S = set(pts)
    st = frozenset(g for g in E if {apply(g, p, n) for p in S} == S)
    c = next(i for i, H in enumerate(G) if any(frozenset(mul(mul(g,h),inv[g]) for h in H) == st for g in E))
    for old in glob.glob(f"witnesses/n{n}_*.txt"): os.remove(old)
    f = f"witnesses/n{n}_{m}_c{c:02d}_ord{len(st)}_ls.txt"
    with open(f, "w") as h:
        print(f"# OEIS A399138: n={n}, {m} points, no three collinear", file=h)
        print(f"# full symmetry: class c{c:02d} (numbering of model.py), order {len(st)}", file=h)
        print("# found by annealed local search on symmetry orbits (ls.c, run.py), 17 Dec 2026", file=h)
        print(f"# first data line: n; then one point 'x y z' per line, coordinates 0..{n-1}", file=h)
        print(n, file=h)
        for p in sorted(pts): print(*p, file=h)
    print(f)
