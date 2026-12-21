"""Check a7/central.cpp at side five against the complete list of 40s.

Run from the repository root after building build/a7/rectangles and
build/a7/central5 (central.cpp with -DN=5). For each anchor case the
exhaustive search must return exactly the known 40s with those sizes at
heights 1,2,3 and every plane at most K. It must find no 41.
"""
import os
import re
import subprocess
import sys

from model import apply, cube_group
from verify import check


def known_40s():
    out = subprocess.check_output(['build/a7/rectangles', '40', '10', '1', '2'],
                                  env=dict(os.environ, PRINT_ALL='1'), text=True, timeout=120)
    sets = set()
    for line in out.splitlines():
        if line.startswith('SET '):
            pts = [tuple(map(int, p)) for p in line.split()[1:]]
            for g in cube_group():
                sets.add(tuple(sorted(apply(g, p, 5) for p in pts)))
    assert len(sets) == 4898
    return sets


def ceiling(s):
    return max(sum(p[a] == h for p in s) for a in range(3) for h in range(5))


def central(goal, K, sizes, heights=(1, 2, 3)):
    args = ['build/a7/central5', 'exhaust', str(goal), str(K), *map(str, heights), *map(str, sizes), '10']
    out = subprocess.check_output(args, text=True, timeout=600)
    lines = out.splitlines()
    assert lines[-1].startswith('DONE '), lines[-1]
    sets = [tuple(sorted(tuple(map(int, p)) for p in l.split()[1:])) for l in lines if l.startswith('SET ')]
    assert len(sets) == int(re.search(r'sets (\d+)', lines[-1])[1])
    assert len(sets) == len(set(sets))
    print(lines[-1], flush=True)
    return set(sets)


def test(cases):
    sets = known_40s()
    for K, sizes, heights in cases:
        want = {s for s in sets if ceiling(s) <= K and
                tuple(sum(p[0] == h for p in s) for h in heights) == sizes}
        got = central(40, K, sizes, heights)
        for s in got:
            assert check(5, s) == 40
        assert got == want, (K, sizes, heights, len(got), len(want))
        assert not central(41, K, sizes, heights)
        print(f'K={K} sizes {sizes} at {heights}: {len(got)} sets match', flush=True)


if __name__ == '__main__':
    quick = [(10, (9, 6, 9), (1, 2, 3)), (9, (9, 6, 9), (1, 2, 3)), (10, (8, 8, 8), (1, 2, 3)),
             (8, (8, 8, 8), (1, 2, 3)), (10, (10, 5, 9), (1, 2, 3)), (10, (7, 8, 9), (1, 2, 3)),
             (10, (8, 7, 8), (0, 1, 2)), (10, (8, 8, 8), (0, 2, 4)), (10, (10, 4, 10), (1, 2, 3))]
    test(quick if len(sys.argv) < 2 else eval(sys.argv[1]))
