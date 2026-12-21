"""Finish the secant relaxation by testing every residual deletion set."""

from collections import Counter, defaultdict
from itertools import combinations, product
from pathlib import Path
from subprocess import check_output
import sys

from model import grid_lines
from verify import check, load


def run(path, k, gain, exe):
    n, W = load(path)
    assert check(n, W) == len(W)
    truth = set(W)
    outside = set(product(range(n), repeat=3)) - truth
    through = defaultdict(list)
    for line in grid_lines(n):
        L = set(line)
        for p in L - truth:
            through[p].append(L - {p})
    rows = (
        check_output([exe, str(k), str(gain)], input=Path(path).read_bytes())
        .decode()
        .splitlines()
    )
    header = rows.pop().split()
    assert header[:7] == [
        "k",
        str(k),
        "need",
        str(k + gain),
        "leaves",
        str(len(rows)),
        "nodes",
    ]
    small = set()
    for line in rows:
        tag, *ids = line.split()
        assert tag == "RELAXED"
        d = frozenset(W[int(i)] for i in ids)
        assert len(d) == len(ids) <= k
        small.add(d)
    seen = set()
    result = set()
    for d in small:
        for extra in combinations(truth - d, k - len(d)):
            delete = d.union(extra)
            if delete in seen:
                continue
            seen.add(delete)
            fixed = truth - delete
            possible = [
                p for p in outside if all(len(line & fixed) < 2 for line in through[p])
            ]
            assert len(possible) >= k + gain

            def dfs(start, left, pts):
                if not left:
                    t = tuple(sorted(pts))
                    assert check(n, t) == len(W) + gain
                    result.add(t)
                    return
                for i in range(start, len(possible) - left + 1):
                    p = possible[i]
                    if all(len(line & pts) < 2 for line in through[p]):
                        dfs(i + 1, left - 1, pts | {p})

            dfs(0, k + gain, fixed)
    print(
        k,
        gain,
        len(rows),
        "leaves",
        Counter(map(len, small)),
        len(seen),
        "deletions",
        len(result),
        "solutions",
        flush=True,
    )
    return result


if __name__ == "__main__":
    k, gain = map(int, sys.argv[1:3])
    for s in sorted(run("results/n7.txt", k, gain, "build/a7/upper84/exchanges")):
        print("SET", *("".join(map(str, p)) for p in s))
