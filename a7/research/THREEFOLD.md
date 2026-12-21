# The threefold case in Theorem 7

Assume the earlier exclusion of symmetric 75s and Theorem 5 of
[ELEGANT.md](ELEGANT.md). The 75 one-point deletions are pairwise
inequivalent. The two-point deletions occupy at least 2,677 classes.
Neither conclusion needs a new search.

## Completing a triangle

Suppose g has order three and ρ(g) = 1. Its orbits have sizes one
and three. Each partially occupied triangle contributes exactly one
to ρ, so there is exactly one such triangle T. Write U = S ∖ T.

If S occupies two vertices of T, every two vertices can be added to U
by rotation. Thus U ∪ T is legal. Any offending triple would have to
contain all of T, which is a nondegenerate equilateral triangle.
This invariant 76 has exactly one fixed point since 76 ≡ 1 mod 3
and the fixed points lie on a single line. Removing it contradicts
the exclusion of symmetric 75s.

Consequently S occupies just one vertex p of T. Then D(g) = D(g⁻¹)
= {p}. As with an involution, g can only map a one-point deletion
to itself. Theorem 5 excludes orders four and six at distance one.
This proves the first claim.

For two-point deletions the possible order-three subgroup at distance
one can only permute the 74 pairs containing p. U has exactly two
fixed points and 24 full triangles, so this costs at most 48 classes.
The possible involution at distance one costs at most 37. The remaining
noninvolutions at distance two cost at most 13 if the threefold case
occurs and 14 otherwise. Thus the bound is
**2,677** if the threefold case is allowed and **2,724** if excluded.

## Remaining question

Can a legal C3-invariant 74 with two points on the axis have a free
off-axis orbit? Its two axis points have 12 choices up to reversal
(21 unordered pairs, three fixed by reversal). All three pairs of
free vertices must be blocked by U, since otherwise rotation and
triangle completion give a symmetric 75 after removing fixed points.
The three blockers form a full orbit in the same plane perpendicular
to the axis. For the cyclic coordinate permutation this is a plane
x+y+z = constant. In particular a side of the free triangle must
contain another grid cell. This is a necessary filter before searching
for any full invariant boards.
