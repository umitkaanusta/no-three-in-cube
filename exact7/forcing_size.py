"""Length of the unavoidable list produced by the forcing lemma (README, route A).
usage: forcing_size.py N TARGET exact             count the list exactly (small N)
       forcing_size.py N TARGET SECONDS SEED      Knuth estimate by random descents (no symmetry used)
A node is (P, F): S contains P and P's remaining points lie in F. Covers use empty lines (capacity 2) and clash classes (capacity 1)."""
import random, sys, time
from itertools import product
from math import gcd, log10
n, target = int(sys.argv[1]), int(sys.argv[2])
C = list(product(range(n), repeat=3)); ID = {c: i for i, c in enumerate(C)}; V = len(C)
LINE = [[0] * V for _ in range(V)]; LINES = set()
for i, a in enumerate(C):
    for j in range(i + 1, V):
        d = [y - x for x, y in zip(a, C[j])]; g = gcd(*map(abs, d)); d = [v // g for v in d]; m = 0
        for s in (1, -1):
            q = tuple(x + s * v for x, v in zip(a, d))
            while q in ID: m |= 1 << ID[q]; q = tuple(x + s * v for x, v in zip(q, d))
        m &= ~(1 << j)
        LINE[i][j] = LINE[j][i] = m
        if m: LINES.add(m | 1 << i | 1 << j)
LINES = [l for l in LINES if l.bit_count() >= 4]


def bits(m):
    while m: b = m & -m; yield b.bit_length() - 1; m ^= b


def cover(P, F):
    """list of (cells, capacity) covering F: greedy by cells per capacity"""
    Pm = sum(1 << p for p in P); empty = [l for l in LINES if not l & Pm] if len(P) < 0.45 * target else []
    clash = {}
    for x in bits(F):
        m = 0
        for p in P: m |= LINE[p][x]
        clash[x] = m & F
    out, left = [], F
    while left:
        best, l2 = 0, 0
        for l in empty:
            k = (l & left).bit_count()
            if k > best: best, l2 = k, l & left
        x = min(bits(left), key=lambda v: (clash[v] & left).bit_count())
        c, cand = 1 << x, clash[x] & left
        while cand:
            y = max(bits(cand), key=lambda v: (clash[v] & cand).bit_count()); c |= 1 << y; cand &= clash[y]
        if best > 2 and best / 2 > c.bit_count(): out.append((l2, 2)); left &= ~l2
        else: out.append((c, 1)); left &= ~c
    return out


def forced(P, F):
    """None if certified, else cells one of which every larger legal set must use"""
    cl = cover(P, F); need = len(P) + sum(k for _, k in cl) - target
    if need <= 0: return None
    cl.sort(key=lambda c: c[0].bit_count() / c[1]); D = 0
    for c, k in cl:
        D |= c; need -= k
        if need <= 0: break
    return list(bits(D))


def child(P, F, D, i):
    x = D[i]; G = F & ~(1 << x)
    for y in D[:i]: G &= ~(1 << y)
    for p in P: G &= ~LINE[p][x]
    return P + [x], G


if sys.argv[3] == 'exact':
    t = time.time(); stat = [0, 0, 0]
    def go(P, F):
        stat[0] += 1; D = forced(P, F)
        if D is None: stat[1] += 1; stat[2] = max(stat[2], len(P)); return
        assert len(P) <= target
        for i in range(len(D)): go(*child(P, F, D, i))
    go([], (1 << V) - 1); print(f'n={n} no legal set above {target}: PROVED; nodes {stat[0]}, list length {stat[1]}, largest P {stat[2]}, {time.time() - t:.1f}s')
else:
    T0, rng, t = float(sys.argv[3]), random.Random(int(sys.argv[4])), time.time(); N = tot = 0; depth = []; mx = 0; lead = []
    while time.time() - t < T0:
        P, F, w, s = [], (1 << V) - 1, 1.0, 1.0
        while (D := forced(P, F)) is not None:
            w *= len(D); s += w; P, F = child(P, F, D, rng.randrange(len(D)))
        N += 1; tot += s; mx = max(mx, s); depth.append(len(P)); lead.append(log10(s))
    lead.sort(); print(f'n={n} target {target}: {N} descents, mean nodes 10^{log10(tot / N):.1f}, median 10^{lead[N // 2]:.1f}, largest share {mx / tot:.2f}, depth {min(depth)}..{max(depth)}', flush=True)
