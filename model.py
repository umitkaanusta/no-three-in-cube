"""The cube's symmetries, and the puzzle reduced by a chosen group of them.

A symmetry is a pair (order, signs): coordinate i of the image is coordinate order[i] of the
point, flipped end to end if signs[i] is -1.

The position of a group in subgroup_classes() is its "class number". Witness file names use it
(c05 is class 5), so do not change the sort order there.
"""
from itertools import permutations, product
from math import gcd

IDENTITY = ((0, 1, 2), (1, 1, 1))
MAX_PER_LINE = 2


def cube_group():
    """All 48 symmetries of the cube."""
    return [(order, signs)
            for order in permutations(range(3))
            for signs in product((1, -1), repeat=3)]


def apply(symmetry, point, n):
    """Image of a point of the n x n x n grid."""
    order, signs = symmetry
    return tuple(point[order[i]] if signs[i] == 1 else n - 1 - point[order[i]]
                 for i in range(3))


def compose(a, b):
    """The symmetry that does b first, then a."""
    a_order, a_signs = a
    b_order, b_signs = b
    return (tuple(b_order[a_order[i]] for i in range(3)),
            tuple(a_signs[i] * b_signs[a_order[i]] for i in range(3)))


def inverses():
    """A dict from each symmetry to its inverse."""
    group = cube_group()
    return {a: b for a in group for b in group if compose(a, b) == IDENTITY}


def conjugate(group, g, inverse):
    """The same group of symmetries, seen after turning the cube by g."""
    return frozenset(compose(compose(g, h), inverse[g]) for h in group)


def generated_by(generators):
    """The smallest group containing the given symmetries."""
    group, unexplored = {IDENTITY}, [IDENTITY]
    while unexplored:
        current = unexplored.pop()
        for g in generators:
            new = compose(g, current)
            if new not in group:
                group.add(new)
                unexplored.append(new)
    return frozenset(group)


def subgroup_classes():
    """The 33 kinds of symmetry group, smallest first.

    Groups that differ only by turning the cube count as one kind; we return one of each.
    """
    everything = cube_group()
    inverse = inverses()

    # Grow every subgroup by adding one symmetry at a time, starting from the trivial group.
    subgroups = {generated_by([])}
    unexplored = list(subgroups)
    while unexplored:
        group = unexplored.pop()
        for g in everything:
            if g not in group:
                bigger = generated_by([*group, g])
                if bigger not in subgroups:
                    subgroups.add(bigger)
                    unexplored.append(bigger)

    seen, representatives = set(), []
    for group in sorted(subgroups, key=lambda s: (len(s), sorted(s))):
        if group not in seen:
            representatives.append(group)
            seen.update(conjugate(group, g, inverse) for g in everything)
    return representatives


def grid_lines(n):
    """Every line through at least 3 grid points, as a list of its points."""
    def inside(point):
        return all(0 <= c < n for c in point)

    # A line with 3 points cannot step further than this along any axis.
    reach = (n - 1) // 2
    lines = []
    for step in product(range(-reach, reach + 1), repeat=3):
        # Keep one of each pair of opposite directions, and only the shortest step.
        if step <= (0, 0, 0) or gcd(*step) != 1:
            continue
        for start in product(range(n), repeat=3):
            if inside(tuple(c - s for c, s in zip(start, step))):
                continue  # not the first point on its line
            line, point = [], start
            while inside(point):
                line.append(point)
                point = tuple(c + s for c, s in zip(point, step))
            if len(line) >= 3:
                lines.append(line)
    return lines


def reduced_problem(n, group):
    """The puzzle for sets that are unchanged by every symmetry in `group`.

    Returns (orbits, constraints). An orbit is a point with all its images; we take all of it or
    none. A constraint is a tuple of (orbit index, points of that orbit on some line); the points
    taken must add up to at most 2.
    """
    orbits, orbit_of = [], {}
    for point in product(range(n), repeat=3):
        if point not in orbit_of:
            orbit = sorted({apply(g, point, n) for g in group})
            for image in orbit:
                orbit_of[image] = len(orbits)
            orbits.append(orbit)

    # Lines that are images of each other give the same constraint; the set keeps one.
    constraints = set()
    for line in grid_lines(n):
        points_on_line = {}
        for point in line:
            o = orbit_of[point]
            points_on_line[o] = points_on_line.get(o, 0) + 1
        constraints.add(tuple(sorted(points_on_line.items())))

    # An orbit with 3 points on one line can never be used. Drop it and renumber the rest.
    unusable = {o for c in constraints for o, count in c if count > MAX_PER_LINE}
    usable = [o for o in range(len(orbits)) if o not in unusable]
    new_index = {old: new for new, old in enumerate(usable)}

    remaining = set()
    for constraint in constraints:
        constraint = tuple((new_index[o], count) for o, count in constraint if o in new_index)
        if sum(count for _, count in constraint) > MAX_PER_LINE:  # otherwise it always holds
            remaining.add(constraint)
    return [orbits[o] for o in usable], sorted(remaining)
