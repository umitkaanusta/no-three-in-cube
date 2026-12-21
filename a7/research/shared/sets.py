"""Shared helpers: convert solver index lists to verify.py files and check them.

    python3 a7/research/shared/sets.py check n LOG     # check every FOUND line / '#' line in LOG
"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
from verify import check  # noqa: E402


def points(n, ids):
    return [(i // (n * n), i // n % n, i % n) for i in ids]


def parse(path):
    out = []
    for line in open(path):
        if line.startswith("FOUND"):
            out.append([int(t) for t in line.split(":", 1)[1].split()])
        elif line.startswith("#") and line[1:].strip() and all(t.isdigit() for t in line[1:].split()):
            out.append([int(t) for t in line[1:].split()])
    return out


def write(path, n, pts, comment=""):
    with open(path, "w") as f:
        if comment:
            f.write(f"# {comment}\n")
        f.write(f"{n}\n")
        for p in sorted(pts):
            f.write("%d %d %d\n" % p)


if __name__ == "__main__":
    if sys.argv[1] == "check":
        n = int(sys.argv[2])
        sets = parse(sys.argv[3])
        sizes = [check(n, points(n, s)) for s in sets]
        print(f"{len(sets)} sets OK, sizes {sorted(set(sizes))}")
