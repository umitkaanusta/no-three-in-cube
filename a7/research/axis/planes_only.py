"""Checks planes_only.txt from scratch: no collinear triple inside a coordinate plane; counts the slanted triples."""
from itertools import combinations
from pathlib import Path
for l in open(Path(__file__).with_name('planes_only.txt')):
    n, *c = l.split(); P = [tuple(map(int, t)) for t in c]; n = int(n)
    assert len(set(P)) == len(P) and all(0 <= v < n for p in P for v in p)
    slanted = 0
    for a, b, d in combinations(P, 3):
        u = [b[i] - a[i] for i in range(3)]; v = [d[i] - a[i] for i in range(3)]
        if all(u[i] * v[j] == u[j] * v[i] for i, j in ((0, 1), (0, 2), (1, 2))):
            assert all(u), 'collinear triple in a coordinate plane'
            slanted += 1
    print(f'n={n}: {len(P)} points, legal in every coordinate plane, {slanted} slanted collinear triples')
