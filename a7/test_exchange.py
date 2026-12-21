"""Positive and negative exchange controls, plus input for distance.cpp."""

from itertools import product, combinations
from pathlib import Path
from subprocess import check_output
from tempfile import TemporaryDirectory
from a7.check_exchange import run
from model import grid_lines
from verify import load, check

root = Path("build/a7/upper84")


def problem(n, w):
    pts = w + sorted(set(product(range(n), repeat=3)) - set(w))
    idx = {p: i for i, p in enumerate(pts)}
    lines = grid_lines(n)
    rows = [[len(w), len(pts) - len(w), len(lines)]]
    rows.extend([len(line), *(idx[p] for p in line)] for line in lines)
    return "".join(" ".join(map(str, r)) + "\n" for r in rows)


def test():
    n, w = load("results/n7.txt")
    (root / "lines").write_text(problem(n, w))
    with TemporaryDirectory() as td:
        path = Path(td) / "control"
        n = 3
        w = [
            (i // 9, i // 3 % 3, i % 3)
            for i in [0, 1, 3, 5, 7, 8, 9, 11, 15, 17, 19, 20, 21, 23, 24, 25]
        ]
        assert check(n, w) == 16
        for W in (w, w[:-1], w[:-3]):
            path.write_text(f"{n}\n" + "".join("%d %d %d\n" % p for p in W))
            cells = set(product(range(n), repeat=3)) - set(W)
            for k, g in [(1, 0), (2, 0), (1, 1), (2, 1)]:
                expected = set()
                for a in combinations(W, k):
                    old = set(W) - set(a)
                    possible = []
                    for p in cells:
                        try:
                            check(n, list(old) + [p])
                            possible.append(p)
                        except ValueError:
                            pass
                    for b in combinations(possible, k + g):
                        t = tuple(sorted(old.union(b)))
                        try:
                            check(n, t)
                            expected.add(t)
                        except ValueError:
                            pass
                assert run(path, k, g, root / "exchanges") == expected
                line = check_output(
                    [root / "distance", str(k), str(g)], input=problem(n, W), text=True
                ).splitlines()[-1]
                assert line.endswith(f"hit {int(bool(expected))}")
    print("passed")


if __name__ == "__main__":
    test()
