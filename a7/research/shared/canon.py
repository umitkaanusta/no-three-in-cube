"""Canonical forms under the 48 cube symmetries, overlaps with the saved 74.

    python3 a7/research/shared/canon.py classes n FILE...   # distinct classes, sizes, overlap with results/n7.txt
"""
import sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "a7/research/shared"))
from model import cube_group, apply  # noqa: E402
from sets import parse, points  # noqa: E402
from verify import load, check  # noqa: E402

G = cube_group()


def canon(n, pts):
    return min(tuple(sorted(apply(g, p, n) for p in pts)) for g in G)


def images(n, pts):
    return [frozenset(apply(g, p, n) for p in pts) for g in G]


def max_overlap(n, pts, ref_images):
    s = set(pts)
    return max(len(s & im) for im in ref_images)


if __name__ == "__main__":
    if sys.argv[1] == "classes":
        n = int(sys.argv[2])
        _, w = load(str(ROOT / "results/n7.txt"))
        wim = images(n, w)
        seen = {}
        for f in sys.argv[3:]:
            for ids in parse(f):
                pts = points(n, ids)
                check(n, pts)
                c = canon(n, pts)
                seen.setdefault(c, 0)
                seen[c] += 1
        for c, k in sorted(seen.items(), key=lambda t: -t[1]):
            print(len(c), "hits", k, "overlap74", max_overlap(n, c, wim))
        print(len(seen), "classes")
