"""Check cross counting and run known sets through the plane filters."""
from collections import Counter, defaultdict
from itertools import combinations_with_replacement, permutations, product
import os
import re
import subprocess
import sys

from model import apply, cube_group
from verify import check, load


def shapes():
    # Fix the linked axis to x and order the two roots temporarily.
    def reflect(t):
        return min(t, tuple(6 - u for u in t))

    edges = {reflect(p) for p in permutations(range(7), 2)}
    arms = {reflect((u, a, b)) for u, a, b in product(range(7), repeat=3)
            if u != a and u != b}
    assert (len(edges), len(arms)) == (21, 126)
    single = len(list(combinations_with_replacement(edges, 3)))
    double = 0
    for e in edges:
        for a, b in combinations_with_replacement(sorted(arms), 2):
            rev = sorted(reflect((u, r, l)) for u, l, r in (a, b))
            if (e, [a, b]) <= (reflect(e[::-1]), rev):
                double += 1
    assert (single, double) == (1771, 84537)
    print(f'Shapes at n=7: single {single}, linked {double}')


def graph(n, points):
    k = len(points)
    rows = defaultdict(list)
    for p in points:
        for d in range(3):
            rows[d, p[:d] + p[d+1:]].append(p)
    empty = 3*n*n - len(rows)
    paired = [line for line in rows.values() if len(line) == 2]
    adj = {p: set() for p in points}
    for p, q in paired:
        adj[p].add(q)
        adj[q].add(p)
    degree = Counter(map(len, adj.values()))
    roots = {p for p in points if len(adj[p]) == 3}
    double = sum(p in roots and q in roots for p, q in paired)
    neither = sum(p not in roots and q not in roots for p, q in paired)
    shared = sum(len(v & roots) == 2 for p, v in adj.items() if p not in roots)
    assert len(paired) == 3*(k-n*n) + empty
    assert len(roots) == 2*(len(paired)-k) + degree[1] + 2*degree[0]
    assert double == 3*len(roots) - len(paired) + neither
    assert 2*double + shared >= 4*len(roots) + degree[0] - k
    return empty, len(roots), double


def get_sets(binary, *args):
    lines = subprocess.check_output([binary, *args], env=dict(os.environ, PRINT_ALL='1'),
                                    text=True, timeout=90).splitlines()
    sets = [[tuple(map(int, p)) for p in line.split()[1:]]
            for line in lines if line.startswith('SET ')]
    assert len(sets) == int(re.search(r'(\d+) (sets|hits)', lines[-1])[1])
    return sets


def control(n, cases):
    data = []
    for points in cases:
        graph(n, points)
        data.append(str(len(points)))
        data.extend(' '.join(map(str, p)) for p in points)
    result = subprocess.check_output([f'build/a7/links/link{n}', 'control'],
                                     input='\n'.join(data)+'\n', text=True, timeout=90)
    assert result.strip() == f'CONTROL {3*len(cases)} passed, 0 oversize'
    print(f'n={n}', result.strip())


def sample(paths):
    seen = set()
    for path in paths:
        n, pts = load(path)
        if n != 7 or len(pts) != 73:
            continue
        seen.add(min(tuple(sorted(apply(g, p, n) for p in pts)) for g in cube_group()))
    if seen:
        for points in seen:
            check(7, points)
        stats = list(zip(*(graph(7, points) for points in seen)))
        print(f'{len(seen)} sampled 73 classes, ranges of E, roots and links',
              [(min(a), max(a)) for a in stats])


if __name__ == '__main__':
    shapes()
    three = get_sets('build/a7/fast_slices', '3', '4', '13', '4', 'print')
    five = get_sets('build/a7/rectangles', '40', '10', '1', '2')
    assert len(three) == 82
    assert len({tuple(sorted(apply(g, p, 5) for p in s))
                for s in five for g in cube_group()}) == 4898
    control(3, three)
    control(5, five)
    n, pts = load('results/n7.txt')
    assert n == 7 and check(7, pts) == 74
    assert graph(n, pts) == (13, 37, 37)
    control(7, [pts])
    sample(sys.argv[1:])
