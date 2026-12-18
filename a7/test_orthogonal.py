"""Cross-check complete sets and the three-full-plane subfamilies."""
import subprocess

from a7.test_rectangles import search
from model import apply, cube_group
from verify import check, load


def parse(line):
    return tuple(sorted(tuple(map(int, p)) for p in line.split()[1:]))


def expand(sets, n):
    return {tuple(sorted(apply(g, p, n) for p in s)) for s in sets for g in cube_group()}


def signature(points, anchor):
    return tuple(p for p in points if any(i == j for i, j in zip(p, anchor)))


def inputs(points, anchor):
    return ' '.join(map(str, (len(points), *anchor))) + '\n' + ''.join('%d %d %d\n' % p for p in points)


def run(n, *args, data=None):
    return subprocess.check_output([f'build/a7/orth/o{n}', *args], text=True,
                                   input=data, timeout=90).splitlines()


def small(n, solutions, expected):
    sets = expand(solutions, n)
    assert len(sets) == expected
    k = len(next(iter(sets)))
    # Fix the same three planes and compare every completion, including
    # the ones where none of the three planes is full.
    anchor = (n//2,)*3
    groups = {}
    for s in sets:
        groups.setdefault(signature(s, anchor), set()).add(s)
    data = ''.join(inputs(next(iter(group)), anchor) for group in groups.values())
    out = iter(run(n, 'control', data=data))
    total = 0
    for want in groups.values():
        got = []
        for line in out:
            if line.startswith('END '):
                total += int(line.split()[1])
                break
            got.append(parse(line))
        assert len(got) == len(want) and set(got) == want
    assert not list(out)
    full = {s for s in sets if all(any(sum(p[d] == h for p in s) == 2*n
                                         for h in range(n)) for d in range(3))}
    actual = expand([parse(line) for line in run(n, str(k), '4', '1', '0')
                     if line.startswith('SET ')], n)
    assert actual == full
    print(n, len(sets), 'sets', len(groups), 'anchors', total, 'nodes', len(full), 'full in all directions')


def central(n, sets, threshold):
    want = {s for s in sets if min(sum(p[d] == n//2 for p in s) for d in range(3)) >= threshold}
    log = subprocess.check_output([f'build/a7/orth/h{n}', str(len(next(iter(sets)))), str(threshold),
                                   '4','1','0'], text=True, timeout=45).splitlines()
    got = expand([parse(line) for line in log if line.startswith('SET ')], n)
    assert got == want
    print(n, 'central', threshold, len(want), log[-1])


def profile(n, sets, sizes):
    want = {s for s in sets if sorted((sum(p[d] == n//2 for p in s)
                                       for d in range(3)), reverse=True) == sizes}
    log = subprocess.check_output([f'build/a7/orth/z{n}', str(len(next(iter(sets)))),
                                   *map(str, sizes), '6', '1', '0'], text=True, timeout=90).splitlines()
    got = expand([parse(line) for line in log if line.startswith('SET ')], n)
    assert want and got == want
    print(n, sizes, len(got), log[-1])


if __name__ == '__main__':
    ref = subprocess.check_output(['build/a7/slices','3','2','16','2','print'],text=True)
    three = [parse(line) for line in ref.splitlines() if line.startswith('SET ')]
    five = search(40, 2)
    small(3, three, 2)
    small(5, five, 4898)
    n, points = load('results/n7.txt')
    assert n == 7 and check(n, points) == 74
    log = run(7, 'control', data=inputs(points, (3, 1, 5)))
    answers = [parse(line) for line in log if line.startswith('SET ')]
    assert answers.count(tuple(sorted(points))) == 1
    assert all(check(n, s) == 74 for s in answers)
    print('74 recovered,',len(answers),'completions',log[-1])
    for n, cases, threshold, sizes in [(3, three, 4, [4,4,4]), (5, five, 8, [8,8,7])]:
        sets = expand(cases, n)
        central(n, sets, threshold)
        profile(n, sets, sizes)
