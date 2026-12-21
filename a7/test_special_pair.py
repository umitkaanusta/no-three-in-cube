"""Checks for the family A special-pair exclusion.

1. Soundness control: a real axis-legal 70 with every box <= 9 (nine-orbit shift core,
   built by box_extend) satisfies every inequality of special_cert on every axis and
   ordered plane pair, and none is certified infeasible (with need = 70-|F|-|G|).
2. The two enumerators' per-(|F|,|G|,m) counts agree.

Usage: python3 -m a7.test_special_pair OUTDIR
"""
import sys, re
from collections import Counter
from itertools import permutations
from pathlib import Path
from subprocess import check_output
from a7.test_box_shift import unpack, stats
from a7.special_cert import caps, system, refute, W

def control70():
    root = Path('build/a7/boxes')
    prefix = ' '.join(min(set((root / 'o10').read_text().splitlines())).split()[:9])
    pts = unpack(check_output([root / 'extend', '9', '70'], input=prefix, text=True), 70)
    assert stats(pts) == (0, 0, 9)
    checked = 0
    for d in range(3):
        planes = [[[0] * 7 for _ in range(7)] for _ in range(7)]
        for p in pts:
            y, z = [p[k] for k in range(3) if k != d]; planes[p[d]][y][z] = 1
        for a, b in permutations(range(7), 2):
            F, G = planes[a], planes[b]
            U = [[F[i][j] + G[i][j] for j in range(7)] for i in range(7)]
            V = [[sum(planes[k][i][j] for k in range(7) if k not in (a, b)) for j in range(7)] for i in range(7)]
            assert all(V[i][j] <= 2 - U[i][j] for i in range(7) for j in range(7))
            assert all(sum(V[i]) <= 10 and sum(V[j][i] for j in range(7)) <= 10 for i in range(7))
            for mode in ('spec', 'strong'):
                for k, c in enumerate(caps(U, F, G, mode)):
                    assert sum(V[i][j] for i, j in W[k]) <= c
                Fp = [[F[i][j] & (1 - G[i][j]) for j in range(7)] for i in range(7)]
                Gp = [[G[i][j] & (1 - F[i][j]) for j in range(7)] for i in range(7)]
                need = 70 - sum(map(sum, F)) - sum(map(sum, G))
                assert not refute(*system(U, F, G, Fp, Gp, need, mode, False), [0])
            checked += 1
    print('70 control: ordered plane pairs', checked, 'all inequalities hold, no false refutation')

def counts(text, key):
    c = Counter()
    for l in text.splitlines():
        if key == 'first' and l.startswith('H'):
            m = int(re.search(r'm=(\d+)', l).group(1))
            for a, b, p, t in re.findall(r'(\d+),(\d+):(\d+)/(\d+)', l.split('|')[1]):
                c[int(a), int(b), m] += 0
                c[(int(a), int(b), m, 't')] += int(t); c[(int(a), int(b), m, 'p')] += int(p)
        elif key == 'second' and l and l[0].isdigit():
            a, b, m, t, p = map(int, l.split())
            c[(a, b, m, 't')] += t; c[(a, b, m, 'p')] += p
    return {k: v for k, v in c.items() if len(k) == 4 and v}

if __name__ == '__main__':
    out = Path(sys.argv[1])
    control70()
    one = counts((out / 'pairs.log').read_text(), 'first')
    two = Counter()
    for f in sorted(out.glob('check.*.log')):
        for k, v in counts(f.read_text(), 'second').items(): two[k] += v
    assert one == dict(two), 'enumerators disagree'
    print('enumerators agree on', sum(k[3] == 't' for k in one), '(p0,p1,m) keys; pairs', sum(v for k, v in one.items() if k[3] == 't'),
          'filter survivors', sum(v for k, v in one.items() if k[3] == 'p'))
    assert not any(k[2] >= 12 for k in two)
