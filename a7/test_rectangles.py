"""Check side-five solutions and all three search modes from the repository root."""
from collections import Counter
import os
import re
import subprocess

from model import apply, cube_group
from verify import check, load


def search(k, mode, *extra):
    output = subprocess.check_output(
        ['build/a7/rectangles', str(k), '10', '1', str(mode), *extra],
        env=dict(os.environ, PRINT_ALL='1'), text=True, timeout=90)
    lines = output.splitlines()
    print(lines[-1], flush=True)
    assert lines[-1].startswith('CONTROL ' if extra else 'DONE ')
    sets = [tuple(sorted(tuple(map(int, p)) for p in line.split()[1:]))
            for line in lines if line.startswith('SET ')]
    assert len(sets) == int(re.search(r'(\d+) hits', lines[-1])[1])
    return sets


def orbit(points):
    return {tuple(sorted(apply(g, p, 5) for p in points)) for g in cube_group()}


def test():
    path = 'results/n5.txt'
    n, points = load(path)
    assert n == 5 and check(n, points) == 40
    control, = search(40, 2, path)
    assert control in orbit(points)
    sets = set()
    classes = Counter()
    for mode in range(3):
        assert not search(41, mode)
        expanded = set()
        for s in search(40, mode):
            if s in expanded:
                continue
            assert check(n, s) == 40
            images = orbit(s)
            expanded.update(images)
            if mode == 0:
                classes[len(images)] += 1
        assert control in expanded
        if mode == 0:
            sets = expanded
        assert sets == expanded
    symmetries = [((0,1,2),(-1,-1,1)), ((0,1,2),(-1,1,1)),
                  ((0,2,1),(-1,1,1)), ((1,0,2),(1,1,1))]
    counts = [sum(all(apply(g,p,n) in s for p in s) for s in sets) for g in symmetries]
    assert counts == [2, 0, 60, 54], counts
    assert classes == {48:87, 24:29, 12:2, 2:1}
    print(f'{len(sets)} sets, {sum(classes.values())} classes, {classes[48]} asymmetric, fixed counts {counts}')


if __name__ == '__main__':
    test()
