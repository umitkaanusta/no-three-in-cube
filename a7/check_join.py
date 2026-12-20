"""Independent four-plane search using just the two matrices, no plane sizes."""

from collections import Counter, defaultdict
from functools import lru_cache
from itertools import product
from pathlib import Path
from model import grid_lines
from a7.profile_check import read


@lru_cache(None)
def cube_lines():
    return grid_lines(7)


@lru_cache(None)
def incidence(levels, planar=False):
    masks = defaultdict(int)
    for i, line in enumerate(cube_lines()):
        if planar and line[0][0] != line[1][0]:
            continue
        pts = [p for p in line if p[0] in levels]
        if len(pts) >= 3:
            bit = 1 << i
            for p in pts:
                masks[p] |= bit
    return masks


@lru_cache(None)
def choices(levels, y, z, D, E):
    masks = incidence(levels)
    out = []
    for a, b, c, d in product(range(2), repeat=4):
        if a + b + c != D or b + c + d != E or a + b + c + d > 2:
            continue
        once = twice = 0
        for x, take in zip(levels, (a, b, c, d)):
            if take:
                m = masks[x, y, z]
                twice |= once & m
                once |= m
        out.append((once, twice))
    return out


def search(groups, once=0, twice=0):
    """Each site offers line masks for >=1 and >=2 hits. Reject a third hit
    in either direction, then branch on the site with fewest choices."""

    while groups:
        best = None
        for k, group in enumerate(groups):
            valid = [(u, v) for u, v in group if not (twice & u or once & v)]
            if not valid:
                return False
            if best is None or len(valid) < len(best):
                best, index = valid, k
                if len(best) == 1:
                    break
        groups = groups[:index] + groups[index + 1 :]
        if len(best) > 1:
            return any(
                search(groups, once | u, twice | v | (once & u)) for u, v in best
            )
        u, v = best[0]
        twice |= v | (once & u)
        once |= u
    return True


def feasible(pts, levels=(0, 1, 2, 3)):
    D, E = [
        Counter((y, z) for x, y, z in pts if x in t) for t in (levels[:3], levels[1:])
    ]
    groups = [
        choices(levels, y, z, D[y, z], E[y, z]) for y, z in sorted(D.keys() | E.keys())
    ]
    return search(sorted(groups, key=len))


if __name__ == "__main__":
    from verify import load

    _, pts = load("results/n7.txt")
    from itertools import combinations

    profiles = [s for _, s in read(Path("a7/profile_masks.txt"))]
    for t in combinations(range(7), 4):
        assert feasible(pts, t)
        print(t, sum(feasible(s, t) for s in profiles), flush=True)
