"""Checks for MULTIPLICATIVE.md, Section 5: xy+yz+zx = k (mod p) in {0..p-1}^3, -k a nonresidue."""
from itertools import product


def wrapped_ok(P, p):
    """no three points on a line mod p: directions from each point are distinct"""
    for a in P:
        seen = set()
        for b in P:
            if a == b: continue
            d = [(b[i] - a[i]) % p for i in range(3)]; s = pow(next(v for v in d if v), -1, p)
            d = tuple(v * s % p for v in d)
            if d in seen: return False
            seen.add(d)
    return True


for p in (3, 5, 7, 11, 13):
    sq = {x * x % p for x in range(1, p)}
    for k in range(p):
        P = [(x, y, z) for x, y, z in product(range(p), repeat=3) if (x * y + y * z + z * x - k) % p == 0]
        if -k % p in sq or k == 0: continue
        assert len(P) == p * (p - 1) and wrapped_ok(P, p)
        for i in range(3): assert len({q[:i] + q[i + 1:] for q in P}) == len(P)      # at most one per axis line
        print(f'p={p} k={k}: {len(P)} points, one per axis line at most, no wrapped collinear triple')
