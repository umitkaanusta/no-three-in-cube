"""Measure when partial projections become impossible, using fixed site orders."""

from collections import Counter
from itertools import product
from pathlib import Path
from statistics import median
from a7.check_join import choices, search
from a7.profile_check import read
from verify import load


def threshold(pts, order):
    levels = (0, 1, 2, 3)
    D, E = [
        Counter((y, z) for x, y, z in pts if x in t) for t in (levels[:3], levels[1:])
    ]
    groups = [
        choices(levels, y, z, D[y, z], E[y, z]) if D[y, z] + E[y, z] else None
        for y, z in order
    ]

    def fits(k):
        return search(sorted(filter(None, groups[:k]), key=len))

    lo, hi = 0, 50
    while hi > lo + 1:
        mid = (lo + hi) // 2
        if fits(mid):
            lo = mid
        else:
            hi = mid
    return hi


if __name__ == "__main__":
    pts = [s for _, s in read(Path("a7/profile_masks.txt"))]
    _, w = load("results/n7.txt")
    sites = list(product(range(7), repeat=2))
    for name, order in [
        ("rows", sites),
        ("centre", sorted(sites, key=lambda p: sum((x - 3) ** 2 for x in p))),
        ("edges", sorted(sites, key=lambda p: -sum((x - 3) ** 2 for x in p))),
    ]:
        assert threshold(w, order) == 50
        counts = [threshold(s, order) for s in pts]
        print(
            name,
            min(counts),
            median(counts),
            max(counts),
            [sum(k <= n for k in counts) for n in range(7, 50, 7)],
            flush=True,
        )


def row_catalogue():
    """One representative for each distinct (D,E) from six points at y=0."""
    from itertools import combinations
    from a7.check_join import incidence

    masks = incidence((0, 1, 2, 3))
    rows = {}
    for row in combinations(product(range(4), range(7)), 6):
        once = twice = 0
        code = 0
        for x, z in row:
            m = masks[x, 0, z]
            if twice & m:
                break
            twice |= once & m
            once |= m
            code += (1 if x == 0 else 3 if x == 3 else 4) * 9**z
        else:
            rows.setdefault(code, row)
    return list(rows.values())


def volume(seed=97, trials=1000000):
    from random import Random
    from a7.check_join import incidence

    rng = Random(seed)
    masks = incidence((0, 1, 2, 3))
    rows = row_catalogue()
    print("distinct rows", len(rows), flush=True)
    table = []
    for y in range(4):
        options = []
        for row in rows:
            once = twice = 0
            for x, z in row:
                m = masks[x, y, z]
                twice |= once & m
                once |= m
            options.append((once, twice))
        table.append(options)
    passed = [0] * 4
    for _ in range(trials):
        once = twice = 0
        for i, options in enumerate(table):
            u, v = rng.choice(options)
            if once & v or twice & u:
                break
            twice |= v | once & u
            once |= u
            passed[i] += 1
    print(passed, [n / trials * len(rows) ** (i + 1) for i, n in enumerate(passed)])
