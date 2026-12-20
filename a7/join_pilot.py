"""Fixed real levels. Compare two individual projections with their simultaneous lift."""

from collections import Counter
from itertools import combinations
from pathlib import Path
from multiprocessing import Pool

from ortools.sat.python import cp_model
from a7.profile_check import read
from a7.projected_lift import lift, lines, sites, example


def joint(levels, D, E, sizes):
    a, b, c, d = levels
    model = cp_model.CpModel()
    v = {}
    for y, z in sites:
        if not (D[y, z] or E[y, z]):
            continue
        for x in levels:
            v[x, y, z] = model.new_bool_var("")
        h = v[b, y, z] + v[c, y, z]
        model.add(v[a, y, z] + h == D[y, z])
        model.add(v[d, y, z] + h == E[y, z])
    for x, n in zip(levels, sizes):
        model.add(sum(v.get((x, y, z), 0) for y, z in sites) == n)
    for line in lines(levels):
        cells = [v[p] for p in line if p in v]
        if len(cells) >= 3:
            model.add(sum(cells) <= 2)
    s = cp_model.CpSolver()
    s.parameters.num_workers = 1
    status = s.solve(model)
    if status == cp_model.INFEASIBLE:
        return False
    assert status == cp_model.OPTIMAL
    pts = [p for p in v if s.value(v[p])]
    assert project(pts, levels) == (D, E, sizes)
    for p, q, r in combinations(pts, 3):
        u, w = [tuple(i - j for i, j in zip(t, p)) for t in (q, r)]
        assert any(u[i] * w[i - 1] != u[i - 1] * w[i] for i in range(3))
    return True


def project(pts, levels):
    D, E = [
        Counter((y, z) for x, y, z in pts if x in t) for t in (levels[:3], levels[1:])
    ]
    sizes = tuple(sum(x == a for x, y, z in pts) for a in levels)
    return D, E, sizes


def compare(pts, levels=(0, 1, 2, 3)):
    D, E, sizes = project(pts, levels)
    overlap = sum((D & E).values()) - sum(sizes[1:3])
    if joint(levels, D, E, sizes):
        return overlap, "joint"
    statuses = [
        lift(t, M, n, seconds=30)
        for t, M, n in [(levels[:3], D, sizes[:3]), (levels[1:], E, sizes[1:])]
    ]
    assert set(statuses) <= {"yes", "INFEASIBLE"}
    return overlap, ("join only" if statuses == ["yes", "yes"] else "single")


if __name__ == "__main__":
    from verify import load

    _, pts = load("results/n7.txt")
    assert compare(pts)[1] == "joint"
    print("box", compare(example(), (0, 2, 4, 1)), flush=True)
    with Pool(6) as pool:
        rows = pool.map(compare, [pts for _, pts in read(Path("a7/profile_masks.txt"))])
    print(Counter(rows))
    print(Counter(status for _, status in rows))
