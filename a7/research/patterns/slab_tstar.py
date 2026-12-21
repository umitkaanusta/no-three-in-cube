"""t* for slabs of z layers H of the 7^3 cube (see section_tstar.py).

t*(R) = max t with t*1_R in conv(legal subsets of R) = min over weights
w >= 0 of max_S w(S) / w(R). Weights are taken invariant under the
stabilizer of R (D4 on xy, plus z reflection when H is symmetric), which
loses nothing by convexity, so the master LP works on orbit variables.

usage: python slab_tstar.py H [pricing_seconds] [threads]   e.g. H=012
"""
import itertools, math, sys, time
from fractions import Fraction
import numpy as np
from scipy.optimize import linprog
from ortools.sat.python import cp_model

N = 7


def lines_in(region):
    rs = set(region)
    seen, out = set(), []
    for p, q in itertools.combinations(sorted(region), 2):
        d = [q[i] - p[i] for i in range(3)]
        g = math.gcd(math.gcd(abs(d[0]), abs(d[1])), abs(d[2]))
        s = [x // g for x in d]
        # walk back to the first cube point of the line
        a = list(p)
        while all(0 <= a[i] - s[i] < N for i in range(3)):
            a = [a[i] - s[i] for i in range(3)]
        pts = []
        while all(0 <= a[i] < N for i in range(3)):
            if tuple(a) in rs:
                pts.append(tuple(a))
            a = [a[i] + s[i] for i in range(3)]
        key = tuple(pts)
        if len(pts) >= 3 and key not in seen:
            seen.add(key)
            out.append(pts)
    return out


def stabilizer(H):
    gs = []
    zflip = sorted(N - 1 - h for h in H) == sorted(H)
    for swap in (0, 1):
        for fx in (0, 1):
            for fy in (0, 1):
                for fz in ((0, 1) if zflip else (0,)):
                    def g(p, swap=swap, fx=fx, fy=fy, fz=fz):
                        x, y, z = p
                        if swap:
                            x, y = y, x
                        if fx: x = N - 1 - x
                        if fy: y = N - 1 - y
                        if fz: z = N - 1 - z
                        return (x, y, z)
                    gs.append(g)
    return gs


def main():
    H = [int(c) for c in sys.argv[1]]
    secs = float(sys.argv[2]) if len(sys.argv) > 2 else 600
    threads = int(sys.argv[3]) if len(sys.argv) > 3 else 8
    R = [(x, y, z) for z in H for x in range(N) for y in range(N)]
    k = len(R)
    idx = {p: i for i, p in enumerate(R)}
    L = [[idx[p] for p in l] for l in lines_in(R)]
    G = stabilizer(H)
    orb = [-1] * k
    orbits = []
    for i, p in enumerate(R):
        if orb[i] < 0:
            o = sorted({idx[g(p)] for g in G})
            for j in o:
                orb[j] = len(orbits)
            orbits.append(o)
    no = len(orbits)
    sizes = np.array([len(o) for o in orbits], float)
    print(f"H={H} cells={k} lines>=3={len(L)} orbits={no}", flush=True)

    # columns are orbit-count vectors of legal sets (symmetrized mixtures)
    cols = []

    def addset(S):
        v = np.zeros(no)
        for i in S:
            v[orb[i]] += 1
        cols.append(v / sizes)  # average marginal per orbit after symmetrizing

    for i, j in itertools.combinations(range(k), 2):
        if orb[i] <= orb[j] and i == orbits[orb[i]][0]:
            addset((i, j))

    m = cp_model.CpModel()
    xs = [m.NewBoolVar("") for _ in range(k)]
    for l in L:
        m.Add(sum(xs[i] for i in l) <= 2)
    best_set = None
    t0 = time.time()
    it = 0
    while True:
        it += 1
        A = np.array(cols).T  # no x ncols
        nc = A.shape[1]
        c = np.zeros(nc + 1); c[-1] = -1
        res = linprog(c, A_ub=np.hstack([-A, np.ones((no, 1))]), b_ub=np.zeros(no),
                      A_eq=np.hstack([np.ones((1, nc)), [[0]]]), b_eq=[1],
                      bounds=[(0, None)] * (nc + 1), method="highs")
        t = -res.fun
        u = np.maximum(-res.ineqlin.marginals, 0)  # orbit dual, sum = 1
        w = np.array([u[orb[i]] / sizes[orb[i]] for i in range(k)])  # per cell, sum 1
        W = [int(round(wi * 1e8)) for wi in w]
        m.ClearObjective() if hasattr(m, "ClearObjective") else None
        m.Maximize(sum(W[i] * xs[i] for i in range(k)))
        if best_set is not None:
            m.ClearHints()
            for i in range(k):
                m.AddHint(xs[i], i in best_set)
        s = cp_model.CpSolver()
        s.parameters.max_time_in_seconds = secs
        s.parameters.num_workers = threads
        st = s.Solve(m)
        S = [i for i in range(k) if s.Value(xs[i])]
        best_set = set(S)
        val = sum(w[i] for i in S)
        ub = s.BestObjectiveBound() / 1e8  # proven upper bound on max_S w(S)
        exact = st == cp_model.OPTIMAL
        print(f"it={it} primal t>={t:.5f}  dual max_S w(S)<={ub:.5f} "
              f"(found {val:.5f}, |S|={len(S)}, {'opt' if exact else 'timeout'}) "
              f"{time.time()-t0:.0f}s", flush=True)
        if val <= t + 1e-7:
            break
        addset(S)
    print(f"RESULT H={H}: {t:.5f} <= t* <= {ub:.5f}  (75/343 = {75/343:.5f})")


if __name__ == "__main__":
    main()
