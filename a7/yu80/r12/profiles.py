"""Export the ceiling-13 exceptional 75-profiles whose 13-boards are
best placed at a given gap ratio (default 1:2, 173 profiles), with one
assigned placement each.  Usage: profiles.py [A:B]

A profile lists the sizes of the seven layers on an axis whose layers
are all <= 13 (WRITEUP 3.2).  It is exceptional when no equally spaced
triple of heights has all sizes >= 10 and sum >= 33 (windows.py).
Among its triples of 13-layers we take the least reduced span, then
reflect so that the small gap comes first: heights (h, h+A*u, h+(A+B)*u).

Output lines: placement h u, then the (reflected) profile as seven sizes.
Two independent derivations are compared.
"""
from itertools import combinations, product
from math import gcd
import sys

def ap_ok(p):
    for d in (1, 2, 3):
        for i in range(7 - 2 * d):
            t = p[i], p[i + d], p[i + 2 * d]
            if min(t) >= 10 and sum(t) >= 33:
                return True
    return False

def choose(p):
    """Return (ratio, h, a) for the chosen 13-triple of profile p (as given, no reflection)."""
    best = None
    for q, refl in ((p, 0), (p[::-1], 1)):
        idx = [i for i in range(7) if q[i] == 13]
        for i, j, k in combinations(idx, 3):
            a, b = j - i, k - j
            g = gcd(a, b)
            key = ((a + b) // g, (min(a, b) // g, max(a, b) // g))
            if a > b:
                continue  # want small gap first; the reflection covers it
            cand = (key, a, i, refl, q)
            if best is None or cand < best:
                best = cand
    return best

def derive_a(R):
    out = set()
    for p in product(range(14), repeat=7):
        if sum(p) != 75 or p > p[::-1] or ap_ok(p) or p.count(13) < 3:
            continue
        (span, ratio), a, h, refl, q = choose(p)
        if ratio == R:
            out.add((h, a // R[0], q))
    return out

def main():
    R = tuple(int(t) for t in (sys.argv[1] if len(sys.argv) > 1 else "1:2").split(":"))
    A = derive_a(R)
    # Independent check: enumerate compositions recursively, test 1:2 property directly.
    def comps(total, n):
        if n == 0:
            if total == 0:
                yield ()
            return
        for x in range(0, min(13, total) + 1):
            for r in comps(total - x, n - 1):
                yield (x,) + r
    B = set()
    allex = 0
    by_ratio = {}
    for p in comps(75, 7):
        if min(p, p[::-1]) != p:
            continue
        if ap_ok(p):
            continue
        allex += 1
        if p.count(13) < 3:
            continue
        # smallest reduced span among 13-triples, over both orientations
        spans = []
        for i, j, k in combinations([i for i in range(7) if p[i] == 13], 3):
            a, b = j - i, k - j
            g = gcd(a, b)
            spans.append(((a + b) // g, min(a, b) // g, max(a, b) // g))
        s = min(spans)
        by_ratio[s[1:]] = by_ratio.get(s[1:], 0) + 1
        if s[1:] == R:
            B.add(p)
    assert allex == 1110, allex
    assert sorted(by_ratio.items()) == [((1, 2), 173), ((1, 3), 132), ((1, 4), 68), ((1, 5), 39), ((2, 3), 59)], by_ratio
    # A is keyed by the reflected profile; map back to canonical orientation.
    Acanon = {min(q, q[::-1]) for _, _, q in A}
    assert Acanon == B and len(A) == by_ratio[R], (len(A), len(Acanon ^ B))
    for h, u, q in A:
        assert all(q[x] == 13 for x in (h, h + R[0] * u, h + (R[0] + R[1]) * u))
    for h, a, q in sorted(A):
        print(h, a, *q)
    print(f"# {len(A)} profiles", file=sys.stderr)

if __name__ == "__main__":
    main()
