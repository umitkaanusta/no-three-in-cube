"""Approximate symmetry of archived classes versus profile-matched random controls.

For each class S: max over the 47 nonidentity cube symmetries g of |S ∩ g(S)|.
Control: random sets with the same three plane-size profiles is hard to sample
exactly; we use random sets of equal size avoiding the centre, plus random
x-plane-profile-preserving shuffles (permute points within each x plane).
"""
import random
import sys
from collections import Counter
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "shared"))
from archive import load_archive  # noqa: E402
from canon import G, apply  # noqa: E402

N = 7
ID = ((0, 1, 2), (1, 1, 1))


def best_overlap(pts):
    s = set(pts)
    return max((len(s & {apply(g, p, N) for p in s}), g) for g in G if g != ID)


def shuffled(pts, rng):
    out = set()
    for x in range(N):
        k = sum(1 for p in pts if p[0] == x)
        cells = [(x, y, z) for y in range(N) for z in range(N)]
        out.update(rng.sample(cells, k))
    return out


if __name__ == "__main__":
    rng = random.Random(1)
    arch = load_archive()
    real = Counter()
    ctrl = Counter()
    rows = []
    for c, line in arch.items():
        ov, g = best_overlap(c)
        real[ov] += 1
        rows.append((len(c), line.split()[1], ov, g))
        for _ in range(5):
            ctrl[best_overlap(shuffled(c, rng))[0]] += 1
    for r in sorted(rows)[-5:]:
        print(r)
    print("archive max self-overlap distribution:", sorted(real.items()))
    print("control (x-profile shuffles, 5 per class):", sorted(ctrl.items()))
