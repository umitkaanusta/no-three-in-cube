"""Doubly blocked sets: every empty cell lies on at least two secants (EXTREMAL.md, Section 11).

    build/a7/research/venv/bin/python a7/research/extremal/doubly_blocked.py 5                # all optima of side five
    build/a7/research/venv/bin/python a7/research/extremal/doubly_blocked.py 7 PART PARTS     # archived 73s, 50 seconds each
Side 7 asks, for each involution t, whether S | tS holds a t-invariant legal set of |S| points.
"""
import sys
import time
from collections import Counter
from itertools import product
from ortools.sat.python import cp_model
sys.path[:0] = ['.', 'a7/research/elegant', 'a7/research/bridges']
from model import IDENTITY, apply, cube_group, grid_lines  # noqa: E402
from symmetrise import INVOLUTIONS, symmetrise  # noqa: E402

G = cube_group()


def least_b(s, n, lines):
    s, b = set(s), Counter()
    for l in lines:
        if sum(p in s for p in l) == 2:
            b.update(p for p in l if p not in s)
    return min(b[p] for p in product(range(n), repeat=3) if p not in s)


def reaches(s, t, n, lines, limit):
    """True, False or None (undecided): a t-invariant legal subset of S | tS with |S| points."""
    s, orbit = set(s), {}
    for p in s:
        o = frozenset((p, apply(t, p, n)))
        orbit.update((q, o) for q in o)
    m = cp_model.CpModel()
    x = {o: m.NewBoolVar('') for o in set(orbit.values())}
    for l in lines:
        c = Counter(orbit[p] for p in l if p in orbit)
        if sum(c.values()) > 2:
            m.Add(sum(k * x[o] for o, k in c.items()) <= 2)
    m.Add(sum(len(o) * v for o, v in x.items()) >= len(s))
    r = cp_model.CpSolver()
    r.parameters.num_workers, r.parameters.max_time_in_seconds = 1, limit
    return {cp_model.OPTIMAL: True, cp_model.FEASIBLE: True, cp_model.INFEASIBLE: False}.get(r.Solve(m))


if __name__ == '__main__':
    n, lines, start = int(sys.argv[1]), grid_lines(int(sys.argv[1])), time.time()
    if n == 5:
        from nearsym import optima
        classes = sorted({min(tuple(sorted(apply(g, p, 5) for p in s)) for g in G) for s in optima(5, 40)})
        table = Counter()
        for s in classes:
            symmetric = any({apply(g, p, 5) for p in s} == set(s) for g in G if g != IDENTITY)
            size = None if symmetric else max(symmetrise(s, t, 5, lines) for t in INVOLUTIONS)
            table['b >= 2' if least_b(s, 5, lines) >= 2 else 'b <= 1', 'symmetric' if symmetric else size] += 1
        for k, v in sorted(table.items(), key=str):
            print(k, v)
    else:
        from symmetry import archive
        sets = list(archive())
        if sys.argv[2] == '0':
            print('archive: size, least b, number', sorted(Counter((len(s), least_b(s, 7, lines)) for s in sets).items()), flush=True)
        far = [s for s in sets if len(s) == 73 and
               min(sum(apply(t, p, 7) not in set(s) for p in s) for t in INVOLUTIONS) >= 19]
        part, parts = int(sys.argv[2]), int(sys.argv[3])
        for i in range(part, len(far), parts):
            left = 50 - (time.time() - start)
            if left < 5:
                break
            r = Counter(reaches(far[i], t, 7, lines, max(1, min(6, 50 - (time.time() - start)))) for t in INVOLUTIONS)
            print('73 number', i, 'of', len(far), 'least b', least_b(far[i], 7, lines), 'reaches 73:', r[True], 'cannot:', r[False],
                  'undecided:', r[None], flush=True)
