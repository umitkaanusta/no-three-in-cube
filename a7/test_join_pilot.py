"""Run .venv/bin/python -m a7.test_join_pilot."""

from itertools import combinations
from pathlib import Path
from a7.check_join import feasible
from a7.join_pilot import joint, project
from a7.order_pilot import possible, sample
from a7.profile_check import read
from a7.projected_lift import example
from verify import load


def test_legal():
    _, pts = load("results/n7.txt")
    for t in combinations(range(7), 4):
        assert feasible(pts, t)
    assert all(sample(pts)[1:])
    t = (0, 1, 2, 3)
    assert joint(t, *project(pts, t))
    # Change both transverse labels. Use a pair with a nonempty overlap.
    t = (2, 1, 3, 0)
    D, E, sizes = project([(x, (y * 3) % 7, (z * 2) % 7) for x, y, z in pts], t)
    h = sum(sizes[1:3])
    assert sum((D & E).values()) > h
    assert possible(D, E, h, t)


def test_negative():
    D, E, sizes = project(example(), (0, 2, 4, 1))
    assert not possible(D, E, sum(sizes[1:3]))
    profiles = [s for _, s in read(Path("a7/profile_masks.txt"))]
    assert not any(feasible(s) for s in profiles)
    assert any(feasible(s, (0, 1, 5, 6)) for s in profiles)


if __name__ == "__main__":
    test_legal()
    test_negative()
    print("passed")
