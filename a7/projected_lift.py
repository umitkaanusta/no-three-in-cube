"""Test fixed labelled slab projections. Run .venv/bin/python -m a7.projected_lift."""

from collections import Counter
from functools import lru_cache
from itertools import combinations, product
from pathlib import Path
from math import gcd
from ortools.sat.python import cp_model

R = range(7)
sites = list(product(R, repeat=2))
triples = list(combinations(R, 3))


@lru_cache(None)
def lines(levels):
    cells = set(product(levels, R, R))
    result = []
    for a, b in combinations(sorted(cells), 2):
        d = tuple(y - x for x, y in zip(a, b))
        g = gcd(*d)
        # The first two available sites can be several lattice steps apart.
        step = tuple(i // g for i in d)
        if any(
            tuple(x + k * y for x, y in zip(a, step)) in cells
            for k in range(-6, g)
            if k
        ):
            continue
        line = [a, b]
        for k in range(g + 1, 7):
            p = tuple(x + k * y for x, y in zip(a, step))
            if p in cells:
                line.append(p)
        if len(line) >= 3:
            result.append(tuple(line))
    return result


def lift(levels, D, sizes, margins=None, seconds=3):
    model = cp_model.CpModel()
    v = {(x, y, z): model.new_bool_var("") for x in levels for y, z in sites if D[y, z]}
    for y, z in sites:
        if D[y, z]:
            model.add(sum(v[x, y, z] for x in levels) == D[y, z])
    for x, n in zip(levels, sizes):
        model.add(sum(v.get((x, y, z), 0) for y, z in sites) == n)
        if margins is not None:
            for i in R:
                model.add(sum(v.get((x, i, j), 0) for j in R) == margins[x, i, None])
                model.add(sum(v.get((x, j, i), 0) for j in R) == margins[x, None, i])
    for line in lines(levels):
        cells = [v[p] for p in line if p in v]
        if len(cells) >= 3:
            model.add(sum(cells) <= 2)
    s = cp_model.CpSolver()
    s.parameters.num_workers = 1
    s.parameters.max_time_in_seconds = seconds
    status = s.solve(model)
    if status in (cp_model.OPTIMAL, cp_model.FEASIBLE):
        pts = [p for p, b in v.items() if s.value(b)]
        assert all(
            len({p for p in pts if p[0] == x}) == n for x, n in zip(levels, sizes)
        )
        assert Counter(p[1:] for p in pts) == D
        for a, b, c in combinations(pts, 3):
            u, w = [tuple(i - j for i, j in zip(p, a)) for p in (b, c)]
            assert any(u[i] * w[i - 1] != u[i - 1] * w[i] for i in range(3))
        return "yes"
    return s.status_name(status)


def example():
    return [
        (i // 49, i // 7 % 7, i % 7)
        for i in map(int, Path("a7/box_ten_example.txt").read_text().split())
    ]


def scan(pts):
    margins = Counter((x, y, None) for x, y, z in pts) + Counter(
        (x, None, z) for x, y, z in pts
    )
    for t in triples:
        D = Counter((y, z) for x, y, z in pts if x in t)
        sizes = tuple(sum(a == x for a, y, z in pts) for x in t)
        yield t, lift(t, D, sizes), lift(t, D, sizes, margins)


def catalogue(n):
    for line in Path(f"build/a7/weave/m{n}").read_text().splitlines():
        D = Counter(dict(zip(sites, map(int, "".join(line.split())))))
        sizes = tuple((n + i) // 3 for i in range(3))
        yield lift((0, 1, 2), D, sizes)


if __name__ == "__main__":
    pts = example()
    assert set(pts) == {(y, z, x) for x, y, z in pts}
    for row in scan(pts):
        print(*row, flush=True)
    for n in range(33, 26, -1):
        print(n, Counter(catalogue(n)), flush=True)
