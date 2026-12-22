"""For the saved 74, look for Y with |Y|=s such that the free cells of T-Y can be coloured with s colours,
cells of one colour being pairwise incompatible (DEPTH.md, Section 8). Every colouring found is checked from scratch.
usage: colour.py SECONDS SEED [FILE]   search, saving the best colouring
       colour.py check FILE             verify a saved colouring"""
import random, sys, time
from itertools import combinations, product
from pathlib import Path
import numpy as np
cells = np.array(list(product(range(7), repeat=3))); V = 343
line = next(l for l in open(Path(__file__).parent.parent / "shared/archive7.txt") if l.startswith("74 "))
W = [int(x[0]) * 49 + int(x[1]) * 7 + int(x[2]) for x in line.split()[3:]]
D = cells[None] - cells[:, None]
COL = np.zeros((V, V, V), bool)                        # COL[p,q,r]: collinear, distinct
for p in range(V):
    c = np.cross(D[p][:, None], D[p][None]); m = ~c.any(2)
    m[p] = m[:, p] = False; m[np.arange(V), np.arange(V)] = False; COL[p] = m


def graph(P):
    P = np.array(P); block = COL[np.ix_(P, P)].any((0, 1)); block[P] = True
    F = np.nonzero(~block)[0]
    return F, ~COL[np.ix_(P, F, F)].any(0) & ~np.eye(len(F), dtype=bool)   # True = compatible


def colour(F, A, Y, s, rng, tries=20):
    n = len(F); pos = {f: i for i, f in enumerate(F)}; start = [pos[y] for y in Y]
    rest = [i for i in range(n) if F[i] not in Y]
    for _ in range(tries):
        cl = [[i] for i in start]; todo = set(rest); ok = True
        opt = {v: [k for k in range(s) if not A[v, start[k]]] for v in todo}
        while todo:
            v = min(todo, key=lambda u: (len(opt[u]), rng.random()))
            if not opt[v]: ok = False; break
            k = min(opt[v], key=lambda k: (sum(k in opt[u] and A[u, v] for u in todo if u != v), rng.random()))
            cl[k].append(v); todo.remove(v)
            for u in todo:
                if k in opt[u] and A[u, v]: opt[u].remove(k)
        if ok: return cl
    return None


def check(path):
    rows = [[int(x[0]) * 49 + int(x[1]) * 7 + int(x[2]) for x in l.split()] for l in open(path)]
    P, cl = rows[0], rows[1:]; F, A = graph(P)
    assert sorted(x for c in cl for x in c) == list(F) and len(P) + len(cl) == 74
    assert all(any(COL[p, a, b] for p in P) for c in cl for a, b in combinations(c, 2))
    assert not COL[np.ix_(P, P, P)].any()
    print(f"verified: {len(P)} points, {len(F)} free cells, {len(cl)} colours, so legal supersets have at most 74 points")


if __name__ == "__main__":
    if sys.argv[1] == "check": check(sys.argv[2]); sys.exit()
    t0 = time.time(); rng = random.Random(int(sys.argv[2])); best = 0
    s = 24; Y = rng.sample(W, s); F, A = graph([p for p in W if p not in Y]); size = len(F)
    while time.time() - t0 < float(sys.argv[1]):
        Y2 = Y[:]; Y2.remove(rng.choice(Y2)); Y2.append(rng.choice([p for p in W if p not in Y]))
        F2, A2 = graph([p for p in W if p not in Y2])
        if len(F2) <= size + (rng.random() < .05): Y, F, A, size = Y2, F2, A2, len(F2)
        else: continue
        while True:
            cl = colour(F, A, Y, s, rng, 4)
            if not cl: break
            P = [p for p in W if p not in Y]
            assert sorted(F[i] for c in cl for i in c) == sorted(F) and len(cl) == s
            assert all(any(COL[p, F[i], F[j]] for p in P) for c in cl for i, j in combinations(c, 2))
            best = s; print(f"s={s} depth {74-s}: free cells {len(F)} coloured, t={time.time()-t0:.0f}", flush=True)
            if len(sys.argv) > 3:
                t = lambda q: ''.join(map(str, cells[q]))
                open(sys.argv[3], 'w').write('\n'.join([' '.join(map(t, sorted(P)))] + [' '.join(t(F[i]) for i in c) for c in cl]) + '\n')
            s += 1; Y = Y + [rng.choice(P)]; F, A = graph([p for p in W if p not in Y]); size = len(F)
