"""Prepare coordinate-plane search jobs or check packed witnesses."""
from itertools import combinations, combinations_with_replacement
from pathlib import Path
import sys

from model import IDENTITY, apply, cube_group, grid_lines
from verify import collinear


def cases():
    reps = [(i,j) for i,j in combinations_with_replacement(range(7), 2) if i+j <= 6]
    return list(combinations_with_replacement(reps, 3))


def prepare(root):
    root.mkdir(parents=True, exist_ok=True)
    with (root/'jobs').open('w') as f:
        for case in cases():
            print(*(u for pair in case for u in pair), file=f)
    for extra in (0, 1):
        with (root/f'lines{extra}').open('w') as f:
            for line in grid_lines(7):
                step = sorted(abs(x-y) for x,y in zip(*line[:2]))
                if step[0] == 0 or (extra and step == [1,1,1]):
                    print(len(line), *(49*x+7*y+z for x,y,z in line), file=f)


def pack(path, output):
    lines = path.read_text().splitlines()
    assert len(lines) == len(cases())
    packed = []
    missing = []
    for case, line in zip(cases(), lines):
        steps, *s = map(int, line.split())
        if steps < 0:
            missing.append(case)
            continue
        assert len(s) == len(set(s)) == 75 and all(0 <= i < 343 for i in s)
        packed.append(f'{sum(1<<i for i in s):086x}')
    if missing:
        raise ValueError((len(missing),missing[:4]))
    output.write_text('\n'.join(packed)+'\n')


def read(path):
    lines = path.read_text().splitlines()
    assert len(lines) == len(cases()) == 816
    for case, line in zip(cases(), lines):
        mask = int(line, 16)
        assert 0 < mask < 1<<343 and mask.bit_count() == 75
        yield case, [(i//49, i//7%7, i%7) for i in range(343) if mask>>i & 1]


def check(path):
    # Independent of the line catalogue used to construct the arrangements.
    violations = []
    oblique = [sum(1 << (49*x+7*y+z) for x,y,z in line)
               for line in grid_lines(7) if all(a != b for a,b in zip(*line[:2]))]
    for case, s in read(path):
        occupied = set(s)
        assert all(any(apply(g, p, 7) not in occupied for p in s)
                   for g in cube_group() if g != IDENTITY)
        for d, pair in enumerate(case):
            assert sum(p[d] == 3 and all(1 <= x <= 5 for x in p) for p in s) <= 9
            for h in range(7):
                plane = [p for p in s if p[d] == h]
                assert len(plane) == 11 - pair.count(h)
                assert not any(collinear(*t) for t in combinations(plane, 3))
        mask = sum(1 << (49*x+7*y+z) for x,y,z in s)
        violations.append(sum((mask & line).bit_count() > 2 for line in oblique))
    print(len(violations), 'profiles, all 21 planes passed, oblique violations',
          min(violations), 'to', max(violations))


if __name__ == '__main__':
    path = Path(__file__).with_name('profile_masks.txt')
    root = Path('build/a7/margins')
    if sys.argv[1:] == ['prepare']:
        prepare(root)
    else:
        if sys.argv[1:] == ['pack']:
            pack(root/'answers', path)
        check(path)
