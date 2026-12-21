"""CP-SAT cases behind the near-symmetry theorem in ../ELEGANT.md (C6 and pairs generating S3, D6, A4).

    build/a7/research/venv/bin/python a7/research/elegant/nearsym_sat.py     # about 2 minutes on 8 threads

A 75 with one displaced point per generator is a union U of full orbits of H plus proper parts of
at most two orbits, and every cell of those orbits is free for U.
`pair` states the problem on all 343 cells. `core` enumerates every candidate U.
"""
import sys
from collections import Counter
from itertools import combinations, product
from ortools.sat.python import cp_model
sys.path.insert(0, '.')
from model import IDENTITY, apply, compose, cube_group, generated_by, grid_lines  # noqa: E402

V, LINES = list(product(range(7), repeat=3)), grid_lines(7)


def solver(seconds=600):
    s = cp_model.CpSolver()
    s.parameters.num_workers, s.parameters.max_time_in_seconds = 8, seconds
    return s


def orbits(H):
    out, where = [], {}
    for p in V:
        if p not in where:
            o = sorted({apply(g, p, 7) for g in H})
            where.update({q: len(out) for q in o})
            out.append(o)
    return out, where


def pair(gens, size=75):
    m = cp_model.CpModel()
    x = {p: m.NewBoolVar('') for p in V}
    part = []
    for o in orbits(generated_by(gens))[0]:
        if len(o) > 1:
            part.append(m.NewBoolVar(''))
            for a, b in zip(o, o[1:]):
                m.Add(x[a] == x[b]).OnlyEnforceIf(part[-1].Not())
    m.Add(sum(part) <= len(gens))
    m.Add(sum(x.values()) == size)
    for l in LINES:
        m.Add(sum(x[p] for p in l) <= 2)
    for t in gens:
        exits = []
        for p in V:
            q = apply(t, p, 7)
            if q != p:
                e = m.NewBoolVar('')
                exits.append(e)
                m.AddBoolOr([e, x[p].Not(), x[q]])
                m.AddImplication(e, x[p])
                m.AddImplication(e, x[q].Not())
        m.Add(sum(exits) == 1)
    s = solver()
    return s.StatusName(s.Solve(m))


def core(gens, least, seconds=600):
    """Every H-invariant legal U, |U| >= least, with a free orbit and |U| + |free cells| >= 75."""
    orb, where = orbits(generated_by(gens))
    m = cp_model.CpModel()
    x = [m.NewBoolVar('') for _ in orb]
    f = [m.NewBoolVar('') for _ in orb]
    for c in {tuple(sorted(Counter(where[p] for p in l).items())) for l in LINES}:
        m.Add(sum(k * x[o] for o, k in c) <= 2)
        for o, _ in c:
            m.Add(sum(k * x[q] for q, k in c if q != o) <= 1).OnlyEnforceIf(f[o])
    for a, b in zip(x, f):
        m.Add(a + b <= 1)
    size = sum(len(o) * a for o, a in zip(orb, x))
    m.Add(size >= least)
    m.Add(sum(f) >= 1)
    m.Add(size + sum(len(o) * b for o, b in zip(orb, f)) >= 75)
    found = []
    while True:
        s = solver(seconds)
        status = s.Solve(m)
        if status not in (cp_model.OPTIMAL, cp_model.FEASIBLE):
            return s.StatusName(status), found
        on = {i for i in range(len(orb)) if s.Value(x[i])}
        U = {p for i in on for p in orb[i]}
        bad = U.union(*(l for l in LINES if len(U.intersection(l)) == 2))
        F = [p for p in V if p not in bad]
        two = any(all(len((U | {a, b}).intersection(l)) <= 2 for l in LINES) for a in F for b in F if a < b)
        found.append((len(U), len(F), 'two can be added' if two else 'at most one can be added'))
        m.AddBoolOr([x[i].Not() if i in on else x[i] for i in range(len(orb))])


def partial_points():
    """For pairs of involutions by order of the product: number of pairs, most points in partial orbits."""
    G, best, count = cube_group(), Counter(), Counter()
    inv = [g for g in G if g != IDENTITY and compose(g, g) == IDENTITY]
    for t, u in combinations(inv, 2):
        H = generated_by([t, u])
        top = Counter()
        for o in orbits(H)[0]:
            for bits in range(1, 2 ** len(o) - 1):
                A = {p for i, p in enumerate(o) if bits >> i & 1}
                k = tuple(sum(apply(g, p, 7) not in A for p in A) for g in (t, u))
                assert k != (0, 0)
                if max(k) <= 1:
                    top[k] = max(top[k], len(A))
        two = top[1, 0] + top[0, 1] if top[1, 0] and top[0, 1] else 0
        order = len(H) // 2
        count[order] += 1
        best[order] = max(best[order], top[1, 1], two)
    return {k: (count[k], best[k]) for k in sorted(count)}


def largest(gens):
    """Exact maximum size of an invariant legal set."""
    orb, where = orbits(generated_by(gens))
    m = cp_model.CpModel()
    x = [m.NewBoolVar('') for _ in orb]
    for l in LINES:
        m.Add(sum(k * x[o] for o, k in Counter(where[p] for p in l).items()) <= 2)
    m.Maximize(sum(len(o) * a for o, a in zip(orb, x)))
    s = solver()
    return s.StatusName(s.Solve(m)), s.ObjectiveValue()


if __name__ == '__main__':
    print('order of tu: (pairs, most points in partial orbits)', partial_points(), flush=True)
    print('largest C6-invariant set', largest([((1, 2, 0), (-1, -1, -1))]), flush=True)
    r, r2 = ((1, 2, 0), (1, 1, 1)), ((1, 2, 0), (1, -1, -1))
    half1, half2 = ((0, 2, 1), (-1, -1, -1)), ((1, 0, 2), (-1, -1, -1))
    mir1, mir2 = ((0, 2, 1), (1, -1, -1)), ((1, 0, 2), (-1, -1, 1))
    print('control A4, size 61:', pair([r, r2], 61), flush=True)
    print('A4:', pair([r, r2]), flush=True)
    print('D6:', pair([half1, mir2]), flush=True)
    print('C6:', core([((1, 2, 0), (-1, -1, -1))], 70), flush=True)
    print('S3, half turns:', core([half1, half2], 70), flush=True)
    print('S3, mirrors:', core([mir1, mir2], 70), flush=True)
