"""Sufficient tests for no improvement keeping I. Run from repository root."""
import sys
from collections import Counter
sys.path[:0] = ['.', 'a7/research/bridges']
from solved import INVOL, records, grid_lines, apply
from symmetry import archive

def strict(adj):
    # Every vertex-deleted graph must admit a permutation on adjacent pairs.
    def augment(v, seen):
        for w in adj[v]:
            if w in seen:
                continue
            seen.add(w)
            if w not in owner or augment(owner[w], seen):
                owner[w] = v
                return True
        return False
    for u in adj:
        owner = {}
        if not all(augment(v, {u}) for v in adj if v != u):
            return False
    return len(adj) >= 2

def check(S, t, lines):
    D, tm, rec = records(S, t, 7, lines)
    adj = {p:set() for p in D}
    for p in D:
        for d, c in rec[p]:
            if c:
                adj[p].add(d[0])
    assert all(p in adj[q] for p in D for q in adj[p])
    if strict(adj):
        return 'core'
    # Directed demand: doubling p forces deletion of r if tp,p,r collinear.
    for p in D:
        for d, c in rec[p]:
            if not c and p in d:
                adj[p].update(set(d)-{p})
    if strict(adj):
        return 'directed'
    return 'undecided'

if __name__ == '__main__':
    lines = grid_lines(7)
    stats = Counter()
    for s in archive():
        S = frozenset(s)
        if len(S) != 73:
            continue
        t = min(INVOL, key=lambda u: sum(apply(u,p,7) not in S for p in S))
        D, _, rec = records(S, t, 7, lines)
        if len(D) >= 6:
            stats[check(S,t,lines), min(map(len,rec.values())) >= 2] += 1
    print(stats)
