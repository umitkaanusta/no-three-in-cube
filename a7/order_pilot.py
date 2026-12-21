"""Test arbitrary common orders, including overlapping outer planes."""

from collections import Counter, defaultdict
from functools import lru_cache
from itertools import combinations
from math import gcd
from pathlib import Path
from a7.slab_join import orders, lines, R
from a7.check_join import incidence, search

perms = orders.tolist()
all_bits = (1 << len(perms)) - 1
straight = lines()


@lru_cache(None)
def ratios(a, b, c):
    vals = []
    bits = defaultdict(int)
    for i, p in enumerate(perms):
        u, v = p[b] - p[a], p[c] - p[a]
        g = gcd(u, v) * (1 if u > 0 else -1)
        key = u // g, v // g
        vals.append(key)
        bits[key] |= 1 << i
    return vals, bits


def split(A, B, H, r, c, levels):
    planar = levels == "planar"
    if planar:
        levels = (0, 1, 2, 3)
    a, b, cx, d = levels
    masks = incidence(levels, planar)
    groups = []
    for y, z in A.keys() | B.keys() | H.keys():
        outer = [x for x, T in [(a, A), (d, B)] if (y, z) in T]
        group = []
        for shared in combinations((b, cx), H[y, z]):
            u = v = 0
            for x in outer + list(shared):
                m = masks[x, r[y], c[z]]
                v |= u & m
                u |= m
            group.append((u, v))
        groups.append(group)
    return search(sorted(groups, key=len))


def ordered(A, B, H, levels):
    rules = []
    for board in (A, B):
        if any(
            max(Counter(p[k] for p in board).values(), default=0) > 2 for k in (0, 1)
        ):
            return False
        for t in combinations(sorted(board), 3):
            x, y = zip(*t)
            if len(set(x)) == len(set(y)) == 3:
                rules.append((ratios(*x)[0], ratios(*y)[1]))
    for i, r in enumerate(perms):
        live = all_bits
        for vals, bits in rules:
            live &= ~bits[vals[i]]
            if not live:
                break
        while live:
            bit = live & -live
            c = perms[bit.bit_length() - 1]
            live -= bit
            M = {(r[y], c[z]): n for (y, z), n in H.items()}
            if all(sum(M.get(p, 0) for p in line) <= 4 for line in straight) and (
                levels is None or split(A, B, H, r, c, levels)
            ):
                return True
    return False


def possible(D, E, h, levels=None):
    # At an outer overlap both shared planes are empty by the axis cap.
    # These are exactly the sites where min(D,E) overcounts H.
    base = D & E
    extra = sum(base.values()) - h
    if extra < 0:
        return False
    candidates = [p for p in base if D[p] == E[p] == 1]
    for shared in combinations(candidates, extra):
        H = base - Counter(shared)
        A, B = D - H, E - H
        if max((*A.values(), *B.values()), default=0) <= 1 and ordered(A, B, H, levels):
            return True
    return False


def sample(pts):
    planes = [Counter((y, z) for x, y, z in pts if x == i) for i in R]
    sizes = [sum(b.values()) for b in planes]
    a, d, b, c = sorted(R, key=lambda i: -sizes[i])[:4]
    A, B = planes[a], planes[d]
    H = planes[b] + planes[c]
    h = sum(H.values())
    return (
        sum((A & B).values()),
        possible(H + A, H + B, h),
        possible(H + A, H + B, h, "planar"),
        possible(H + A, H + B, h, (a, b, c, d)),
    )


if __name__ == "__main__":
    from verify import load

    _, pts = load("results/n7.txt")
    assert all(sample(pts)[1:])
    rows = []
    for i in range(1, 21):
        step, accepted, cost, *ids = map(
            int, Path(f"build/a7/join/w{i}").read_text().split()
        )
        assert len(set(ids)) == 75
        row = sample([(j // 49, j // 7 % 7, j % 7) for j in ids])
        print(i, cost, row, flush=True)
        rows.append(row)
    print(Counter(rows))
