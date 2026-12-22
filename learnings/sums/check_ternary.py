"""Finite check behind the theorem on four sums in F_3^n (see main.tex).

For caps X, Y in F_3^d and a set S of four points let E(X,Y) be the number of (x,y) in X x Y with x+y in S.
Claim: 7 E(X,Y) <= 9 (|X| + |Y|), for d = 2 and every S containing 0, e1, e2, and for d = 3 and S = {0, e1, e2, e3}.
For d = 3 the check allows every subset Y, which is stronger. Exact integers, standard library only, a few seconds.
"""
from itertools import combinations, product


def space(d):
    P = list(product(range(3), repeat=d)); I = {p: i for i, p in enumerate(P)}
    add = [[I[tuple((a + b) % 3 for a, b in zip(p, q))] for q in P] for p in P]
    neg = [I[tuple(-a % 3 for a in p)] for p in P]
    caps = []

    def grow(start, X, blocked):
        caps.append(X)
        for i in range(start, len(P)):
            if not blocked >> i & 1:
                b = blocked
                for x in X: b |= 1 << neg[add[x][i]]          # third point of the line through x and i
                grow(i + 1, X + [i], b)
    grow(0, [], 0)
    return P, I, add, neg, caps


# d = 2: all pairs of caps
P, I, add, neg, caps = space(2)
assert len(caps) == 172
for p in P:
    if p in ((0, 0), (1, 0), (0, 1)): continue
    S = {I[0, 0], I[1, 0], I[0, 1], I[p]}
    worst = max(7 * sum(add[x][y] in S for x in X for y in Y) - 9 * (len(X) + len(Y)) for X in caps for Y in caps if X or Y)
    assert worst <= 0
    print('d=2, fourth point', p, 'maximum of 7E - 9(|X|+|Y|):', worst)

# d = 3: every cap X against the best subset Y
P, I, add, neg, caps = space(3)
S = [I[0, 0, 0], I[1, 0, 0], I[0, 1, 0], I[0, 0, 1]]
partner = [[add[s][neg[x]] for s in S] for x in range(27)]      # the y with x + y in S
worst = -10 ** 9
for X in caps:
    w = [0] * 27
    for x in X:
        for y in partner[x]: w[y] += 1
    worst = max(worst, sum(7 * v - 9 for v in w if v > 1) - 9 * len(X))
assert worst == 0
print('d=3:', len(caps), 'caps, maximum of 7E - 9(|X|+|Y|) over all X and all subsets Y:', worst)

# sharpness: the cube without a corner
A = [p for p in product((0, 1), repeat=3) if p != (1, 1, 1)]
T = {(1, 1, 1), (0, 1, 1), (1, 0, 1), (1, 1, 0)}
assert all(any((a + b + c) % 3 for a, b, c in zip(*t)) for t in combinations(A, 3))
assert sum(tuple((a + b) % 3 for a, b in zip(x, y)) in T for x, y in combinations(A, 2)) == 9
print('sharp: 7 points, 9 pairs')
