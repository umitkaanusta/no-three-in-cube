"""Run from the repository root with python3 -m a7.test_slices build/a7/slices."""
import re
import subprocess
import sys
import tempfile
import time
from pathlib import Path

from verify import check, load

# Counts for a single fixed symmetry (no quotient). The first two rows per
# case come from symshadow in enumeration mode, the third from slices.
COUNTS = {
    3: {
        2: [1,3,15,24,78,80,224,132,380,114,380,48,197,8,38,0,2],
        3: [1,9,45,148,366,728,1176,1556,1692,1444,980,460,147,28,2,0,0],
        4: [1,3,15,30,90,132,284,322,502,452,492,330,235,82,36,0,0],
        5: [1,9,45,154,414,920,1672,2570,3350,3526,3228,2298,1357,566,172,20,2],
    },
    4: {
        2: [0,5226,0,276,0,10], 3: [0,1336,0,76,0,2],
        4: [0,1828,0,42,0,2], 5: [90592,19098,2968,402,40,6],
    },
    5: {2: [2,0], 3: [0,0], 4: [60,0], 5: [54,0]},
}


def run(n, case, k, *options):
    result = subprocess.run([sys.argv[1], str(n), str(case), str(k), '4', *options],
                            text=True, stdout=subprocess.PIPE, check=True, timeout=90)
    summary = result.stdout.splitlines()[-1]
    if not summary.startswith('CONTROL' if options else 'DONE'):
        raise ValueError(summary)
    return int(re.search(r'(\d+) sets', summary)[1]), result.stdout


def test(cases):
    for n, counts in COUNTS.items():
        for case in cases:
            start = time.monotonic()
            for k, expected in enumerate(counts[case], {3:0, 4:23, 5:40}[n]):
                actual, log = run(n, case, k)
                if actual != expected:
                    raise ValueError((n, case, k, expected, log[-250:]))
            print(f'n={n} case {case} OK {time.monotonic()-start:.2f}s', flush=True)
    examples = Path(__file__).with_name('controls.txt').read_text().splitlines()
    for case in cases:
        if case == 5:
            n, points = load('results/n7.txt')
            points = [(y,6-z,6-x) for x,y,z in points]
        else:
            line = next(row for row in examples if row.startswith(str(case)+' '))
            points = [tuple(map(int, p)) for p in line.split()[1:]]
        k = check(7, points)
        if k != {2:72, 3:72, 4:73, 5:74}[case]:
            raise ValueError(k)
        with tempfile.NamedTemporaryFile(mode='w') as f:
            print(7, file=f)
            for point in points:
                print(*point, file=f)
            f.flush()
            count, log = run(7, case, k, 'print', f.name)
        sets = [set(tuple(map(int, p)) for p in line.split()[1:])
                for line in log.splitlines() if line.startswith('SET ')]
        if count != len(sets) or sets.count(set(points)) != 1:
            raise ValueError(log[-500:])
        print(log.splitlines()[-1], flush=True)


if __name__ == '__main__':
    test(list(map(int, sys.argv[2:])) or [2,3,4,5])
