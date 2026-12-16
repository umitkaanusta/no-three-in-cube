"""Cube symmetries, subgroup classes, and the orbit-reduced problem."""
from itertools import permutations, product
from math import gcd

def cube_group():
    return [(p, s) for p in permutations(range(3)) for s in product((1, -1), repeat=3)]

def apply(g, pt, n):
    p, s = g
    return tuple(pt[p[i]] if s[i] == 1 else n - 1 - pt[p[i]] for i in range(3))

def mul(a, b):  # a after b
    return (tuple(b[0][a[0][i]] for i in range(3)),
            tuple(a[1][i] * b[1][a[0][i]] for i in range(3)))

ID = ((0, 1, 2), (1, 1, 1))

def closure(gens):
    G, todo = {ID}, [ID]
    while todo:
        x = todo.pop()
        for g in gens:
            y = mul(g, x)
            if y not in G:
                G.add(y); todo.append(y)
    return frozenset(G)

def subgroup_classes():
    """One representative per conjugacy class, sorted by order (33 classes)."""
    E = cube_group()
    inv = {a: b for a in E for b in E if mul(a, b) == ID}
    subs = {closure([])}
    todo = list(subs)
    while todo:
        H = todo.pop()
        for g in E:
            if g not in H:
                K = closure(list(H) + [g])
                if K not in subs:
                    subs.add(K); todo.append(K)
    seen, reps = set(), []
    for H in sorted(subs, key=lambda H: (len(H), sorted(H))):
        if H in seen:
            continue
        reps.append(H)
        for g in E:
            seen.add(frozenset(mul(mul(g, h), inv[g]) for h in H))
    return reps

def lines(n):
    """All maximal grid lines holding at least 3 grid points."""
    m = (n - 1) // 2
    out = []
    for d in product(range(-m, m + 1), repeat=3):
        if d <= (0, 0, 0) or gcd(gcd(*d[:2]), d[2]) != 1:
            continue
        for p in product(range(n), repeat=3):
            if all(0 <= p[i] - d[i] < n for i in range(3)):
                continue
            L = []
            q = p
            while all(0 <= c < n for c in q):
                L.append(q); q = tuple(q[i] + d[i] for i in range(3))
            if len(L) >= 3:
                out.append(L)
    return out

def reduced(n, H):
    """(orbits, constraints); a constraint is {orbit: multiplicity}, sum <= 2."""
    orb, idx = [], {}
    for p in product(range(n), repeat=3):
        if p not in idx:
            O = sorted({apply(g, p, n) for g in H})
            for q in O:
                idx[q] = len(orb)
            orb.append(O)
    cons = set()
    for L in lines(n):
        c = {}
        for p in L:
            c[idx[p]] = c.get(idx[p], 0) + 1
        cons.add(tuple(sorted(c.items())))
    bad = {o for c in cons for o, k in c if k > 2}
    keep = [i for i in range(len(orb)) if i not in bad]
    new = {o: i for i, o in enumerate(keep)}
    cons2 = set()
    for c in cons:
        c = tuple((new[o], k) for o, k in c if o in new)
        if sum(k for _, k in c) > 2:
            cons2.add(c)
    return [orb[i] for i in keep], sorted(cons2)
