"""Tests for the symmetrisation theorem and the secant-symmetry inequality of ../BRIDGES.md.

    python3 a7/research/bridges/symmetry.py       # from the repository root, about 1 CPU-minute
"""
import sys
from collections import Counter
from itertools import product
sys.path[:0] = ['.', 'a7/research/elegant']
from model import IDENTITY, apply, compose, cube_group, grid_lines  # noqa: E402
from nearsym import optima  # noqa: E402

G = [g for g in cube_group() if g != IDENTITY]


def secants(S, lines):
    h = Counter()
    for l in lines:
        inside = S.intersection(l)
        assert len(inside) <= 2
        if len(inside) == 2:
            h.update(x for x in l if x not in S)
    return h


def test(n, sets, name):
    lines, delta, gap, cases = grid_lines(n), Counter(), Counter(), Counter()
    tab = [(g, compose(g, g) == IDENTITY, {p: apply(g, p, n) for p in product(range(n), repeat=3)}) for g in G]
    for s in sets:
        S, b, rho = set(s), None, []
        b = secants(S, lines)
        for g, invol, t in tab:
            D = [p for p in S if t[p] not in S]
            rho.append(len(D))
            if D:
                m = max(b[t[p]] for p in D)
                assert m <= len(D)                      # secant-symmetry inequality
                gap[len(D) - m] += 1
            if len(D) == 1 and invol:                   # symmetrise
                p, q = D[0], t[D[0]]
                on = [c for l in lines if p in l and q in l for c in l if c in S and c != p]
                assert len(on) <= 1 and all(t[c] == c for c in on)
                U = (S | {q}) - set(on)
                assert all(len(U.intersection(l)) <= 2 for l in lines) and {t[u] for u in U} == U
                cases[len(U) - len(S)] += 1
        delta[min(rho)] += 1
    print(name, 'sets', len(sets), 'delta', dict(sorted(delta.items())), '| min of rho - max b:', min(gap),
          '| symmetrised rho=1 cases by size gain', dict(cases), flush=True)


def archive():
    out = []
    for l in open('a7/research/shared/archive7.txt'):
        t = l.split()
        if len(t) > 70:
            out.append(tuple(tuple(map(int, w)) for w in t[-int(t[0]):]))
    return out


if __name__ == '__main__':
    for n, k in [(3, 16), (4, 28), (5, 40)]:
        test(n, optima(n, k), f'n={n} optima')
    test(6, [[tuple(map(int, l.split())) for l in open('results/n6.txt') if len(l.split()) == 3 and l[0] != '#']], 'n=6 saved 64')
    A = archive()
    test(7, [s for s in A if len(s) == 74], 'n=7 74')
    test(7, [s for s in A if len(s) == 73], 'n=7 73s')
