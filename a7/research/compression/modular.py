"""Level-set imbalance of linear forms mod 7 (projective directions of F_7^3).

For each of the 57 directions L (normalized: first nonzero coefficient 1) compute
N_c = #{p in S : L(p) = c mod 7}, c = 0..6, and V(L) = sum_c (N_c - |S|/7)^2.
Report, for archive vs controls, the top directions and their level counts.
"""
import random
import sys
from collections import Counter
from itertools import product
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "shared"))
sys.path.insert(0, str(HERE))
from archive import load_archive  # noqa: E402
from approx_sym import shuffled  # noqa: E402

DIRS = [d for d in product(range(7), repeat=3) if d != (0, 0, 0) and d[next(i for i in range(3) if d[i])] == 1]
assert len(DIRS) == 57


def levels(pts, d):
    c = [0] * 7
    for p in pts:
        c[(d[0] * p[0] + d[1] * p[1] + d[2] * p[2]) % 7] += 1
    return c


def V(pts, d):
    m = len(pts) / 7
    return sum((x - m) ** 2 for x in levels(pts, d))


def kind(d):
    return tuple(sorted(min(x, 7 - x) for x in d))


if __name__ == "__main__":
    rng = random.Random(3)
    arch = load_archive()
    top = Counter()
    ctop = Counter()
    vmax, cmax = [], []
    for c, line in arch.items():
        best = max(DIRS, key=lambda d: V(c, d))
        top[kind(best)] += 1
        vmax.append(V(c, best))
        for _ in range(5):
            s = shuffled(c, rng)
            b = max(DIRS, key=lambda d: V(s, d))
            ctop[kind(b)] += 1
            cmax.append(V(s, b))
    print("archive best-direction kinds", top.most_common(6), "mean maxV %.1f" % (sum(vmax) / len(vmax)))
    print("control best-direction kinds", ctop.most_common(6), "mean maxV %.1f" % (sum(cmax) / len(cmax)))
    print("direction kinds available:", Counter(kind(d) for d in DIRS))
    w = [c for c, line in arch.items() if line.split()[2] == "saved74"][0]
    for d in sorted(DIRS, key=lambda d: -V(w, d))[:6]:
        print("74:", d, levels(w, d), "V=%.1f" % V(w, d))
