"""Run after compiling margins.cpp and row_lift.cpp at sides 3, 5 and 7."""
from collections import Counter, defaultdict
from functools import lru_cache
from itertools import product
from pathlib import Path
import subprocess
import time

from a7.profile_check import read
from a7.test_rectangles import search
from model import apply, cube_group
from verify import load, check

BIN = Path('build/a7/margins')


def signature(n, points):
    rows = Counter((d, p[d], p[(d+1)%3]) for d in range(3) for p in points)
    return tuple(rows[key] for key in product(range(3), range(n), range(n)))


def lift(n, sets, exact):
    groups = defaultdict(set)
    for s in sets:
        groups[signature(n, s)].add(tuple(sorted(s)))
    data = []
    for group in groups.values():
        points = next(iter(group))
        data.append(' '.join(map(str, [len(points), *(n*n*x+n*y+z for x,y,z in points)])))
    start = time.monotonic()
    log = subprocess.check_output([BIN/f'l{n}', 'print'], input='\n'.join(data)+'\n',
                                  text=True, timeout=120)
    result = iter(log.splitlines())
    hist = Counter()
    nodes = legal = 0
    for key, want in groups.items():
        got = []
        for line in result:
            if line.startswith('END '):
                visits, leaves, found = map(int, line.split()[1:])
                assert found == len(got) and leaves >= (len(want) if exact else 1)
                hist[leaves] += 1
                nodes += visits
                legal += found
                break
            assert line.startswith('SET ')
            points = tuple(sorted(tuple(map(int, p)) for p in line.split()[1:]))
            assert signature(n, points) == key and check(n, points) == len(points)
            got.append(points)
        else:
            raise ValueError('missing summary')
        if exact:
            assert len(got) == len(want) and set(got) == want
    assert not list(result)
    print(n, len(groups), 'projections', nodes, 'nodes', legal, 'legal', dict(hist),
          round(time.monotonic()-start, 3), 'seconds', flush=True)


def matrix_counts():
    options = defaultdict(list)
    for v in product(range(3), repeat=7):
        options[sum(v)].append(v)

    @lru_cache(None)
    def ways(rows, cols):
        if not rows:
            return int(not any(cols))
        total = 0
        for v in options[rows[0]]:
            left = tuple(a-b for a,b in zip(cols,v))
            if min(left) >= 0 and max(left) <= 2*(len(rows)-1):
                # Columns are still labelled. Sort only for the size of
                # the remaining subproblem, counting each row separately.
                total += ways(rows[1:], tuple(sorted(left)))
        return total

    a, b = (9,)+(11,)*6, (10,10)+(11,)*5
    for x, y in ((a,a),(a,b),(b,b)):
        print(x[0], y[0], ways(x,y))


if __name__ == '__main__':
    matrix_counts()
    out = subprocess.check_output(['build/a7/slices','3','2','16','2','print'],text=True)
    three = [tuple(tuple(map(int,p)) for p in l.split()[1:]) for l in out.splitlines()
             if l.startswith('SET ')]
    for n, cases, count in [(3, three, 2), (5, search(40, 2), 4898)]:
        expanded = {tuple(sorted(apply(g,p,n) for p in s)) for g in cube_group() for s in cases}
        assert len(expanded) == count
        lift(n, expanded, True)
    n, points = load('results/n7.txt')
    assert check(n, points) == 74
    lift(7, [points], True)
    lift(7, [s for _,s in read(Path('a7/profile_masks.txt'))], False)
