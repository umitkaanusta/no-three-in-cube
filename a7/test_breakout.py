"""Run and check fixed-cardinality breakout walks, with one worker per launch."""

from itertools import combinations
from pathlib import Path
from random import Random
from subprocess import check_output
from model import grid_lines
from verify import check, collinear

root = Path("build/a7/breakout")


def walk(n, k, seed, t, steps=1000000):
    lines = grid_lines(n)
    rows = [[n**3, k, len(lines)]]
    rows.extend(
        [len(line), *(n * n * x + n * y + z for x, y, z in line)] for line in lines
    )
    rows.append(Random(seed).sample(range(n**3), k))
    data = "".join(" ".join(map(str, r)) + "\n" for r in rows)
    log = check_output(
        [root / "w", str(steps), str(seed), str(t)], input=data, text=True
    )
    (root / f"walk-{n}-{k}-{seed}-{t}").write_text(log)
    step, excess, *ids = map(int, log.splitlines()[-1].split())
    pts = [(i // n // n, i // n % n, i % n) for i in ids]
    assert len(set(pts)) == k
    # Count excesses independently by recovering maximal lines from triples.
    bad = set()
    for a, b, c in combinations(pts, 3):
        if collinear(a, b, c):
            bad.add(tuple(p for p in pts if collinear(a, b, p)))
    assert sum(len(line) - 2 for line in bad) == excess
    if not excess:
        assert check(n, pts) == k
    print(n, k, seed, t, step, excess, flush=True)
    return excess


if __name__ == "__main__":
    import sys

    if len(sys.argv) > 1:
        walk(*map(int, sys.argv[1:]))
    else:
        for n, k in [(5, 40), (6, 64), (7, 75)]:
            for t in [0, 6, 24]:
                walk(n, k, 97, t)
