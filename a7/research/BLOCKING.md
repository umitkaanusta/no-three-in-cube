# Two insertions and alternating paths

Write c_j(S) for the minimum number of old points to delete to insert
j distinct new points simultaneously, requiring legality at the end.
Put c_0 = 0. In particular c_1 is the least blocking count b(x).

## Exact cost for a prescribed pair

For x outside S let M_x be the matching on S formed by pairs collinear
with x. For x,y distinct and outside S, superpose M_x and M_y, retaining
both copies of a common edge. Let o count path components with an odd
number of edges. Let h be the number of points of S on xy. Then

    cost(x,y) = (b(x) + b(y) + o)/2 + 1[h > 0].

Indeed we must cover all matching edges and delete all h points on xy.
The components are alternating paths and even cycles. A path with e edges
costs ceil(e/2), and a cycle costs half its length, by taking alternate
vertices and using disjoint edges for the lower bound. If h = 1 the
point is isolated. If h = 2 the points form a double edge costing one
in the cover but both must go. These are all possible triples.

Equivalently if P_j counts path components on j vertices, the saving
relative to paying for each point separately is

    b(x) + b(y) − cost(x,y)
      = (w + sum_{j odd, j≥3} P_j)/2 − 1[h > 0]

where w counts occupied vertices incident to both matchings.

The latter identity follows componentwise. Thus the TOTAL saving over
all pairs of holes is controlled by three counts. If d(p) counts the
holes whose matching uses p, then the sum of w is sum_p binom(d(p),2).
The number of pairs with h > 0 is the sum of binom(length − h,2)
over maximal grid lines with h = 1 or 2 occupied cells. The only
remaining term counts odd-order paths of at least three vertices.
In particular cycles require no separate correction, regardless of length.

## Sharp bounds in side seven (small exhaustive planar check)

A component off xy lies in a plane through x,y. Start with any vertex
and propagate along its edges. Some coordinate projection of the plane
to a square is injective and preserves collinearity in both directions.
The projected occupied points remain legal. Thus a component has at most
14 vertices, and all possible lengths can be checked on one 7 by 7 board.
Conversely embed that board as a face.

For each ordered pair of distinct holes and each start off their line,
extend a simple path by following the line to the first hole, then
the second, alternating. Forbid all previous vertices and all lines
through pairs already used. Stop at closure since a third point on
the closing line is impossible. The first edge colour is arbitrary
because the holes are ordered. Running alternating.cpp gives

* longest path 13 vertices, e.g. holes 00,34 and path
  40 50 26 13 55 44 64 32 36 12 01 03 65
* longest cycle 10 vertices, e.g. holes 00,14 and cycle
  02 06 30 50 32 64 44 11 13 26

The counts of planar cycles for lengths 4,6,8,10 are respectively
3504, 7204, 3300, 274, counting unordered holes and occupied cycle
vertices. Each length-j cycle is visited 2j times.

## Moving between sizes (by hand)

For 1 ≤ j ≤ |S| with enough external points,

    min_{p in S} c_j(S ∖ {p}) = min(c_{j−1}(S), c_j(S) − 1)

when c_j(S) is positive and finite. Replace the second term by zero
when c_j(S) = 0. If p is reinserted we pay for j−1 new points while
retaining p. Otherwise we save at most one deletion. The second term
is attained by deleting a point of an optimal deletion set first.
The first term is attainable whenever an optimal (j−1)-insertion
retains an old point. If none survives, that term is |S| and cannot
improve the second.

For j = 2 the statement holds separately for each p in a sharper form.
Every matching admits a
minimum cover avoiding p, so reinserting p always costs exactly c_1(S)
at best. For two external points the cost drops by one precisely when
some optimal deletion set for that pair uses p, and otherwise stays
unchanged. Thus each child has c_2 equal to min(c_1,c_2−1) or
min(c_1,c_2), with the zero case understood.

## Measurements

For W, c_1 = 2 and c_2 = 4. Exactly 16 pairs attain four. A direct
cross-product implementation branching on uncovered edges independently
checks the minimum and its multiplicity. For instance delete 315,261,521,125
and insert 216,161. All 74 one-point deletions of W therefore have c_2 = 2.

The archive of 120 classes of 73 has c_2 = 1,2,3,4 with multiplicities
7,68,43,2. These are selected examples. Among the 68 with c_2 = 2,
11 are the extendible classes reported in ELEGANT.md since each extends
to an image of W. No universal bound on c_2 follows.

    clang++ -O3 -std=c++17 a7/research/alternating.cpp -o /tmp/alternating
    /tmp/alternating
    python3 -m a7.research.blocking_pairs --archive

## When do different children have different costs?

Put s = c_1(S). Necessarily c_2(S) ≥ s. If the inequality is strict
then every child has c_2 = s. Otherwise the only possible values are
s and s−1 (only zero for s = 0). The exact cost formula gives

    c_2(S) = s iff some two holes x,y have
    b(x) = b(y) = s, h = 0 and no odd-edge path.

For s > 0 the children of cost s−1 are precisely the deletions of
vertices lying in some minimum cover of such a pair. On an even cycle
every vertex is eligible. On a path with 2l edges only vertices
2,4,...,2l in path order are eligible, since they form the unique
minimum cover. Indeed each of the l disjoint edges 12,34,... requires
one selection and the last edge forces vertex 2l, then backwards.
These conclusions hold for any legal S in particular for a putative 75.
For s = 1 the condition reduces to two singly blocked holes sharing
a blocking endpoint, with xy missing S.
