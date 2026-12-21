"""Uniform density t* of every plane section of the 7^3 cube.

t*(R) = max t such that t * 1_R lies in the convex hull of the legal
(no-three-collinear) subsets of R. By LP duality, t*(R) is the minimum
over nonnegative weights w on R with sum 1 of max_S w(S). If t*(R) >=
75/343 for every section R, then the uniform point 75/343 satisfies every
valid linear inequality supported on one plane section, so no weighted
or typed system of plane-local inequalities can prove a(7) <= 74.

A section with k points has t* >= 2/k (uniform random pair), so only
sections with k >= 10 are solved. Column generation: HiGHS master,
CP-SAT exact max-weight pricing. The reported lower bound comes from the
primal mixture, rechecked in exact rationals.

usage: python section_tstar.py [threads] [maxcoef]
"""
import itertools, math, sys
from fractions import Fraction
from multiprocessing import Pool
import numpy as np
from scipy.optimize import linprog
from ortools.sat.python import cp_model

N = 7
TARGET = Fraction(75, 343)
PTS = [(x, y, z) for x in range(N) for y in range(N) for z in range(N)]


def syms():
    out = []
    for perm in itertools.permutations(range(3)):
        for flips in itertools.product((0, 1), repeat=3):
            def f(p, perm=perm, flips=flips):
                q = [p[perm[i]] for i in range(3)]
                return tuple(N - 1 - q[i] if flips[i] else q[i] for i in range(3))
            out.append(f)
    return out


SYMS = syms()


def sections(maxcoef):
    seen = {}
    for a in range(maxcoef + 1):
        for b in range(a, maxcoef + 1):
            for c in range(max(b, 1), maxcoef + 1):
                if math.gcd(math.gcd(a, b), c) != 1:
                    continue
                by = {}
                for p in PTS:
                    by.setdefault(a * p[0] + b * p[1] + c * p[2], []).append(p)
                for d, sec in by.items():
                    if len(sec) < 10:
                        continue
                    key = min(tuple(sorted(g(p) for p in sec)) for g in SYMS)
                    if key not in seen:
                        seen[key] = ((a, b, c), d)
    return seen


def collinear(p, q, r):
    u = [q[i] - p[i] for i in range(3)]
    v = [r[i] - p[i] for i in range(3)]
    return (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2],
            u[0] * v[1] - u[1] * v[0]) == (0, 0, 0)


def legal(S, triples):
    s = set(S)
    return not any(t[0] in s and t[1] in s and t[2] in s for t in triples)


def solve(args):
    key, normal, d = args
    pts = list(key)
    k = len(pts)
    idx = {p: i for i, p in enumerate(pts)}
    triples = [(i, j, l) for i, j, l in itertools.combinations(range(k), 3)
               if collinear(pts[i], pts[j], pts[l])]
    if not triples:
        return normal, d, k, 0, Fraction(1), 1.0, 0
    stab = []
    ps = set(pts)
    for g in SYMS:
        if all(g(p) in ps for p in pts):
            stab.append([idx[g(p)] for p in pts])

    cols = set()

    def add(S):
        for perm in stab:
            cols.add(tuple(sorted(perm[i] for i in S)))

    for i, j in itertools.combinations(range(k), 2):
        add((i, j))

    def price(w):
        m = cp_model.CpModel()
        xs = [m.NewBoolVar("") for _ in range(k)]
        for t in triples:
            m.Add(xs[t[0]] + xs[t[1]] + xs[t[2]] <= 2)
        W = [int(round(wi * 1e7)) for wi in w]
        m.Maximize(sum(W[i] * xs[i] for i in range(k)))
        s = cp_model.CpSolver()
        s.parameters.num_workers = 1
        s.Solve(m)
        S = tuple(i for i in range(k) if s.Value(xs[i]))
        return S, sum(w[i] for i in S)

    it = 0
    while True:
        it += 1
        cl = sorted(cols)
        A = np.zeros((k, len(cl)))
        for j, S in enumerate(cl):
            A[list(S), j] = 1
        # variables: lambda (len cl), t ; maximize t
        nc = len(cl)
        c = np.zeros(nc + 1); c[-1] = -1
        Aub = np.hstack([-A, np.ones((k, 1))])
        res = linprog(c, A_ub=Aub, b_ub=np.zeros(k),
                      A_eq=np.hstack([np.ones((1, nc)), [[0]]]), b_eq=[1],
                      bounds=[(0, None)] * (nc + 1), method="highs")
        t = -res.fun
        w = np.maximum(-res.ineqlin.marginals, 0)
        w = w / w.sum()
        S, val = price(w)
        if val <= t + 1e-7 or it > 2000:
            break
        add(S)
    lam = res.x[:-1]
    # exact lower bound from the primal mixture
    support = [(cl[j], Fraction(lam[j]).limit_denominator(10**9))
               for j in range(nc) if lam[j] > 1e-12]
    for S, _ in support:
        assert legal(S, triples)
    tot = sum(f for _, f in support)
    marg = [Fraction(0)] * k
    for S, f in support:
        for i in S:
            marg[i] += f / tot
    lower = min(marg)
    return normal, d, k, len(triples), lower, val, it


def main():
    threads = int(sys.argv[1]) if len(sys.argv) > 1 else 10
    maxcoef = int(sys.argv[2]) if len(sys.argv) > 2 else 12
    secs = sections(maxcoef)
    jobs = [(key, n, d) for key, (n, d) in secs.items()]
    jobs.sort(key=lambda j: -len(j[0]))
    print(f"{len(jobs)} sections with >= 10 points up to symmetry "
          f"(normals with coefficients <= {maxcoef})", flush=True)
    worst = None
    with Pool(threads) as pool:
        for normal, d, k, nt, lower, upper, it in pool.imap_unordered(solve, jobs):
            flag = "  <-- BELOW 75/343" if lower < TARGET else ""
            print(f"normal={normal} d={d} k={k} triples={nt} "
                  f"t*>={float(lower):.5f} (dual {upper:.5f}, {it} it){flag}",
                  flush=True)
            if worst is None or lower < worst[0]:
                worst = (lower, normal, d, k)
    print(f"min certified t* = {float(worst[0]):.5f} at {worst[1:]}; "
          f"75/343 = {float(TARGET):.5f}")


if __name__ == "__main__":
    main()
