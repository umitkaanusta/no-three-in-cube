"""One-violation sets and two free cells in the solved cubes (Section 1 of ../ELEGANT.md).

    python3 a7/research/elegant/smallcubes.py     # from the repository root, about 1 CPU-minute
"""
import sys
from collections import Counter
from itertools import product
sys.path[:0] = ['.', 'a7/research/elegant']
from model import grid_lines  # noqa: E402
from nearsym import optima  # noqa: E402


def secants(n, S, lines):
    """Map each empty cell x to the occupied pairs whose line contains x."""
    S, h = set(S), {}
    for l in lines:
        pair = S.intersection(l)
        assert len(pair) <= 2
        if len(pair) == 2:
            for x in l:
                if x not in S:
                    h.setdefault(x, []).append(pair)
    return {x: h.get(x, []) for x in product(range(n), repeat=3) if x not in S}


for n, k in [(3, 16), (4, 28), (5, 40)]:
    lines, free = grid_lines(n), Counter()
    T, least, seen = optima(n, k), Counter(), set()
    for s in T:
        b = secants(n, s, lines)
        least[min(map(len, b.values()))] += 1
        gain = {p: 1 for p in s}
        for pairs in b.values():
            if len(pairs) == 1:
                for p in pairs[0]:
                    gain[p] += 1
        for p in s:
            A = frozenset(s) - {p}
            if A not in seen:
                seen.add(A)
                free[gain[p]] += 1
    print(n, k, 'optima', len(T), 'min b', dict(least), f'extendible {k-1}-sets by |F|', dict(free))
for n in (6, 7):
    rows = [l.split() for l in open(f'results/n{n}.txt') if l.strip() and l[0] != '#']
    S = [tuple(map(int, r)) for r in rows if len(r) == 3]
    print(n, len(S), 'saved optimum, min b', min(map(len, secants(n, S, grid_lines(n)).values())))
