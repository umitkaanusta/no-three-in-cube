"""Extra checks for the symmetry exclusion. Run from the repository root."""
import os
import re
import subprocess
import sys

from model import IDENTITY, conjugate, cube_group, generated_by, inverses


def check_cases():
    # In the order of the six cases in HANDOFF.md.
    representatives = [
        ((0, 1, 2), (-1, -1, -1)),
        ((0, 1, 2), (-1, -1, 1)),
        ((0, 1, 2), (-1, 1, 1)),
        ((0, 2, 1), (-1, 1, 1)),
        ((1, 0, 2), (1, 1, 1)),
        ((1, 2, 0), (1, 1, 1)),
    ]
    group = cube_group()
    inverse = inverses()
    classes = [set().union(*(conjugate([s], g, inverse) for g in group))
               for s in representatives]
    covered = set.union(*classes)
    assert len(set(group)) == 48 and IDENTITY not in covered
    assert [len(c) for c in classes] == [1, 3, 3, 6, 6, 8]
    assert covered == {g for g in group if len(generated_by([g])) in (2, 3)}
    for g in group:
        if g != IDENTITY:
            assert generated_by([g]) & covered, g
    print('All 47 nonidentity symmetries have a power in the six classes.')


def check_axis(binary, n, k, expected):
    env = dict(os.environ, DENSE='1')
    for key in ('SAMPLE', 'STRIDE', 'AXIS'):
        env.pop(key, None)

    def count(**options):
        output = subprocess.check_output(
            [binary, str(n), '4', str(k), '4'], env=dict(env, **options),
            text=True, timeout=60)
        summary = output.splitlines()[-1]
        assert summary.startswith('AXIS ' if options else 'DONE '), summary
        return int(re.search(r'(\d+) sets', summary)[1])

    counts = [count(AXIS=str(i)) for i in range(len(expected))]
    assert counts == expected, (n, k, counts)
    if len(expected) == n // 2 + 1:
        assert sum(counts) == count(), (n, k, counts)
    print(f'n={n} k={k} counts from the endpoint inward {counts}')


if __name__ == '__main__':
    check_cases()
    for params in [(3, 11, [330, 0]), (3, 13, [82, 0]),
                   (5, 39, [48, 0, 0]), (5, 35, [528394])]:
        check_axis(sys.argv[1], *params)
