"""Obstruction systems of extremal and stuck pairs (S, t), see ../EXTREMAL.md.

    build/a7/research/venv/bin/python a7/research/extremal/structure.py small      # n = 3 (scaled into side seven) and 5
    build/a7/research/venv/bin/python a7/research/extremal/structure.py far PART PARTS     # archived 73s far from symmetric
"""
import sys
import time
from collections import Counter
from itertools import combinations, product
import numpy as np
from ortools.sat.python import cp_model
from scipy.sparse import csr_matrix
from scipy.sparse.csgraph import connected_components, maximum_bipartite_matching
sys.path[:0] = ['.', 'a7/research/elegant', 'a7/research/bridges', 'a7/research/extremal']
from model import apply, grid_lines  # noqa: E402
from solved import INVOL, REPS, kind, records  # noqa: E402


def improve(S, t, n, lines, seconds=8, strict=1):
    """Exact: does S | tS contain a legal |S|-set with larger overlap? Core deletions allowed."""
    tm = {p: apply(t, p, n) for p in S}
    U = set(S) | set(tm.values())
    m = cp_model.CpModel()
    x = {p: m.NewBoolVar('') for p in U}
    for l in lines:
        c = [x[p] for p in l if p in U]
        if len(c) > 2:
            m.Add(sum(c) <= 2)
    m.Add(sum(x.values()) == len(S))
    both = []
    for p in U:
        q = apply(t, p, n)
        if p == q:
            both.append(x[p])
        elif p < q:
            z = m.NewBoolVar('')
            m.AddImplication(z, x[p])
            m.AddImplication(z, x[q])
            both.append(2 * z)
    m.Add(sum(both) >= len(set(S) & set(tm.values())) + strict)
    s = cp_model.CpSolver()
    s.parameters.num_workers, s.parameters.max_time_in_seconds = 1, seconds
    r = s.Solve(m)
    return {cp_model.OPTIMAL: 'yes', cp_model.FEASIBLE: 'yes', cp_model.INFEASIBLE: 'no'}.get(r, '?')


def system(S, t, n, lines):
    """Conflict hypergraph H on D and the graph of core conflicts, with their basic invariants."""
    D, tm, rec = records(S, t, n, lines)
    ids = {p: i for i, p in enumerate(sorted(D))}
    k, back = len(D), {tm[p]: p for p in D}
    H, core, colours, fixed = set(), set(), {}, set()
    U = S | set(back)
    for l in lines:
        for tri in combinations([p for p in l if p in U], 3):
            e = frozenset(ids[q] for q in (p if p in D else back.get(p) for p in tri) if q in ids)
            H.add(e)
            c = [p for p in tri if p not in D and p not in back]
            if c:
                (core if len(e) == 2 else fixed).add(e)
                colours.setdefault(e, set()).add(c[0])
    b = [len(r) for r in rec.values()]
    m = cp_model.CpModel()
    y = [m.NewBoolVar('') for _ in range(k)]
    for e in H:
        m.Add(sum(y[i] for i in e) <= len(e) - 1)
    m.Maximize(sum(y))
    s = cp_model.CpSolver()
    s.parameters.num_workers, s.parameters.max_time_in_seconds = 1, 5
    alpha = int(s.ObjectiveValue()) if s.Solve(m) == cp_model.OPTIMAL else None
    A = np.zeros((k, k), int)
    for e in core:
        i, j = e
        A[i, j] = A[j, i] = 1

    def two_matching(keep):
        return (maximum_bipartite_matching(csr_matrix(A[np.ix_(keep, keep)])) >= 0).all() if keep else True
    link = np.zeros((k, k), int)
    for e in H:
        for i, j in combinations(e, 2):
            link[i, j] = 1
    two = sum(1 for r in rec.values() for d, c in r if len(d) == 2)
    return dict(k=k, b=(min(b), round(sum(b) / k, 1)), two_D=round(two / sum(b), 2), singletons=len(fixed), core_edges=len(core),
                triangles=int(round(np.trace(np.linalg.matrix_power(A, 3)) / 6)), alpha=alpha, need=-(-k // 2),
                components=int(connected_components(csr_matrix(link), directed=False)[0]),
                core_graph_2_bicritical=bool(all(two_matching([j for j in range(k) if j != i]) for i in range(k))))


def small():
    seven = grid_lines(7)
    from nearsym import optima
    for name in ('inversion', 'coordinate mirror', 'edge half-turn'):
        S = frozenset(tuple(3 * c for c in p) for p in sorted(optima(3, 16))[0])
        assert all(len(S.intersection(l)) <= 2 for l in seven)
        t = REPS[name]
        print('n=3 optimum on {0,3,6}^3 in side seven,', name, '| improvement', improve(S, t, 7, seven), system(S, t, 7, seven))
    five = sorted(optima(5, 40))
    lines, t = grid_lines(5), REPS['coordinate mirror']
    S = min((frozenset(s) for s in five), key=lambda s: sum(apply(t, p, 5) not in s for p in s))
    print('n=5 extremal, coordinate mirror | improvement', improve(S, t, 5, lines), system(S, t, 5, lines), flush=True)


def far(part, parts):
    from symmetry import archive
    lines, start = grid_lines(7), time.time()
    todo = []
    for s in archive():
        S = frozenset(s)
        if len(S) == 73:
            rho = {t: sum(apply(t, p, 7) not in S for p in S) for t in INVOL}
            if min(rho.values()) >= 6:
                todo.append((S, min(rho, key=rho.get)))
    for S, t in todo[part::parts]:
        if time.time() - start > 45:
            print('time limit')
            break
        r = system(S, t, 7, lines)
        print('FAR', kind(t).replace(' ', '-'), 'improvement', improve(S, t, 7, lines, 5), r, flush=True)


if __name__ == '__main__':
    small() if sys.argv[1] == 'small' else far(int(sys.argv[2]), int(sys.argv[3]))
