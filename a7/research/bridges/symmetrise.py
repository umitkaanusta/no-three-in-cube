"""Largest t-invariant legal subset of S | tS over the 19 involutions t (Section 2 of ../BRIDGES.md).

    build/a7/research/venv/bin/python a7/research/bridges/symmetrise.py 5|7 PART PARTS     # from the repository root
"""
import sys
import time
from collections import Counter
from ortools.sat.python import cp_model
sys.path[:0] = ['.', 'a7/research/elegant', 'a7/research/bridges']
from model import IDENTITY, apply, compose, cube_group, grid_lines  # noqa: E402

G = cube_group()
INVOLUTIONS = [g for g in G if g != IDENTITY and compose(g, g) == IDENTITY]


def symmetrise(S, t, n, lines):
    """Exact maximum size, or None on a timeout."""
    S = set(S)
    orbit = {}
    for p in S:
        o = frozenset((p, apply(t, p, n)))
        for q in o:
            orbit[q] = o
    m = cp_model.CpModel()
    x = {o: m.NewBoolVar('') for o in set(orbit.values())}
    for c in {tuple(sorted(Counter(x[orbit[p]].Index() for p in l if p in orbit).items())) for l in lines}:
        if sum(k for _, k in c) > 2:
            m.Add(sum(k * m.GetBoolVarFromProtoIndex(i) for i, k in c) <= 2)
    m.Maximize(sum(len(o) * v for o, v in x.items()))
    s = cp_model.CpSolver()
    s.parameters.num_workers, s.parameters.max_time_in_seconds = 1, 5
    return int(s.ObjectiveValue()) if s.Solve(m) == cp_model.OPTIMAL else None


if __name__ == '__main__':
    n, part, parts = map(int, sys.argv[1:4])
    if n == 5:
        from nearsym import optima
        sets = sorted({min(tuple(sorted(apply(g, p, 5) for p in s)) for g in G) for s in optima(5, 40)})
    else:
        from symmetry import archive
        sets = [s for s in archive() if len(s) == 73]
    lines, start = grid_lines(n), time.time()
    sets = [s for s in sets if all({apply(g, p, n) for p in s} != set(s) for g in G if g != IDENTITY)][part::parts]
    for s in sets:
        if time.time() - start > 50:
            print('stopped at the time limit', flush=True)
            break
        size = [symmetrise(s, t, n, lines) for t in INVOLUTIONS]
        rho = [sum(apply(t, p, n) not in set(s) for p in s) for t in INVOLUTIONS]
        good = [v for v in size if v is not None]
        print('RESULT size', len(s), 'delta', min(rho), 'best symmetrised', max(good), 'timeouts', size.count(None), flush=True)
