"""Run .venv/bin/python -m a7.test_slab_join from repository root."""

from collections import Counter
from pathlib import Path
from a7.projected_lift import example, lift
from a7.slab_join import check, obstruction


def test_join():
    pts = example()
    assert check(pts)
    for i, rows, cols in [(0, "0416253", "1264530"), (1, "1542306", "0315426")]:
        t = (i, 2, 4)
        D = Counter((int(rows[y]), int(cols[z])) for x, y, z in pts if x in t)
        sizes = tuple(sum(x == a for x, y, z in pts) for a in t)
        assert lift(t, D, sizes, seconds=10) == "yes"


def test_witness():
    lines = Path("witnesses/n7_74_c05_ord2_ls.txt").read_text().splitlines()
    pts = [
        tuple(map(int, line.split()))
        for line in lines
        if not line.startswith("#") and len(line.split()) == 3
    ]
    assert len(pts) == 74
    H = Counter((y, z) for x, y, z in pts if x in (0, 1))
    D, E = [H + Counter((y, z) for x, y, z in pts if x == i) for i in (2, 3)]
    assert not obstruction(D, E, sum(H.values()))


if __name__ == "__main__":
    test_join()
    test_witness()
