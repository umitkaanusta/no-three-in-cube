"""Slab crossover of archived elites (Track B5): seed pool for ils INITS=.

    python3 a7/research/compression/crossover.py COUNT SEED OUT
Child: random cube images of two archive classes A, B; random axis and cut j;
child = A on levels <= j  union  B on levels > j; greedy repair (drop the point
on most violated lines) until legal; written as '#'-index lines.
"""
import random
import sys
from collections import defaultdict
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "shared"))
sys.path.insert(0, str(HERE.parents[2]))
from archive import load_archive  # noqa: E402
from canon import G, apply  # noqa: E402
from model import grid_lines  # noqa: E402
from verify import check  # noqa: E402

N = 7
LINES = [tuple(l) for l in grid_lines(N)]
THRU = defaultdict(list)
for i, l in enumerate(LINES):
    for p in l:
        THRU[p].append(i)


def repair(pts):
    s = set(pts)
    while True:
        bad = [i for i, l in enumerate(LINES) if sum(p in s for p in l) > 2]
        if not bad:
            return s
        score = defaultdict(int)
        for i in bad:
            for p in LINES[i]:
                if p in s:
                    score[p] += 1
        worst = max(score.values())
        s.remove(random.choice([p for p, v in score.items() if v == worst]))


if __name__ == "__main__":
    count, seed, out = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    random.seed(seed)
    import os
    maxov = int(os.environ.get("MAXOV", 99))  # parents with overlap74 <= MAXOV only (leakage control)
    arch = [c for c, line in load_archive().items() if int(line.split()[1]) <= maxov]
    print("parents", len(arch))
    with open(out, "w") as f:
        sizes = []
        for _ in range(count):
            A, B = random.sample(arch, 2)
            ga, gb = random.choice(G), random.choice(G)
            A = [apply(ga, p, N) for p in A]
            B = [apply(gb, p, N) for p in B]
            ax, j = random.randrange(3), random.randrange(1, 6)
            child = [p for p in A if p[ax] <= j] + [p for p in B if p[ax] > j]
            s = repair(child)
            check(N, sorted(s))
            sizes.append(len(s))
            f.write("# " + " ".join(str(a * 49 + b * 7 + c) for a, b, c in sorted(s)) + "\n")
    print("children", count, "mean size %.1f" % (sum(sizes) / len(sizes)), "max", max(sizes))
