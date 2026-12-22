"""How small can a certified subset P of a legal set T be? Certified: |P| + colours(free cells of P) <= 74.
usage: core_search.py INDEX SECONDS SEED     INDEX 0 = the 74, 1.. = the archived 73s. Prints the smallest P found and a random baseline."""
import random, sys, time
from itertools import product
from pathlib import Path
C = list(product(range(7), repeat=3)); ID = {c: i for i, c in enumerate(C)}
rows = [l.split() for l in open(Path(__file__).parent.parent / 'a7/research/shared/archive7.txt') if l[:3] in ('74 ', '73 ')]
rows.sort(key=lambda r: -int(r[0]))
LINE = [[0] * 343 for _ in range(343)]                       # LINE[p][q]: other cells on the line pq, as a bitmask
from math import gcd
for i, a in enumerate(C):
    for j, b in enumerate(C):
        if i < j:
            d = [y - x for x, y in zip(a, b)]; g = gcd(*map(abs, d)); d = [v // g for v in d]; m = 0
            for s in (1, -1):
                q = tuple(x + s * v for x, v in zip(a, d))
                while q in ID: m |= 1 << ID[q]; q = tuple(x + s * v for x, v in zip(q, d))
            m &= ~(1 << j); LINE[i][j] = LINE[j][i] = m
ALL = (1 << 343) - 1


def free(P):
    b = 0
    for i, p in enumerate(P):
        b |= 1 << p
        for q in P[:i]: b |= LINE[p][q]
    return ALL & ~b


def bits(m):
    while m: b = m & -m; yield b.bit_length() - 1; m ^= b


def colours(P, F, rng, tries, stop):
    """greedy clique cover of the clash graph (cells x, y clash if some p in P is collinear with them)"""
    V = list(bits(F)); clash = {}
    for x in V:
        m = 0
        for p in P: m |= LINE[p][x]
        clash[x] = m & F
    best, bc = 10 ** 9, None
    for _ in range(tries):
        left, cl = F, []
        while left:
            x = min(bits(left), key=lambda v: ((clash[v] & left).bit_count(), rng.random()))
            c, cand = [x], clash[x] & left
            while cand:
                y = min(bits(cand), key=lambda v: (-(clash[v] & cand).bit_count(), rng.random())); c.append(y); cand &= clash[y]
            for v in c: left &= ~(1 << v)
            cl.append(c)
            if len(cl) >= best: break
        if len(cl) < best: best, bc = len(cl), cl
        if best <= stop: break
    return best, bc


if __name__ == '__main__':
    k, T0, seed = int(sys.argv[1]), float(sys.argv[2]), int(sys.argv[3])
    r = rows[k]; T = [ID[tuple(map(int, c))] for c in r[3:]]; rng = random.Random(seed); t0 = time.time()
    base = []
    for j in (30, 40, 50, 60):
        v = [j + colours(P := rng.sample(T, j), free(P), rng, 2, 0)[0] for _ in range(4)]; base.append(f'{j}:{sum(v) / 4:.0f}')
    P = T[:]; good = T[:]; rng.shuffle(P)
    j = len(T) - 20; P = P[:j]; F = free(P)
    while time.time() - t0 < T0:
        out = rng.randrange(len(P)); inn = rng.choice([t for t in T if t not in P])
        Q = P[:]; Q[out] = inn; G = free(Q)
        if G.bit_count() > F.bit_count() + (rng.random() < .05): continue
        P, F = Q, G
        while True:
            c, cl = colours(P, F, rng, 3, 74 - len(P))
            if c + len(P) > 74: break
            good = P[:]; gc = cl
            P = P[:]; P.pop(rng.randrange(len(P))); F = free(P)
    print(f'set {k} size {len(T)}: certified P with {len(good)} points; random j: mean bound {" ".join(base)}', flush=True)
    print('P', ' '.join(''.join(map(str, C[p])) for p in sorted(good)))
