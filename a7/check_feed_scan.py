"""Independent, solver-free check of special_feed_scan.py (k = 7).

For every live family (special_k.families orbit representatives, whose count is
checked by Burnside), every profile up to the family's stabiliser (check_special_six
reps, a separate implementation from special_k.profiles + stab), and every pair (i,j)
whose sizes are {a,b}: is there an edge solution with e_ij = M, every other edge
<= M, edges between planes of larger total size <= M-1 (tie-break), degree <= size,
bad-triple caps Q, and E >= 26?  Exact DFS, no CP-SAT.  Prints the feeds; they
must equal FEEDS_BY_KEY in special_split_gen.py up to relabelling.

Usage: python3 -m a7.check_feed_scan a,b M
"""
import sys
from itertools import combinations
from multiprocessing import Pool
from a7.check_special_six import Q, T, PAIRS, reps
import a7.special_k as sk

A, B = map(int, sys.argv[1].split(',')) if len(sys.argv) > 1 else (12, 12)
M = int(sys.argv[2]) if len(sys.argv) > 2 else 6

def feasible(p, bad, i, j):
    lim = {t: Q[sum(p[x] for x in t)] for t in bad}
    ub = {}
    for e in PAIRS:
        ub[e] = M - 1 if p[e[0]] + p[e[1]] > p[i] + p[j] else M
    if ub[i, j] < M: return False
    tri_of = {e: [t for t in bad if e[0] in t and e[1] in t] for e in PAIRS}
    deg = list(p); used = {t: 0 for t in bad}
    deg[i] -= M; deg[j] -= M
    for t in tri_of[i, j]: used[t] += M
    if min(deg) < 0 or any(used[t] > lim[t] for t in bad): return False
    free = [e for e in PAIRS if e != (i, j)]
    def cap(e): return min([ub[e], deg[e[0]], deg[e[1]]] + [lim[t] - used[t] for t in tri_of[e]])
    def rec(k, cur):
        if cur >= 26: return True
        if k == len(free): return False
        if cur + sum(max(0, cap(e)) for e in free[k:]) < 26: return False
        if cur + sum(max(0, d) for d in deg) // 2 < 26: return False
        e = free[k]
        for v in range(cap(e), -1, -1):
            deg[e[0]] -= v; deg[e[1]] -= v
            for t in tri_of[e]: used[t] += v
            ok = rec(k + 1, cur + v)
            deg[e[0]] += v; deg[e[1]] += v
            for t in tri_of[e]: used[t] -= v
            if ok: return True
        return False
    return rec(0, M)

def job(good):
    good = tuple(good); bad = [t for t in T if t not in good]
    profs, _ = reps(good)
    out = []
    for p in profs:
        for i, j in combinations(range(7), 2):
            if sorted((p[i], p[j])) != sorted((A, B)): continue
            if feasible(p, bad, i, j): out.append((good, p, (i, j)))
    return out

if __name__ == '__main__':
    n, rs = sk.families(7)
    fams = [sk.triples(s) for s in rs]
    with Pool(12) as pool:
        tot = 0
        for out in pool.imap_unordered(job, fams):
            for g, p, ij in out: tot += 1; print(g, p, ij, flush=True)
    print('feeds', tot)
