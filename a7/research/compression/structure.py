"""Structural profile of archived classes: plane profiles, stabilizer, shell, colours.

    python3 a7/research/compression/structure.py [archive]
"""
import sys
from collections import Counter
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "shared"))
from archive import load_archive  # noqa: E402
from canon import G, apply  # noqa: E402

N = 7


def profile(pts):
    prof = [sorted(Counter(p[a] for p in pts).get(i, 0) for i in range(N)) for a in range(3)]
    return prof


def stab(pts):
    s = set(pts)
    return sum(1 for g in G if {apply(g, p, N) for p in s} == s)


def colours(pts):
    return sorted(Counter((p[0] % 2, p[1] % 2, p[2] % 2) for p in pts).values(), reverse=True)


if __name__ == "__main__":
    arch = load_archive()
    rows = []
    for c, line in arch.items():
        src = line.split()[2]
        ov = int(line.split()[1])
        pts = c
        prof = profile(pts)
        M = max(max(x) for x in prof)
        shell = sum(1 for p in pts if 0 in p or N - 1 in p)
        centre = (3, 3, 3) in pts
        rows.append((len(pts), ov, src, M, stab(pts), shell, centre, colours(pts), [x[::-1][:3] for x in prof]))
    for r in sorted(rows):
        print(*r)
    print("max plane counts", Counter((r[0], r[3]) for r in rows))
    print("stabilizers", Counter(r[4] for r in rows))
    print("centre used", sum(r[6] for r in rows))
