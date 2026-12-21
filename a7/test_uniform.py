"""Compare the uniform solver against independent side-five rectangle search."""

from collections import Counter
from subprocess import check_output
from a7.test_rectangles import orbit, search
from verify import check


def run(stride, offset):
    lines = check_output(
        ["build/a7/upper84/u5", "8", str(stride), str(offset)], text=True
    ).splitlines()
    assert lines[-1].startswith(f"DONE 5 8 shard {offset}/{stride} ")
    sets = set()
    for line in lines[:-1]:
        tag, *coords = line.split()
        s = tuple(tuple(map(int, p)) for p in coords)
        assert tag == "SET" and check(5, s) == 40
        sets.update(orbit(s))
    return sets


def test_uniform():
    ref = set()
    for s in search(40, 2):
        if all(max(Counter(p[i] for p in s).values()) == 8 for i in range(3)):
            ref.update(orbit(s))
    assert ref and run(1, 0) == ref
    assert set().union(*(run(3, i) for i in range(3))) == ref
    print(len(ref), "uniform side-five sets")


if __name__ == "__main__":
    test_uniform()
