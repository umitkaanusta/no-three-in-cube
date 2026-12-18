"""Which line families carry the obstruction? (sampling only)

Anneal (ls.c, no symmetry) with some direction classes of lines dropped. A
class is "needed" if dropping it lets annealing beat the all-lines baseline.
Classes are sorted absolute primitive steps, e.g. (0,0,1) axis, (1,1,1).

    python3 -m a7.line_families N SECONDS SEEDS [drop|keep] [class ...]
    python3 -m a7.line_families 5 20 8 drop          # every class dropped in turn
"""
import os, subprocess, sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from math import gcd

from model import grid_lines

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LS = f"{ROOT}/build/ls"
OUT = f"{ROOT}/build/a7/families"


def classify(n):
    by = defaultdict(list)
    for line in grid_lines(n):
        step = tuple(sorted(abs(a - b) for a, b in zip(line[0], line[1])))
        by[step].append(line)
    return dict(sorted(by.items()))


def run(n, lines, tag, seconds, seeds, temp=0.55):
    os.makedirs(OUT, exist_ok=True)
    path = f"{OUT}/n{n}_{tag}.prob"
    idx = lambda p: (p[0] * n + p[1]) * n + p[2]
    with open(path, "w") as f:
        print(n ** 3, len(lines), file=f)
        print(*([1] * n ** 3), file=f)
        for line in lines:
            print(len(line), *(x for p in line for x in (idx(p), 1)), file=f)

    def one(seed):
        out = subprocess.run(["nice", "-n", "10", LS, path, str(seconds), str(seed), str(temp)],
                             capture_output=True, text=True, check=True).stdout.split("\n")
        cells = list(map(int, out[1].split()))
        return len(cells), cells

    with ThreadPoolExecutor(min(seeds, os.cpu_count() or 4)) as ex:
        res = list(ex.map(one, range(1, seeds + 1)))
    return max(res)


def violations(n, cells, lines):
    s = set(cells)
    idx = lambda p: (p[0] * n + p[1]) * n + p[2]
    return sum(1 for line in lines if sum(idx(p) in s for p in line) > 2)


def main():
    n, seconds, seeds = int(sys.argv[1]), float(sys.argv[2]), int(sys.argv[3])
    mode = sys.argv[4] if len(sys.argv) > 4 else "drop"
    by = classify(n)
    every = [l for ls in by.values() for l in ls]
    print(f"n {n}: {len(every)} lines; classes", {k: len(v) for k, v in by.items()}, flush=True)
    best, cells = run(n, every, "all", seconds, seeds)
    assert violations(n, cells, every) == 0
    print(f"all lines: best {best}", flush=True)
    if mode == "drop":
        for k in by:
            kept = [l for c, ls in by.items() if c != k for l in ls]
            b, cells = run(n, kept, "drop" + "".join(map(str, k)), seconds, seeds)
            per = {c: violations(n, cells, by[c]) for c in by if c == k}
            print(f"drop {k}: best {b} ({b - best:+d}); broken lines of {k}: {per[k]}", flush=True)
    else:
        keep = [tuple(map(int, a)) for a in sys.argv[5:]]
        kept = [l for c in keep for l in by[c]]
        b, cells = run(n, kept, "keep" + "_".join("".join(map(str, k)) for k in keep), seconds, seeds)
        broken = {c: violations(n, cells, by[c]) for c in by if c not in keep}
        print(f"keep {keep}: best {b} ({b - best:+d}); broken by class {broken}", flush=True)


if __name__ == "__main__":
    main()
