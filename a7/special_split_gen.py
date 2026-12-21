"""General split aggregate (exact certificates) for a heaviest-pair key fed by known
(family, profile, pair) combinations. special_split.py is the P*-specific version.

Planes 0,1 are the special pair (F,G); the other five are split into groups
X = B2+B3 and W = B4+B5+B6 (labels after moving the pair to 0,1 and keeping the
family's order for the rest). For each edge solution e of the edge model (e01 = m
heaviest, tie-break as in special_k.heavy_model, E >= 26) the system is:
  cells: 0 <= X, W, X+W <= 2-U;  on U-empty cells o (occupied), d (doubled),
         w2 (W=2), x2 (X=2):  X+W = o+d, d <= o, 2w2 <= W <= 1+w2, same for X;
  counts: sum X = p2+p3, sum W = p4+p5+p6, #o = 75-E-|F u G|, #w2 = e45+e46+e56,
          #x2 = e23, #d = all doubles among planes 2..6,
          X on F' = e02+e03, X on G' = e12+e13, W on F' = e04+e05+e06, W on G' = e14+e15+e16;
  rows/cols: X <= 4, W <= 6;
  windows (box ceilings {0,1,k}, {0,i,j}, {1,i,j}, {i,j,k}; a = min(6,9-u), h = max(F,G)):
     X <= min(2a, 9-h), W <= min(3a, floor(3(9-h)/2), 9),
     3X+W <= 27, 3X+4W <= 54, 3X+2W <= 6(9-h).
Every (pair, edge-solution signature) must be refuted. Both orientations of the pair
are included (swap planes 0 and 1).

Usage: SPLIT_KEY=a,b,m python3 -m a7.special_split_gen PAIRS OUT   (default key 12,12,6)
"""
import sys
from itertools import combinations
from collections import Counter
from multiprocessing import Pool
from ortools.sat.python import cp_model
from a7.special_cert import unpack, refute, CELLS, W as WIN
import a7.special_fastcert as _fast
import a7.special_k as sk
_fast.install()

import os
A023_123 = ((0, 1, 2), (0, 1, 3), (0, 1, 4), (0, 1, 5), (0, 1, 6), (0, 2, 3), (1, 2, 3))
A023_024 = ((0, 1, 2), (0, 1, 3), (0, 1, 4), (0, 1, 5), (0, 1, 6), (0, 2, 3), (0, 2, 4))
# (family, profile, pair, m) feeding each key of the tie-break heavy table
# (python3 a7/special_feed_scan.py a,b m).
FEEDS_BY_KEY = {
    (12, 12, 6): [(A023_123, (12, 12, 10, 10, 9, 11, 11), (0, 1), 6),
                  (A023_123, (12, 12, 12, 12, 9, 9, 9), (0, 1), 6)],
    (12, 13, 6): [(A023_024, (12, 13, 10, 10, 10, 10, 10), (0, 1), 6),
                  (A023_024, (13, 12, 10, 10, 10, 10, 10), (0, 1), 6),
                  (A023_123, (12, 13, 11, 12, 9, 9, 9), (0, 1), 6),
                  (A023_123, (12, 13, 10, 10, 10, 10, 10), (0, 1), 6)],
}
FEEDS_BY_KEY[13, 12, 6] = FEEDS_BY_KEY[12, 13, 6]
KEY = tuple(map(int, os.environ.get('SPLIT_KEY', '12,12,6').split(',')))
FEEDS = FEEDS_BY_KEY[KEY]

def edge_solutions(fam, p, ij, m):
    bad = [t for t in sk.T if t not in fam]
    md, e = sk.heavy_model(p, bad, ij[0], ij[1], m)
    md.Add(sum(e.values()) >= 26)
    out = []
    class CB(cp_model.CpSolverSolutionCallback):
        def __init__(s): super().__init__()
        def on_solution_callback(s): out.append({k: s.Value(v) for k, v in e.items()})
    s = cp_model.CpSolver(); s.parameters.enumerate_all_solutions = True; s.parameters.num_workers = 1
    s.Solve(md, CB())
    return out

def E_(e, a, b): return e[min(a, b), max(a, b)]

def signature(p, e, swap):
    z, o = (1, 0) if swap else (0, 1)
    X, Wg = (2, 3), (4, 5, 6)
    return (p[2] + p[3], p[4] + p[5] + p[6],
            sum(E_(e, z, k) for k in X), sum(E_(e, o, k) for k in X),
            sum(E_(e, z, k) for k in Wg), sum(E_(e, o, k) for k in Wg),
            E_(e, 2, 3), sum(E_(e, a, b) for a, b in combinations(Wg, 2)),
            sum(E_(e, a, b) for a in X for b in Wg), sum(e.values()))

