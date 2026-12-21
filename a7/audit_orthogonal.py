"""Check the full logs and independently count full-plane anchor triples."""
from collections import defaultdict
from itertools import combinations, combinations_with_replacement, permutations
from math import gcd
from pathlib import Path
import re
import sys

ROOT = Path('build/a7/orth')


def full_boards():
    # A full board has two points per row. Walk primitive directions
    # through new and earlier points to mark future forbidden cells.
    def visit(s, banned):
        y = len(s) // 2
        if y == 7:
            yield tuple(s)
            return
        for a, b in combinations([x for x in range(7) if (x, y) not in banned], 2):
            extra = set()
            for x in (a, b):
                for u, v in s:
                    g = gcd(x-u, y-v)
                    dx, dy = (x-u)//g, (y-v)//g
                    for k in range(1, 1+(6-y)//dy):
                        if 0 <= x+k*dx < 7:
                            extra.add((x+k*dx, y+k*dy))
            yield from visit(s+[(a,y),(b,y)], banned | extra)
    return list(visit([], set()))


def counts():
    boards = full_boards()
    assert len(boards) == 132
    result = {}
    raw = 0
    for h in combinations_with_replacement(range(4), 3):
        stabilizer = [p for p in permutations(range(3)) if tuple(h[i] for i in p) == h]
        # For each axis, group full boards by the two intersection lines.
        X, Y, Z = h
        xgroups, ygroups, zgroups = [defaultdict(list) for _ in range(3)]
        for s in boards:
            xgroups[tuple(z for y,z in s if y == Y)].append(s)
            ygroups[tuple(z for x,z in s if x == X)].append(s)
            zgroups[tuple(y for x,y in s if x == X), tuple(x for x,y in s if y == Y)].append(s)
        seen = set()
        for line, group in xgroups.items():
            for a in group:
                for b in ygroups[line]:
                    key = tuple(y for y,z in a if z == Z), tuple(x for x,z in b if z == Z)
                    for c in zgroups[key]:
                        raw += 1
                        points = ({(X,y,z) for y,z in a} | {(x,Y,z) for x,z in b}
                                  | {(x,y,Z) for x,y in c})
                        seen.add(min(tuple(sorted((q[i], q[j], q[k]) for q in points))
                                     for i,j,k in stabilizer))
        result[''.join(map(str, h))] = len(seen)
    assert raw == 18086
    print('Full anchors', raw, 'after axis permutations', sum(result.values()))
    return result


def audit(full_only):
    expected = counts()
    *rows, final = (ROOT/'full75.log').read_text().splitlines()
    assert final == 'sets 0'
    nodes = legal = 0
    for line in rows:
        m = re.fullmatch(r'FULL (\d{3}) (\d+)/(\d+) legal (\d+) cut 0 nodes (\d+) [\d.]+s', line)
        assert m and int(m[2]) == int(m[3]) == expected.pop(m[1])
        nodes += int(m[5])
        legal += int(m[4])
    assert not expected
    print('Legal anchors', legal, 'nodes', nodes)
    if full_only:
        return
    checked = set()
    for profile in [(14,14,12),(14,14,11),(14,13,12),None]:
        name = 'heart13' if profile is None else 'full-'+'-'.join(map(str,profile))
        header, result = (ROOT/(name+'.log')).read_text().splitlines()
        if profile is None:
            assert header == '15664 boards 1976 reps'
            checked.update(combinations_with_replacement((13,14),3))
        else:
            assert header.startswith('sizes '+' '.join(map(str,profile))+' pairs ')
            checked.add(tuple(sorted(profile)))
        m = re.fullmatch(r'FULL tried (\d+)/(\d+) legal (\d+) cuts 0 nodes (\d+) sets 0 [\d.]+s',result)
        assert m and int(m[1]) == int(m[2]) > 0
        if profile:
            assert header.endswith('triples '+m[2])
        print(name, result)
    assert checked == {s for s in combinations_with_replacement(range(15),3) if sum(s)>=39}


if __name__ == '__main__':
    audit('--full-only' in sys.argv)
