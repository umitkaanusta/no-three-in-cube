"""Reconstruct the central boards independently and audit optional full logs."""
from collections import Counter
from itertools import combinations, product
from pathlib import Path
import re
import sys

from verify import collinear


def legal(s):
    return all(not collinear(*t) for t in combinations(s, 3))


def canonical(s):
    def mask(swap, fx, fy):
        result = 0
        for u, v, _ in s:
            x, y = (v, u) if swap else (u, v)
            result |= 1 << (7 * (6-x if fx else x) + (6-y if fy else y))
        return result
    return min(mask(*flags) for flags in product(range(2), repeat=3))


def catalogue():
    # Ten points in five rows and columns force every row and column full.
    inner = range(1, 6)
    out = {10: Counter(), 11: Counter()}
    for rows in product(combinations(inner, 2), repeat=5):
        if any(sum(j in pair for pair in rows) != 2 for j in inner):
            continue
        s = [(i, j, 0) for i, pair in enumerate(rows, 1) for j in pair]
        if not legal(s):
            continue
        out[10][canonical(s)] += 1
        # Any extra point must avoid every occupied row and column.
        for x, y in product((0, 6), repeat=2):
            t = s + [(x, y, 0)]
            if legal(t):
                out[11][canonical(t)] += 1
    assert [sum(out[k].values()) for k in (10, 11)] == [32, 40]
    assert all(len(c) == 5 for c in out.values())
    return out


def audit(paths, boards):
    missing = {(a, b, c) for a, b, c in product(range(9, 12), repeat=3)
               if a >= c and b >= 10 and a + b + c >= 31}
    for path in paths:
        first, second, *records = Path(path).read_text().splitlines()
        match = re.fullmatch(r'profile (\d+) (\d+) (\d+) pool 4399596', first)
        a, b, c = map(int, match.groups())
        missing.remove((a, b, c))
        mode = 'wide' if a+c == 20 and b == 11 else 'middle'
        assert second == f'FULL {mode} {sum(boards[b].values())} boards 5 reps'
        reps = boards[b].copy()
        nodes = triples = calls = 0
        seconds = 0.0
        for line in records:
            match = re.fullmatch(r'(\d+) copies (\d+) pairs 4399596 nodes (\d+) triples (\d+) '
                                 r'completion (\d+) sets 0 ([0-9.]+)s', line)
            key, copies, n, t, v, sec = match.groups()
            assert reps.pop(int(key)) == int(copies)
            nodes += int(n)
            triples += int(t)
            calls += int(v)
            seconds += float(sec)
        assert not reps
        print((a, b, c), mode, nodes, triples, calls, round(seconds, 3))
    assert not missing, missing


if __name__ == '__main__':
    boards = catalogue()
    print(boards)
    if sys.argv[1:]:
        audit(sys.argv[1:], boards)