def sigs():
    out = set()
    for fam, p, ij, m in FEEDS:
        assert ij == (0, 1) and m == KEY[2]
        for e in edge_solutions(fam, p, ij, m):
            for swap in (False, True):
                # keep the orientation whose plane sizes match the key (F has KEY[0] points)
                if ((p[1], p[0]) if swap else (p[0], p[1])) == KEY[:2]:
                    out.add(signature(p, e, swap))
    return sorted(out)

SIGS = sigs()

def system(U, F, G, Fp, Gp, s):
    sx, sw, x0, x1, w0, w1, e23, eww, exw, E = s
    A = []; b = []; lo = {}; hi = {}
    def eq(row, val): A.append(row); b.append(val); A.append({k: -v for k, v in row.items()}); b.append(-val)
    U0 = [c for c in CELLS if U[c[0]][c[1]] == 0]
    for c in CELLS:
        u = U[c[0]][c[1]]
        for g in ('W', 'X'): lo[g, c] = 0; hi[g, c] = 2 - u
        A.append({('W', c): 1, ('X', c): 1}); b.append(2 - u)
    for c in U0:
        for n in ('o', 'd', 'w2', 'x2'): lo[n, c] = 0; hi[n, c] = 1
        eq({('W', c): 1, ('X', c): 1, ('o', c): -1, ('d', c): -1}, 0)
        A.append({('d', c): 1, ('o', c): -1}); b.append(0)
        A.append({('W', c): -1, ('w2', c): 2}); b.append(0)
        A.append({('W', c): 1, ('w2', c): -1}); b.append(1)
        A.append({('X', c): -1, ('x2', c): 2}); b.append(0)
        A.append({('X', c): 1, ('x2', c): -1}); b.append(1)
    union = sum(1 for c in CELLS if U[c[0]][c[1]] > 0)
    eq({('X', c): 1 for c in CELLS}, sx); eq({('W', c): 1 for c in CELLS}, sw)
    eq({('o', c): 1 for c in U0}, 75 - E - union)
    eq({('w2', c): 1 for c in U0}, eww); eq({('x2', c): 1 for c in U0}, e23)
    eq({('d', c): 1 for c in U0}, e23 + eww + exw)
    for g, P, v in (('X', Fp, x0), ('X', Gp, x1), ('W', Fp, w0), ('W', Gp, w1)):
        eq({(g, c): 1 for c in CELLS if P[c[0]][c[1]]}, v)
    for i in range(7):
        for g, cap in (('W', 6), ('X', 4)):
            A.append({(g, (i, j)): 1 for j in range(7)}); b.append(cap)
            A.append({(g, (j, i)): 1 for j in range(7)}); b.append(cap)
    for R in WIN:
        u = sum(U[i][j] for i, j in R); f = sum(F[i][j] for i, j in R); g = sum(G[i][j] for i, j in R)
        h = max(f, g); a = min(6, 9 - u)
        wR = {('W', c): 1 for c in R}; xR = {('X', c): 1 for c in R}
        A.append(wR); b.append(min(3 * a, (3 * (9 - h)) // 2, 9))
        A.append(xR); b.append(min(2 * a, 9 - h))
        A.append({**{k: 3 for k in xR}, **{k: 1 for k in wR}}); b.append(27)
        A.append({**{k: 3 for k in xR}, **{k: 4 for k in wR}}); b.append(54)
        A.append({**{k: 3 for k in xR}, **{k: 2 for k in wR}}); b.append(6 * (9 - h))
    return A, b, lo, hi

CAP = 3000

def job(line):
    row = tuple(map(int, line.split())); U, F, G, Fp, Gp = unpack(row)
    assert row[:3] == KEY, row[:3]   # SIGS are only valid for this key's feeds
    for k, s in enumerate(SIGS):
        n = [0]
        if not refute(*system(U, F, G, Fp, Gp, s), n, cap=CAP): return row, k
    return row, None

if __name__ == '__main__':
    lines = [l for l in open(sys.argv[1]).read().split('\n') if l]
    c = Counter(); left = []
    with Pool(12) as p:
        for row, k in p.imap_unordered(job, lines, chunksize=4):
            c[k] += 1
            if k is not None: left.append(row)
    print(len(SIGS), 'signatures; first unrefuted signature (None = all refuted):', sorted(c.items(), key=str))
    open(sys.argv[2], 'w').write(''.join(' '.join(map(str, r)) + '\n' for r in left))
