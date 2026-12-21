"""Marking pattern of a point set: per axis, the level triples whose slab contains a
Cartesian 3x3x3 box with >= 10 points, or two distinct nine-point boxes sharing >= 4
points (the qualifying overlap). Usage: python3 -m a7.marks FILE  (one line of cell ids)"""
import sys
from itertools import combinations
T = list(combinations(range(7), 3))
def cells(line):
    out = []
    for v in map(int, line.split()):
        out.append((v // 49, v // 7 % 7, v % 7))
    return out
def marks(pts):
    S = set(pts); res = {}
    for ax in range(3):
        o = [d for d in range(3) if d != ax]
        res[ax] = {}
        for t in T:
            sub = [p for p in pts if p[ax] in t]
            ten = 0; nines = []
            for R in T:
                for C in T:
                    box = [p for p in sub if p[o[0]] in R and p[o[1]] in C]
                    if len(box) >= 10: ten = max(ten, len(box))
                    if len(box) == 9: nines.append(set(box))
            ov = any(len(a & b) >= 4 for a, b in combinations(nines, 2))
            res[ax][t] = (ten, ov, len(sub))
    return res
if __name__ == '__main__':
    pts = cells(open(sys.argv[1]).read())
    assert len(set(pts)) == len(pts); print(len(pts), 'points')
    r = marks(pts)
    for ax in range(3):
        m = [(t, v) for t, v in r[ax].items() if v[0] or v[1]]
        print('axis', ax, 'marked', len(m), '| ten-box triples', sum(1 for t, v in m if v[0]),
              '| overlap-only', sum(1 for t, v in m if not v[0]))
        print('   ', [(''.join(map(str, t)), v[0], v[2]) for t, v in m])
