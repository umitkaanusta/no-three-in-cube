"""t* for slabs of z layers H of the 7^3 cube (see section_tstar.py).

t*(R) = max t with t*1_R in conv(legal subsets of R) = min over weights
w >= 0 of max_S w(S) / w(R). Weights are taken invariant under the
stabilizer of R (D4 on xy, plus z reflection when H is symmetric), which
loses nothing by convexity, so the master LP works on orbit variables.

usage: python slab_tstar.py H [pricing_seconds] [threads]   e.g. H=012

Optional env: STOP=a/b stops as soon as the primal mixture reaches t >= a/b
and certifies it in exact rationals (every set re-checked legal on R, the
mixture rationalized, every cell's marginal >= a/b); the certificate is written
to CERT=path if given. TLIMIT=seconds caps the whole run.
SEEDS=path adds starting columns: every set in the file (archive7.txt
format) under all 48 cube symmetries, restricted to R. A subset of a legal
set is legal, so these columns are legal on R; certify() rechecks anyway.
"""
import os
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
    sets = []
    stop = Fraction(os.environ["STOP"]) if "STOP" in os.environ else None
    tlimit = float(os.environ.get("TLIMIT", "inf"))

    def certify(lam):
        """Exact check that a rational mixture of legal sets and their images
        under G puts marginal >= stop on every cell of R."""
        q = [Fraction(x).limit_denominator(10**6) if x > 1e-12 else Fraction(0) for x in lam]
        tot = sum(q)
        q = [x / tot for x in q]
        marg = [Fraction(0)] * k
        for qj, S in zip(q, sets):
            if not qj:
                continue
            Ss = set(S)
            for l in L:  # legality on R
                assert sum(i in Ss for i in l) <= 2, "illegal column"
            for g in G:  # symmetrize: average of the images
                for i in S:
                    marg[idx[g(R[i])]] += qj / len(G)
        mn = min(marg)
        return mn, sum(1 for x in q if x)

    def addset(S):
        sets.append(list(S))
        v = np.zeros(no)
        for i in S:
            v[orb[i]] += 1
        cols.append(v / sizes)  # average marginal per orbit after symmetrizing

    for i, j in itertools.combinations(range(k), 2):
        if orb[i] <= orb[j] and i == orbits[orb[i]][0]:
            addset((i, j))

    if "SEEDS" in os.environ:
        seen = set()
        syms = []
        for perm in itertools.permutations(range(3)):
            for fl in itertools.product((0, 1), repeat=3):
                syms.append((perm, fl))
        for line in open(os.environ["SEEDS"]):
            pts = [tuple(int(c) for c in t) for t in line.split()[3:] if len(t) == 3 and t.isdigit()]
            for perm, fl in syms:
                img = [tuple(N - 1 - p[perm[i]] if fl[i] else p[perm[i]] for i in range(3)) for p in pts]
                S = tuple(sorted(idx[q] for q in img if q in idx))
                if len(S) >= 2 and S not in seen:
                    seen.add(S)
                    addset(S)
        print(f"seed columns: {len(seen)}", flush=True)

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
        if stop is not None and t >= float(stop) + 1e-6:
            mn, used = certify(res.x[:-1])
            ok = mn >= stop
            print(f"CERT H={H}: exact min marginal {float(mn):.6f} = {mn} "
                  f"{'>=' if ok else '<'} {stop} using {used} sets; {'PASS' if ok else 'FAIL'}", flush=True)
            if ok:
                if "CERT" in os.environ:
                    with open(os.environ["CERT"], "w") as f:
                        lam = res.x[:-1]
                        for x, S in zip(lam, sets):
                            if x > 1e-12:
                                f.write(f"{Fraction(x).limit_denominator(10**6)} " + " ".join("%d%d%d" % R[i] for i in S) + "\n")
                break
        if time.time() - t0 > tlimit:
            print(f"TIMEOUT H={H} at t>={t:.5f}", flush=True)
            break
        if val <= t + 1e-7:
            break
        addset(S)
    print(f"RESULT H={H}: {t:.5f} <= t* <= {ub:.5f}  (75/343 = {75/343:.5f})")


if __name__ == "__main__":
    main()
