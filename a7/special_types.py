"""Input lists for the special-pair enumerators.

H types: path/cycle graphs from box_planes.graphs(7) (up to independent row and
column permutations) with >= 7 edges and every 3x3 submatrix sum <= 4.
F types: boards from test_box_many.boards() with 12..14 points, deduplicated by an
exact S7 x S7 canonical form (minimum over row permutations of sorted columns).

Usage: python3 -m a7.special_types OUTDIR     (writes OUTDIR/H.txt, OUTDIR/F.txt)
"""
import sys
from collections import Counter
from itertools import combinations, permutations
from pathlib import Path
from a7.box_planes import graphs
from a7.test_box_many import boards

T = list(combinations(range(7), 3))

def window_max(E):
    M = [[0] * 7 for _ in range(7)]
    for i, j in E: M[i][j] = 1
    return max(sum(M[i][j] for i in r for j in c) for r in T for c in T)

def htypes():
    hist = Counter(); keep = []
    for E in graphs(7):
        w = window_max(E); hist[len(E), w <= 4] += 1
        if len(E) >= 7 and w <= 4: keep.append(E)
    return keep, hist

P = list(permutations(range(7)))
def canon(E):
    rows = [0] * 7
    for x, z in E: rows[x] |= 1 << z
    return min(tuple(sorted(tuple((rows[s[i]] >> j) & 1 for i in range(7)) for j in range(7))) for s in P)

def ftypes():
    seen = {}
    for E in boards():
        if 12 <= len(E) <= 14:
            seen.setdefault(canon(E), E)
    return list(seen.values())

def dump(path, L):
    Path(path).write_text('%d\n' % len(L) + ''.join('%d %s\n' % (len(E), ' '.join(f'{i}{j}' for i, j in E)) for E in L))

if __name__ == '__main__':
    out = Path(sys.argv[1]); out.mkdir(parents=True, exist_ok=True)
    H, hist = htypes()
    print('H types', len(H), 'max |H| with windows <=4:', max(n for (n, ok), v in hist.items() if ok))
    print('by size', sorted(Counter(len(E) for E in H).items()))
    F = ftypes()
    print('F types', len(F), sorted(Counter(len(E) for E in F).items()))
    dump(out / 'H.txt', H); dump(out / 'F.txt', F)
