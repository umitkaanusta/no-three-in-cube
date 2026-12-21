"""Exact enumerations behind the near-symmetry theorem in ../ELEGANT.md (groups of order 4 and 8).

    python3 a7/research/elegant/nearsym.py        # from the repository root, about 5 minutes

Control: at side five, every group of order 2, 4, 8 must give exactly the invariant sets of 40.
"""
import subprocess
import sys
from itertools import product
from pathlib import Path
sys.path.insert(0, '.')
from model import apply, compose, conjugate, cube_group, grid_lines, inverses, subgroup_classes, IDENTITY  # noqa: E402

G, INV = cube_group(), inverses()
BUILD = Path('build/a7/research/elegant')


def build(n):
    BUILD.mkdir(parents=True, exist_ok=True)
    subprocess.run(['clang++', '-std=c++17', '-O3', f'-DNN={n}', '-o', BUILD / f'nearsym{n}',
                    'a7/research/elegant/nearsym.cpp'], check=True)


def run(H, target, n, cap=900):
    """All H-invariant legal sets of size >= target. H must preserve the z axis."""
    orbits, seen = [], set()
    for p in product(range(n), repeat=3):
        if p not in seen:
            o = sorted({apply(g, p, n) for g in H})
            seen |= set(o)
            orbits.append(o)
    level = lambda o: tuple(sorted({q[2] for q in o}))
    keys = sorted({level(o) for o in orbits})
    rows = [f'{len(orbits)} {len(keys)} {target} {cap}'] + [
        ' '.join(map(str, [keys.index(level(o)), len(o)] + [n * n * a + n * b + c for a, b, c in o])) for o in orbits]
    r = subprocess.run([BUILD / f'nearsym{n}'], input='\n'.join(rows), text=True, capture_output=True, check=True)
    assert 'COMPLETE' in r.stderr, r.stderr[-300:]
    return {tuple(sorted(p for i in map(int, l.split()[1:]) for p in orbits[i])) for l in r.stdout.splitlines()}


def free(n, U, lines):
    s, bad = set(U), set(U)
    for l in lines:
        k = len(s.intersection(l))
        assert k <= 2
        if k == 2:
            bad |= set(l)
    return n ** 3 - len(bad)


def on_axis(D):
    return [H for H in sorted({conjugate(D, g, INV) for g in G}, key=sorted) if all(g[0][2] == 2 for g in H)]


def optima(n, k):
    out = set()
    for M in range((k + n - 1) // n, 2 * n + 1):
        for j in range((n + 1) // 2):
            for l in subprocess.check_output([f'build/a7/budget/b{n}', str(k), str(M), str(j)], text=True).splitlines()[:-1]:
                s = [tuple(map(int, c)) for c in l.split()[1:]]
                out |= {tuple(sorted(apply(g, p, n) for p in s)) for g in G}
    return out


if __name__ == '__main__':
    build(5), build(7)
    forty = optima(5, 40)
    assert len(forty) == 4898
    for D in subgroup_classes():
        if len(D) in (2, 4, 8):
            for H in on_axis(D):
                assert run(H, 40, 5) == {s for s in forty if all({apply(g, p, 5) for p in s} == set(s) for g in H)}
    print('side-five control passed', flush=True)
    lines = grid_lines(7)
    for D in subgroup_classes():
        if len(D) in (4, 8):
            H = max(on_axis(D), key=lambda H: sum(g[1][2] == 1 for g in H))
            kind = 'cyclic' if len(D) == 4 and any(compose(g, g) != IDENTITY for g in D) else 'other'
            R = run(H, 72 if len(D) == 4 else 68, 7)
            print(len(D), kind, sorted(H)[:3], 'sets', len(R), '(size, free cells)',
                  sorted({(len(U), free(7, U, lines)) for U in R}), flush=True)
            assert all(len(U) == (72 if len(D) == 4 else 68) and free(7, U, lines) == 0 for U in R)
