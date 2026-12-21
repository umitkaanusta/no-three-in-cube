# a(7): what we know, what we proved, and what failed

Status on 21 December 2026, branch `attack-a7`. This sits between
[HANDOFF.md](HANDOFF.md) (the full lab notebook, with every command) and a
paper. Each result here points to its source and its section of the handoff.
**Exhaustive** means a complete search that found nothing. **Estimate**
and **sampling** mean evidence, not proof.

## 1. The problem and the interval

a(n) is the largest set of points in {0,…,n−1}³ with no three on a line,
at any angle or spacing. Known exactly for n ≤ 6:
1, 8, 16, 28, 40, 64 (see the [README](../README.md)).

**74 ≤ a(7) ≤ 80** using [Yu's reported upper bound](https://doi.org/10.5281/zenodo.25471019).
Our own completed bound is 84. We have not repeated Yu's full run.
The [target-80 search](yu80/README.md) leaves 2,938 profiles open.

* Lower bound: an explicit 74 ([witness](../witnesses/n7_74_c05_ord2_ls.txt)),
  checked in Lean. Its only nontrivial symmetry is one reflection.
* Upper bound: [planes.cpp](planes.cpp) excludes 85 by a layer search
  (see [README](README.md)). It has internal cross-checks but no
  independent reproduction yet.
* Reported elsewhere: E. Wessel, *An upper bound of 82 for the
  no-three-in-line problem on the 7 × 7 × 7 grid*, Zenodo preprint v1.0.1
  (20 Dec 2026), doi:10.5281/zenodo.25446419, claims a(7) ≤ 82 by a
  computer-assisted layer-profile and three-plane enumeration. By its own
  account the records are not formal certificates for every search tree,
  one step was covered piecewise rather than recomputed whole, and the proof
  has not been reimplemented in full or externally reviewed. We have not
  checked it. If it holds, the interval is 74 ≤ a(7) ≤ 82. Nothing here
  depends on it, and the bound of 84 above stands independently. Its
  planar counts of 471,860 / 15,532 / 132 legal layers of size 12 / 13 / 14
  agree with ours (HANDOFF).

The working conjecture is a(7) = 74. Every search for a 75 by annealing,
symmetric search or local search has topped out at 74.

## 2. Basic structure of a 75

Facts used everywhere below. All are elementary.

* **Rows.** Each of the 3 × 49 axis-parallel lines holds at most 2 points.
  In each direction 75 points need 26 + e full lines and 23 − 2e single lines,
  where e counts empty lines in that direction.
* **Planes.** A coordinate plane is a 7 × 7 board holding at most 14 points.
  The seven parallel planes in a direction sum to 75, about 10.7 each.
  Exact planar counts: 132 boards of size 14, 15,532 of 13, 471,860 of 12,
  4,399,596 of 11, 16,533,504 of 10 and 29,554,396 of 9. There are
  101,612,896 legal boards in all.
* **Two parallel planes never conflict.** A line not inside a plane meets it
  at most once, so collinear triples across planes need three distinct planes.
  Consequently any two legal boards can sit in any two parallel planes.
* **Secants.** Points p, q at heights a, b block the lattice points of
  their line at every other height c. This is the only interaction between
  different parallel planes. Consecutive heights extrapolate to every height,
  and heights an even distance apart block their midpoint when the parities agree.
* **Parity colours.** Consecutive lattice points on a line alternate between
  two of the 8 parity classes. So every collinear triple lies in at most two
  colour classes, and legality is a pairwise condition between colours.
* **The centre.** For odd n the centre cell is the midpoint of every
  centrally symmetric pair, and the central planes receive midpoints from
  pairs of planes around them. This is the suspected reason that large
  sets avoid the middle (section 4).

### A forced nine-point box (exact)

Every 75 contains at least nine points in a product of three levels
per coordinate, using only the axis-line caps. The levels need not
be consecutive. In each direction the three chosen parallel planes
can be required to hold **at least 33 points** in total.

Alternatively, prescribe any Fano system of seven triples of heights,
for instance 014, 025, 036, 123, 156, 246, 345. One of those triples
holds **at least 31 points** and contains such a box. The proof counts
doubly occupied lines across the seven triples and uses two independent
small enumerations of ternary matrices. The marked box catalogue
still has about 14.9 billion legal nine-point seeds before extension
checks. See “Forced nine-point box” in the handoff, [slab_box.cpp](slab_box.cpp)
and [box_check.cpp](box_check.cpp).

### How many dense boxes are forced? (exact)

Call a Cartesian product of three levels on each axis dense if it
holds at least nine points. Every axis-legal 75 has **at least 118
distinct dense boxes**. If no box holds ten or more, **at least 177**
hold exactly nine. In the latter case some occupied point lies in at
least 22 of them, by counting incidences (177 × 9 > 21 × 75).
The boxes can overlap.

For each triple of x levels, project its points onto yz, keeping
multiplicities. Let N count dense 3×3 submatrices. For each row take
its sum h and number q of entries equal to two. The integer weights
in [test_box_many.py](test_box_many.py) give two inequalities,
verified separately by [box_many.cpp](box_many.cpp) and
[check_box_many.cpp](check_box_many.cpp).

* For arbitrary projections the first weights satisfy Σ w(h,q) ≤ N − 2.
* When every 3×3 sum is at most nine the second weights satisfy
  Σ w(h,q) ≤ 1000 N + 4.

Summing over all 35 x triples counts each dense box once. Regrouping
the row weights by y instead, each y-plane is a bipartite graph of
maximum degree two on its seven x and seven z levels. Enumerating
paths and cycles and minimizing over seven plane sizes totaling 75
bounds the two weight sums below by 48 and 176601. This gives
48 + 70 = 118 and ceil((176601 − 140)/1000) = 177. See “Counting
overlapping dense boxes” in HANDOFF for the verification details.

### A 31-point union in every pair of directions

**Lemma.** Pick any two coordinate directions. Among their 14 planes,
one can choose two parallel planes and one perpendicular to them whose
union contains at least 31 of the 75 points. Each chosen plane holds
at least 11, and one attains the maximum M among the 14. In particular,
we can include a globally largest plane by picking its direction.

**Proof.** Call planes of size at least 11 large. Each direction has at
least two, since 14 + 6×10 = 74. The union size is the sum of the three
sizes less the occupancies of two disjoint intersection lines, each at
most two. If M ≥ 13, use a largest plane and two large planes across it.
If M = 12 and two planes attain it, take both and complete the triple
with a large plane in the required direction. Both cases give at least 31.

Suppose now M = 11 or there is just one 12. Let e count the 12s and
let r and c count the large planes in the two directions. On their
r×c intersections write the deficits 2 minus the line occupancies.
Their sum D satisfies

    D ≥ 2rc − [11(r+c) + e − 75 + 2(7−r)(7−c)]
      = 3(r+c) − 23 − e.

Indeed, the bracket bounds the number of points counted in both large
families by inclusion-exclusion. At most two points lie on each
intersection outside both families.

With a unique 12, take its direction as the rows. Then r ≥ 4 and
c ≥ 5, so D ≥ 3. Pick a positive entry, take its row and column,
and include the 12 as a second row. If the chosen row was already
the 12, use any other large row. This gives at least 34 − 3 = 31.

With M = 11, r,c ≥ 5. In a row of deficit d, at least d−1 pairs
of columns have combined deficit at least two. Indeed if k entries
are positive and z of them equal two, d=k+z. For k<c take all pairs
of positives, plus each two paired with a fixed zero. This gives
at least k−1+z. For k=c all pairs work and C(c,2) ≥ 2c.
Hence there are at least D−r ≥ 2 qualifying choices with the single
plane in the row direction. Interchanging directions proves the same
for columns. This proves the lemma and gives at least 12 choices
across the six ordered direction pairs under ceiling 11.

**Scope.** This uses only axis-line caps. The 31 points need not have
the incidence pattern excluded in section 3.5. Even at fixed heights
x=0, y=0, y=1 there are at least 6,643,243,920 legal 31-point unions
of three 11-planes ([anchor_count.cpp](anchor_count.cpp)). This counts
partial sets before testing completions. See “Mixed plane unions” in
the handoff.

**How many placements are needed under ceiling 11?** For a fixed
pair of axes, allow the parallel pair in either direction. Reflect
the single height and the parallel pair independently. This leaves
48 placements. Using only the matrix of intersection line counts,
**38 is the minimum** number of placements needed to guarantee one
qualifying union. Optimizing instead for the number of board triples
matching on shared rows gives a 41-placement list that saves 23.4%
and still leaves 1.456 × 10¹⁸ triples before cross-plane checks.
These optima are for the counting model. Requiring the three axis
projections to come from the same points could give smaller lists.
See [test_cover.py](test_cover.py) and “Optimal placement covers”
in the handoff.

**A gap between line counts and geometry.** Under ceiling 11, some
qualifying union among the three axis pairs must have placement
other than (0,0,1). Otherwise the five high heights on each axis
would be 0,1,5,6 and one of 2,3,4. Their high-high line counts
leave just 12 cases up to symmetry. Exhaustively matching the
15 high planes gives 221 arrangements. None fills out to 75 even
with coordinate-plane constraints alone. See [shell.cpp](shell.cpp)
and “Simultaneous face placement” in the handoff. This rules out
a sole placement across all axes. Dropping it from the optimized
38-list would require also excluding combinations with omitted
placements.

Four more placements are each impossible as the sole placement
under ceiling 11, namely (2,0,2), (2,0,4), (2,1,2) and (2,1,4).
The same classification applies after renaming reversal pairs.
At the actual heights, projecting lines through the x=2 and x=4
boards onto the four selected transverse boards leaves zero complete
15-board matches across 48 cases. These exclusions use oblique
lines and allow mixtures of placements. See [test_interior.py](test_interior.py)
and “Interior pairs and secants” in the handoff.

**(2,2,4) is also impossible as the sole placement.** All 56
cases finished. Only four arrangements matched all 15 high planes.
Each already contained three points on the main diagonal. See
[test_mirror.py](test_mirror.py) and “Sole (2,2,4)” in the handoff.

**With free choice of axes, 40 placements suffice under ceiling 11.**
Removing (2,2,4) from the 41-list leaves 126 missed tables out of
107,577,600 in the trimmed counting model. Every missed table has
only (2,2,4) as a hit. Any other qualifying union can be preserved
when trimming to seven deficits, so the geometric exclusion above
guarantees a hit on some axis pair. This reduces the raw catalogue
to 1,364,719,972,346,273,780 triples, 28.2% below all 48 placements.
The fixed-pair counting optimum remains unchanged. See “A 40-placement
cover” in the handoff.

### A choice of dense planes at 75

Choose the direction guaranteed by section 3.2. In 36,179 of 37,289
profiles up to reversal, three equally spaced layers each hold at least
10 points and together hold at least 33. In the remaining 1,110 profiles
the largest three each hold at least 11 and sum to at least 36, with
arbitrary spacing. Two enumerations in [windows.py](yu80/windows.py)
check the split. See [the table and pilot](yu80/README.md).

**Ratio 1:2 closed (exhaustive).** 471 of those exceptions have three
13-layers. In 173 of them the best triple sits at heights h, h+u, h+3u.
None of these 173 profiles extends to 75.
- **Search.** Enumerate all 640,344,911 compatible triples of
  13-boards, with the first board canonical. Bound the four open
  layers by row/column capacities and by the exact maxima of the 14
  perpendicular sections. 7,918,642 starts survive; exact completion
  of all of them finds nothing.
- **Independent checks.** A separate point-level program recounts the
  triples per representative and re-solves every start, with the same
  result.
- **Planted controls.** At the size of a planted 59–62 point set, the
  two programs agree exactly on completable starts over every triple
  of one representative, in each of the 5 placements.

This took 887 s on 8 threads. See [ratio 1:2](yu80/README.md#ratio-12-closed-exhaustive-two-implementations).
The ratios 1:3, 1:4, 1:5 and 2:3 (298 profiles) are much costlier
because the boards are further apart. One sample at 1:3 had about
500× more surviving starts per triple. They were not run.
- **Cost.** About 4 h for 1:3, and 10–20 h for each of the others.
- **New filters.** Two cross-plane filters were added: forced-minimum
  section propagation and section count vectors. Both are exact. On
  planted instances both programs agree on every completable start.
- **Effect at 75.** Together they cut starts by 9× (1:3 sample) to 55×
  (1:2 sample).

See the [yu80 README](yu80/README.md#stronger-cross-plane-filters-sound-not-yet-used-for-an-exclusion).

### Equally spaced planes (exact necessary condition)

In each direction some three equally spaced planes hold at least 33
points together. Count 012 and 456 twice each and 123, 345 and 036
once each. The sum is 3 × 75 = 225, exceeding 7 × 32.

Among 453,999 labelled one-axis size profiles, just 53 lack a pair
of same-parity heights holding at least 23 points together. None of
those 53 has a full plane. Requiring 23 outside and 33 including the
midpoint leaves 1,036 exceptional profiles. These exceptions must be
searched too. See [progressions.py](progressions.py) and “Dense
arithmetic progressions at 75” in the handoff.

**Cost limitation.** In a fixed direction, 31,632 profiles each force
one choice of qualifying outer heights and sizes up to reversal.
Together they require 93 catalogue entries covering 22.8 trillion raw
board pairs before geometric checks. Choosing the cheapest pair per
profile is already within 1.2% of this lower bound for the direct
catalogue approach. See [progression_cost.py](progression_cost.py).

## 3. Proven exclusions for 75

### 3.1 No symmetric 75 (exhaustive)

**Every legal 75 has trivial stabilizer under the 48 cube symmetries.**
Every nonidentity symmetry has a power of order 2 or 3. That leaves six
conjugacy classes.

| Case | Symmetry | How it was excluded |
|---|---|---|
| 1 | point reflection in the centre | parity: odd size forces the centre, the midpoint of every pair |
| 2 | half turn about a face axis | search, 42M nodes, 3 s |
| 3 | reflection in a middle plane | search, 9.9G nodes, 1,167 s |
| 4 | half turn about an edge axis | adaptive search over the axis positions, about 51 min |
| 5 | reflection in a diagonal plane | search, 94G nodes, 873 s |
| 6 | one-third turn about a body diagonal | search, 12G nodes, 217 s |

Case 4 was the hard one. It was split by axis position, with pieces
taking 921, 1,575, 543 and 37 s (10 threads). Source: [fast_slices.cpp](fast_slices.cpp)
(`DENSE=1`), [test_dense.py](test_dense.py). Handoff: "Current work".

**Sharp overlap guarantees.** Some two distinct images of a legal
75 must share at least 16 points. Some involution must give an
overlap of at least 12. These follow from orbit counting and a joint
integer minimization over the 19 involutions. Both numbers are sharp
for asymmetric 75-point sets when collinearity is ignored. Explicit
examples satisfying just the axis-line caps give maxima of 17 and
13 respectively. See [overlap_examples.txt](overlap_examples.txt)
and “Joint overlap of all 48 images” in the handoff.

### 3.2 Three full planes, one per axis (exhaustive)

**No 75 has a 14-point plane perpendicular to each of the three axes.**
That gave 18,086 consistent triples of full boards, 1,148 legal unions and
717M nodes in 49 s. Consequently, **some direction has every plane ≤ 13.**
Source: [orthogonal.cpp](orthogonal.cpp). Handoff: "Perpendicular planes at 75".

### 3.3 Central planes (exhaustive)

**In any 75, |x = 3| + |y = 3| + |z = 3| ≤ 38**, counting a point once for each
plane it lies in. So some central plane has at most 12 points. The proof
takes four runs covering all size triples of sum ≥ 39, with 5.4 billion nodes
in total. Source: [heart.cpp](heart.cpp), [central_sizes.cpp](central_sizes.cpp).

### 3.4 Under the ceiling 11 (every coordinate plane ≤ 11)

This regime is very rigid. Each direction is short of 7 × 11 by exactly 2
points: either one 9 and six 11s, or two 10s and five 11s. No saved 73 or 74
lies in this regime.

* **Central square (exhaustive).** Each central plane has at most 9 points
  in its inner 5 × 5 square. That takes six runs, about 470 s.
  Source: [inner.cpp](inner.cpp).
* **Shared boundary holes (exhaustive).** Suppose x = 2 and x = 4 both have
  11 points and both omit the same row y = u and column z = v, with u, v ∈ {0, 1}
  up to symmetry. Then no 75 exists, whatever the size of x = 3 (9, 10 or 11).
  All 9 cases are closed, the largest taking about 1 CPU-hour.
  Source: [voids.cpp](voids.cpp) (with the line check `LINES=2`).
* **Specific margins (exhaustive, narrow).** Three explicit combinations
  of row and column totals on x = 1 and x = 3, with x = 2 of size 11,
  cannot occur. Source: [bridge.cpp](bridge.cpp). Handoff: "Dropping margins".
* **Plane constraints alone are not enough (construction).** For all 816
  size profiles there are sets in which all 21 coordinate planes are legal.
  Each breaks 29–62 oblique lines. Source: [profile_check.py](profile_check.py).

### 3.5 Local results around the saved 74

* Let C be the 32 points of the saved 74 satisfying x=3, y=0 or z=5.
  **A 75 can share at most 30 points with any independently relabeled
  copy of C.** This allows arbitrary permutations of the seven values
  on each axis, as well as axis permutations. For each of the 32 ways
  to omit one point, list all legal relabelings up to output reversals.
  None of the resulting 3,076 cases extends to 75. With C intact, the
  only extension to 74 up to cube symmetry is the saved set. The search
  fixes positive points only. See [test_seeds.py](test_seeds.py) and
  “Forcing coordinate orders” in the handoff. No result forces a 75
  to have such an overlap.
* Independently permuting coordinate values gives just one legal
  labeling of the saved 74 up to axis reversals. For each axis pair,
  its three densest parallel planes already determine both orders
  (ties by original index). Across the 816 saved plane-only patterns
  of size 75, exactly 841 order triples survive the coordinate planes
  up to reversals. All fail on oblique lines. This excludes relabelings
  of those particular patterns only. See [relabel.cpp](relabel.cpp)
  and “Independent coordinate relabeling” in the handoff.
* For each of the 18 order-two cube symmetries g changing the saved 74,
  the occupancy counts on its singleton and two-cell orbits determine
  the set up to applying g. Collinear triples force all orientation
  bits to flip together ([fold_pilot.py](fold_pilot.py)). This is
  conditional on knowing the counts. Every hypothetical 75 overlaps
  some nonidentity combination of coordinate reflections in at least
  ten points, by the orbit count in “Global tests” in the handoff.
* A 75 must omit witness points in at least 5 of the 8 colour classes of
  every copy of the saved 74 ([blocks.cpp](blocks.cpp), cross-checked by CP-SAT).
* A fractional 75 that survived triple-level moment constraints was
  excluded by whole-plane distributions ([TRIPLES.md](TRIPLES.md)).

**Two projections suffice for the saved 74.** Any two of its three
axis-line count matrices uniquely determine the set even under
coordinate-plane legality alone. With all slopes checked, one can
keep only yz, the x plane sizes and xy outside the square
x ∈ {0,1,6}, y ∈ {1,2,6}. All 25 possible square fillings together
gave one solution. This is specific to the saved set. Among the
816 coordinate-plane witnesses, at least 162 admit another
plane-legal arrangement preserving a pair of projections by a
four-cell switch. See “Erasing projection counts” in the handoff.

## 4. What large sets look like (data, not proof)

From the 47 saved classes of 73 and 74, and the exact 4,898 sets of 40 at n = 5.

* **Hollow.** The centre is empty in every saved 73 and 74, and in all 4,898
  sets of 40. At n = 5 the three central axis lines are empty in 275 of 284
  representatives, central planes hold 4–8 of 10 and the shell holds 33–40.
  The saved 74 has 52 points on the boundary shell, 22 in the inner
  5 × 5 × 5 and 3 in the inner 3 × 3 × 3. But forcing any single cell
  other than the centre still allows 73, so there is no large cost per
  inner point.
* **Uneven profiles.** The 74's plane sizes are (12, 8, 10, 13, 10, 12, 9),
  (12, 12, 8, 9, 11, 12, 10) and (10, 12, 11, 9, 8, 12, 12) in the three
  directions. Every saved 73 and 74 has a 13-plane, so none lies in the
  ceiling-11 regime.
* **Balanced colours.** Colour classes are filled roughly in proportion to
  their size, for example 13, 10, 10, 8, 9, 9, 9, 6 in the 74.
* **Little symmetry.** The saved 74 has stabilizer order 2, and the best
  known n = 8 set (94 points) has order 4. A 75 would have none (3.1).

## 5. Methods that failed, and why

Each line is a dead end with its reason, so nobody repeats it.

* **General solvers.** CP-SAT, CaDiCaL and Glucose cannot even re-prove
  a(5) = 40 within 4–5 minutes. Our custom search does it in 0.5–2 s.
  Plain CP-SAT also fails to find a known kind of 72 in 150 s.
* **LP and SDP relaxations.** Pair-level linear programs (n = 5: 6 of 6
  fixed planes still allow 41), the PSD pair model (fractional 75 and 80),
  and the triple level with squares (a fractional 75) are all too weak.
  Whole-plane distributions excluded only one particular fractional 75.
* **Bounds from regions, a proved obstruction.** Any bound built from maxima
  of sub-regions R allows uniform density min max(R)/|R|. To get below 75,
  some R needs density below 75/343 = 0.219. But 6 layers already allow
  68/294 = 0.231, 4 layers 52/196, and the four layers x = 0, 2, 4, 6 plus
  two others reach 80. This covers unions of parity colours, sub-cubes
  and the shell–core split.
* **Local filters on a few planes.** Two adjacent 11-planes prune nothing
  (99.99% of second boards pass). Three perpendicular large planes leave
  10¹²–10¹³ survivors. Behind a full face, the next two layers still hold
  26–28 points of 28 ([face.cpp](face.cpp), exact, 7 s). Every bound on two
  or three slices comes out loose. Contradictions appear only once most of
  the cube is involved.
* **Weighted plane-section inequalities, a proved obstruction.** For each
  of the 278 lattice plane sections with at least 10 points (coordinate
  and oblique, up to symmetry), the uniform point at density 0.27545 lies
  in the hull of legal subsets. So no weighting of points (for example by
  their 20 cube orbit types) gives a single-section inequality that sees
  below about 94.5. Moser-style defect counting must use regions spanning
  several planes. See [section_tstar.py](research/patterns/section_tstar.py)
  and E16 in [EXPERIMENTS.md](research/EXPERIMENTS.md).
* **Vertical-plane LP.** Every line not parallel to z lies in a vertical plane.
  Distributions over each plane's legal boards, agreeing on shared z-lines,
  give 48 at n = 5 and the trivial 32 at n = 4. Planes that meet in one
  line carry only pairwise information.
* **Colour-by-colour order.** Filling one parity class at a time, against
  plane by plane with the same pruning, gives the same tree size within
  error at n = 5 and n = 7 ([colours.cpp](colours.cpp)).
* **Forgetting coordinate labels.** All 119 cube classes of side-five
  optima remain distinct under arbitrary independent permutations of
  coordinate values. Of the 816 saved side-seven plane-only patterns,
  807 admit just one labeling up to reversals under the plane rules
  alone ([test_relabel.py](test_relabel.py)). The benefit of grouping
  partial configurations this way is still unknown.
* **Proven facts as pruning.** Feeding the central-plane sum (≤ 38) and the
  three-full-planes exclusion into the stack search removed no node: the
  capacity of the other planes is never tight before a set is nearly complete.
* **Pair moments plus plane distributions.** Lasserre level 2 with exact
  plane polytopes gives 29.11 at n = 4 (a(4) = 28) and the pair model alone
  48.6 at n = 5 ([lasserre_planes.py](lasserre_planes.py)).
* **Fold search under an involution.** Searching orbit occupancy with
  signed orientation propagation ([fold_search.cpp](fold_search.cpp))
  prunes 150× to 10⁸× more than checking orientations at the leaves at
  n = 7 (estimates). But the complete search is still about 10²⁵ nodes,
  and a fixed core is cheap only above about 50 points. No argument
  forces such a core: the joint involution bound is 12.
* **Global LP on a fixed prefix.** One LP over all free cells with every
  plane cap, every residual line capacity, conflict cliques across
  different fixed witnesses and complete plane board lists
  ([global_lp.py](global_lp.py), sampling only). It never cuts a
  depth-1 node. It cuts only depth-2 nodes whose children all die
  anyway: 63–66% of child work at J=0 but 11–26% at the dominant J=1
  on held-out seeds, far below the 50% gate. Line caps do most of the
  cutting, and the LP costs more than the work it saves.
  Its dual shows why. With two planes fixed the bound is just the plane
  caps. Line weights alone close about 10 units of gap per fixed plane,
  but only after re-solving. A parent's optimal line weights applied
  unchanged cut 0 of 526 children, against 456 when re-solved. The
  shortage comes from new secants deleting cells, which is quadratic in
  the points. No fixed linear potential on lines sees it (see 7.1).
* **Sibling nogoods.** About 95% of a depth-1 node's children pass every
  test and die one level later ([nogood.cpp](nogood.cpp), sampling).
  Immediate failures have minimized explanations of 6–7 of about 9 new
  points, and learning them skips 2.5–4% of children at J=1. With one
  level of lookahead, every explanation is the whole board. Deaths do
  not share small causes under the existing bounds.
* **Counting and statistical physics.** Wang–Landau reproduces n = 5 but
  overestimates near the maximum. Midpoint, direction and incidence counting
  are all slack by large factors.
* **Nogood learning across pairs.** Kills depend on full capacity tests over
  both outer boards, and only the "no middle board fits" part is monotone,
  which is rare (34,828 of 4.4 million). Reusable cores would require the
  search to be rewritten.
* **Forcing a full plane by small moves (exact controls).** At side five,
  206 of the 4,898 optimal sets cannot reach a full plane through any chain
  of one- or two-point replacements preserving size and legality. Even
  among asymmetric starts, 48 need at least one move changing 11 points.
  The saved 74 has no legal one- or two-point replacement. These tests
  leave open a structural theorem specific to a 75.

## 6. Cost of an exhaustive proof (estimates)

Every 75 has a largest plane M (over all axes). We built searches for the case
"largest plane = M" and estimated their size by Knuth's random-probe method.
The estimator was checked at n = 5, where its node counts came within 5% of
the exact totals.

| Search order | M = 14 | M = 13 | M = 12 |
|---|---:|---:|---:|
| Largest plane, then second largest parallel ([maxplane.cpp](maxplane.cpp)) | 1.5·10⁵ CPU-years | 2.5·10⁷ | 2·10⁸ |
| + pruning partial boards with exact capacities (`EXACT=1 PRUNE=1`) | 3.3·10³ | – | – |
| Largest plane, then stack perpendicular to it ([perpplane.cpp](perpplane.cpp), `s…`, `PRUNE=1`) | **4·10²** | **7·10⁴** | – |

The best order rotates the largest plane F upright and builds the cube in
slices perpendicular to it. Every slice then starts with its points from F,
the first slice must match F on their common line (about 1M choices instead
of 29M), and secants through F block cells from the first step. With M = 14
the cheapest piece (F at the central height) is about 5 CPU-years. The face
positions dominate. All drivers pass the same n = 5 controls: no 41, and the
40s found expand to exactly the 4,898 known sets.

Where the time goes: almost all of it is spent with three or four slices fixed,
on candidate slices that pass every test and then leave no legal next slice.
Moving tests earlier, adding transverse line caps or reordering later slices
gave nothing more.

For scale: the ceiling-11 case is about 30 CPU-years with the earlier
central-triple tools, and the full problem with naive layer search is
about 10¹⁷ tests.

### Adaptive deficit branching (promising pilot)

After fixing F and the fullest perpendicular plane B, compute the
capacities of all open slices. Try filling one slice to its cap. If it
falls short, lower that cap by one and reconsider **which** slice to
try next. Each such rejection spends one unit of the global slack.
Choose the cheapest estimated board list at each step. This transfers
the adaptive idea from the symmetry search to arbitrary sets.

**Exact control.** At side five, excluding 41 took 2,195,834 nodes
versus 10,274,821 for the previous perpendicular stack with PRUNE=1.
Both recover all 4,898 sets of 40.

**Sampling only.** On matching starting boards at M=14, J=0 and 1,
the estimated branch time improved by at least 3× on both seeds.
The same held on one seed at M=13. One path contributed 91% of one
estimate. The table above therefore remains a cost map of the earlier
algorithms.

**M=12 follow-up (sampling only).** Splitting each broad probe into
eight paths kept the estimated adaptive advantage above 3× at all four
heights on two seeds. Individual starting pairs still accounted for
11–45% of estimated adaptive time, well above the 5% target. Heights
0 and 1 together accounted for over 90% on both seeds. Sample more
distinct starting pairs there before budgeting a full run.

Reusing feasible boards and failed capacity checks skipped 79–81% of
the tested capacity calls. Most hits were feasible boards. The measured
pilot runs more than doubled in speed, but weighted estimates of the
adaptive tree improved by much less. See “Size 12, split estimates and
capacity reuse” in the handoff.

**Choosing among tied maxima.** Prioritizing the innermost largest
plane, then the smallest board mask up to square symmetry, and taking
the innermost fullest perpendicular plane (TIES=3) further reduced the
exact side-five exclusion to 1,025,377 nodes. This changes which
orientation represents a set. At M=12 a fresh pilot estimated a 3.2×
gain across all heights, but the gain at height 1 was below 3× and a
single start supplied 62% of its estimate. See “Prioritizing interior
maxima” in the handoff. The original tie rules remain the default.

**Changing axes dynamically (negative pilot).** At M=12, J=1, the
first 144 sampled positive-fanout prefixes gave 13.83 million x
children versus 2.10 million z children. Choosing the predicted
cheapest axis at each step still raised estimated total branch time
by 5.9×. The best of four variants was about 1.4× slower. The known
74 trace took 11–17 decisions instead of six. See “Switching the
branching axis” in the handoff. Keep the adaptive x stack.

## 7. Open questions and idea seeds

Useful starting points for new ideas, roughly from most to least concrete.

1. **Why do contradictions need the whole cube?** Every exclusion we found
   needs nearly all planes. Is there a quantity that can be computed slice by
   slice but only adds up to a contradiction globally, like a potential
   function or a weighting of lines?
2. **Odd-centre structure** (value tested: low). A hypothetical cap of
   22 on the three central planes removes only 16–30% of the estimated
   M=12 tree. Caps of 30–38 change nothing. See “Cheap direction counts”
   in the handoff.
   Original question: The centre is always empty, and the central
   planes sum to at most 38. Can a sharper central bound (say ≤ 30) be proved,
   and would it force the profile structure strongly enough to make the
   remaining cases cheap?
3. **The 12+ regime** (value tested for plane counts: low). Hypothetical
   caps that allow just one 12 among the planes perpendicular to F save
   about 2× in the M=12 tree. Caps on the other two directions save
   nothing. The gap is about four orders of magnitude. See “What
   plane-size structure would buy” in the handoff.
   Original question: Every known 73 and 74 has a plane of 12 or 13. All of
   our proofs except 3.1–3.3 live in the ceiling-11 world. What
   structure does a 13-plane force on the perpendicular directions?
4. **Pairwise colour structure.** Legality is pairwise across the 8 parity
   classes. Is there a decomposition or a bound that uses this exactly,
   for example an 8-part clique formulation with exact pair tables?
5. **Projections.** The full search over 7 × 7 matrices of line counts in all
   three directions is uniquely forced in every sample tried (816 of 816).
   Could a search over projections, the matrices of line counts, be cheaper
   than one over points?
6. **Compute.** The best estimate for a full proof of the M = 14 case is
   about 400 CPU-years. A further 30–100× speedup would make it a rented
   weekend. Should we look for that factor or for a better split first?
7. **Reproduce 84.** The upper bound itself still rests on one program.

## Source index

| File | Role |
|---|---|
| [fast_slices.cpp](fast_slices.cpp), [test_dense.py](test_dense.py) | symmetric 75 exclusion |
| [orthogonal.cpp](orthogonal.cpp), [heart.cpp](heart.cpp), [central_sizes.cpp](central_sizes.cpp) | full planes and central planes |
| [central.cpp](central.cpp) | shared engine: secants, capacities, completion |
| [early_rows.cpp](early_rows.cpp), [inner.cpp](inner.cpp), [voids.cpp](voids.cpp) | ceiling-11 searches |
| [margins.cpp](margins.cpp), [row_lift.cpp](row_lift.cpp), [two_views.cpp](two_views.cpp), [free_views.cpp](free_views.cpp), [bridge.cpp](bridge.cpp) | projections and margins |
| [maxplane.cpp](maxplane.cpp), [perpplane.cpp](perpplane.cpp) | largest-plane split and cost estimates |
| [budget.cpp](budget.cpp), [test_budget.py](test_budget.py), [budget_report.py](budget_report.py) | adaptive branching, exchange distances and stratified probes |
| [face.cpp](face.cpp) | layers behind a full face (negative) |
| [rectangles.cpp](rectangles.cpp) | fast exact n = 5 search (all 4,898 sets of 40) |

### Limit of the box argument with axis constraints alone

The guaranteed maximum box occupancy for 75 points with only the
axis-line caps is nine or ten. The upper side follows from
`box_ten_example.txt`, checked by `test_box_shift.py`. It has 15
boxes of size ten and 114 collinear triples. In the restricted class
containing nine full simultaneous shift orbits modulo seven, even
after arbitrary independent relabelings, the maximum size avoiding
ten is exactly 70 (see HANDOFF). No such core is known to be forced.

### Forced overlap if no box reaches ten

For any chosen axis, two distinct nine-point boxes must use the same
three levels on that axis and share **at least four occupied points**.
This assumes 75 points, axis caps and all box occupancies at most nine.
The proof scores each slab with the integer weights in
[test_box_neighbors.py](test_box_neighbors.py). Without such a pair
the total over all 35 slabs is at most 35, while regrouping the same
weights by perpendicular plane gives at least 121525. See “Forced
overlap of four occupied points” in HANDOFF for both exhaustive checks.

The overlap recurs. Under the same assumptions, **at least five triples
of levels per axis** support such a pair. Every Fano system contains one,
and a qualifying triple can avoid any one level of size at most ten.
If exactly five qualify, either all contain a common pair of levels
(both of size ≥11), or they consist of all four triples on four levels
plus the complementary triple. Across all axes this forces at least
eight distinct unordered pairs of overlapping boxes. See
[test_box_recurrence.py](test_box_recurrence.py) and “Recurrence of
four-point overlaps” in HANDOFF.

### The split family is impossible (exact)

Under the same nine-point box ceiling, **only the common-pair family
can attain five qualifying triples on an axis**. Its two special planes
must share at least seven occupied sites under projection. Thus the
AB and BB cases of the two-axis pilot are both excluded.

Count each doubled axis line as an edge between its two heights. A
75 needs at least 26 edges. The two slab inequalities bound the number
of internal edges in each nonqualifying triple as a function of its
total size. In the split family these bounds together allow at most
25 edges. The same holds in the common-pair family if its special
edge has multiplicity at most six. See [box_pair_budget.py](box_pair_budget.py)
for the solver-free proof and [test_box_pair_budget.py](test_box_pair_budget.py)
for the independent integer check.

### The common-pair family is impossible too (exact)

Under the nine-point box ceiling, **no axis has exactly five qualifying
triples, so every axis has at least six**. Only the common-pair family
was left, with special planes F and G sharing H = F∩G.

Doubled lines are edges between heights. The edge model now leaves
11 of the 30 size profiles, with |F|,|G| ∈ {12,13,14} and
7 ≤ |H| ≤ 11. At most four yz sites can be empty, and none when |H| = 7.
Any 3×3 window of H holds at most four, which also caps |H| at 11.

Two independent enumerations give 15,138,920 inequivalent pairs
(F,G). A count of sites the other five planes are forced to leave
empty keeps 69,823 of them. For each, the aggregate V of the five
remaining planes fails a linear system: V ≤ 2−F−G per site and V
summing to 75−|F|−|G|. Window caps come from every box ceiling, plus
one forced crossing count in the tightest case. Every refutation
carries an exact rational certificate. A real 70-point ceiling-9 set
satisfies all the inequalities, as a soundness control. See
[special_pairs.cpp](special_pairs.cpp), [check_special_pairs.cpp](check_special_pairs.cpp),
[special_cert.py](special_cert.py) and “Family A excluded” in HANDOFF.
This uses only axis caps and the box ceiling. It does not prove a(7)=74.

### Six qualifying triples are not enough either (exact)

Under the nine-point box ceiling, **every axis has at least seven
qualifying triples**. A good set of exactly six must meet all 30 Fano
systems. There are 1,890 such sets in 6 orbits under S7, counted
twice: directly and by Burnside.

- Four families die in the edge model alone: B plus a triple (two
  orbits), the six triples through one level inside five levels, and
  two pairs sharing a common triple. Their best profiles reach at most
  25 doubled lines.
- The other two are the common-pair family plus one triple. They again
  force a special pair of planes sharing 6–11 sites. The same pipeline
  as above refutes every case with exact certificates. One new forced
  crossing count is needed, at size 13+13 with six shared sites.

Both edge tables and all couplings were recomputed without a solver.
Both enumerations were repeated by the independent enumerator. See
[special_six.py](special_six.py), [check_special_six.py](check_special_six.py)
and “Exactly six qualifying triples” in HANDOFF.

### Seven qualifying triples excluded under the nine-point ceiling (exact)

If a 75 has no box of size ten or larger, **each axis has at least
eight qualifying triples**. A qualifying triple of levels supports
two distinct nine-point boxes sharing at least four occupied points.

The seven-triple classification gives 38 families. The earlier
special-pair searches handled the bulk and the exceptional profile
P* = (14,14,10,10,9,9,9). The other five profiles with at most five
shared sites per pair leave 57 possible doubled-line count vectors.
All 57 fail a joint row and column test.

For each nonqualifying slab of three parallel planes, project onto
the other two coordinates, retaining multiplicity. Classify a row or
column by its sum and number of twos. Across seven tight combinations
of slab size and double count, two enumerators agree on the possible
histograms of all fourteen rows and columns together. This matters
because the two orientations must come from the same matrix.

The doubled-line counts fix the inventory of sites bearing each
singleton or pair of heights. Every site occurs once in a row and
once in a column. Integer weights give a lower bound from the fourteen
perpendicular planes that exceeds the upper bound from the inventory
and allowed slab histograms in every remaining case. See
[weave.py](weave.py), [check_weave.py](check_weave.py) and “k=7
completion” in HANDOFF for the proof and reproduction commands.

**What survives without the ceiling.** Mark triples supporting either
a box of size at least ten or the overlapping pair above. On each
axis of any 75, at least one of the following must hold.

* At least eight triples are marked.
* Two parallel planes share at least six projected sites.
* The seven plane sizes are P* up to permutation.

Only the unmarked triples are used in the low-multiplicity scan and
the new histogram proof. If fewer than seven are marked, extend them
to seven before applying the scan. The earlier bulk and P* exclusions
use the global ceiling, so the unconditional conclusion is weaker.
Our own interval remains **74 ≤ a(7) ≤ 84** (82 is reported by Wessel; see §1).

### Two projected slabs can be impossible together (exact example)

Let D and E be 7×7 multiplicity projections of two triples sharing two
planes. Write H for the sum of the shared planes and h for its total.
Then H ≤ min(D,E) cellwise. If the minimum sums to h, equality holds,
so D−H and E−H recover the two outer boards. Any common ordering of the
rows and columns must make both outer boards legal and put at most four
units of H on every straight line, two from each shared plane.

For [box_ten_example.txt](box_ten_example.txt), use x = floor(index/49)
and take triples 024 and 124 with h = 20. Each projection separately
admits a legal slab with its original plane sizes after reordering.
Together they fail. Of 2520² pairs of orders modulo reversals, only
nine make both outer boards legal. Their maximum line loads in H are
6,6,5,6,6,6,5,7,6. This excludes the aligned pair even if the four
x levels may be reassigned arbitrarily. See [slab_join.py](slab_join.py)
and [test_slab_join.py](test_slab_join.py). No argument yet forces
such a pair in an arbitrary 75.

With three distinct outer levels sharing the same two planes, the
minimum of the three projections always recovers H, even without h.
At any site at least one outer board is empty by the axis cap.

### Overlapping projections at real heights (finite tests)

For levels 0123 write D for the projection of 012 and E for 123.
At a site with counts (D,E), the four occupancies (a,b,c,d) must
satisfy a+b+c=D, b+c+d=E and a+b+c+d≤2. This gives at most three
choices per site. A search need only track lines hit once and twice.

A small obstruction found in the saved data is

| (y,z) | (D,E) | Forced x |
|---|---|---|
| (2,3) | (1,2) | 3 |
| (4,5) | (2,2) | 1 and 2 |
| (5,6) | (1,0) | 0 |

The forced points (3,2,3), (1,4,5), (0,5,6) are collinear.
This exclusion does not depend on any plane sizes.

All 816 saved coordinate-plane patterns fail the joint 012/123 test
at their supplied coordinates, even without specifying plane sizes.
With sizes fixed, 246 of those patterns admit both slabs separately.
The sample is one arrangement per job, not an exhaustive list of
arrangements for any profile. See [check_join.py](check_join.py),
[join_pilot.py](join_pilot.py) and the handoff. The interval is unchanged.

**Prefix cost.** For paired projections at 012/123, a six-point row
has 28,360 distinct projected encodings. Any two such rows at distinct
y heights can coexist, already giving 804,289,600 ordered prefixes.
The median saved pattern first fails at site 26 of 49 in row order.
See [join_prefix.py](join_prefix.py). Direct enumeration of prefixes
would need additional pruning.

### The full-plane case at 84 (exhaustive)

An 84 cannot contain a coordinate plane of size 14 according to
[budget.cpp](budget.cpp). All four positions of an innermost full
plane failed, with 30,737,102, 42,171,306, 1,714,608 and 1,767,673
nodes from the face to the centre. The same executable configuration
at side five recovers all 4,898 optima and rejects 41. This leaves
maximum plane size 13 or all 21 planes of size 12 at target 84.
See HANDOFF for the separate uniform search and replication commands.

### Exchange distance from the saved 74 (two exhaustive searches)

**A 75 shares at most 59 points with any cube image of the saved 74.**
Also, no other 74 is within eleven replacements of that image.

For an outside point p, each secant of the witness through p requires
at least one endpoint to be deleted. The endpoint pairs for a fixed
p are disjoint. [exchange.cpp](exchange.cpp) enumerates deletion
prefixes satisfying these necessary conditions. [check_exchange.py](check_exchange.py)
checks all remaining deletions and legal additions. Independently,
[distance.cpp](distance.cpp) enforces the conflicts between additions
as it selects them.

Both searches exclude replacing k old points by k new ones for
1 ≤ k ≤ 11, and replacing 12 by 13, 13 by 14 or 14 by 15 (added 20 Dec;
at 14 by 15: 11,168,471,403 nodes in distance.cpp, 1,544,480 residual
deletions in check_exchange.py, both zero). A 75 omitting 1–11 old points
would give a forbidden equal-size exchange by removing one new point.
If it omitted none, removing one old point would give a one-point
exchange. Omitting 12, 13 or 14 is excluded directly. No conclusion follows
for 15 or more omissions.

### A sharp bound for dense corners (exhaustive)

**A legal side-seven set containing at least 61 points in a contiguous
6×6×6 corner has at most 65 points, and 65 is attained.** Consequently
any 75 has at least 15 points on each union of three faces meeting at
a vertex. Those faces are the complement of the opposite corner.

Enumerate side-six sets by largest plane using [budget.cpp](budget.cpp).
At sizes 61 through 65 the largest plane has size 11 or 12. No 65
exists in side six. For each surviving stack test the eight choices of
which side to extend along each axis. An outside cell on an occupied
secant is forbidden. Test subsets of the remaining cells for collinearity.

| Corner occupancy | Stacks before deduplication | Most individually available cells | Maximum total |
|---:|---:|---:|---:|
| 61 | 23,738 | 9 | 65 |
| 62 | 1,358 | 1 | 63 |
| 63 | 52 | 0 | 63 |
| 64 | 1 | 0 | 64 |

The [Python](corner.py) and [C++](check_corner.cpp) extension checks agree.
They share the side-six enumeration. The first regenerates the
65-point witness. See HANDOFF for the commands.

### Uniform 84 excluded (exhaustive)

If the largest plane of an 84 has size 12, all 21 planes have size
12. [uniform.cpp](uniform.cpp) takes a central plane F with the least
square-symmetry representative among the three central planes.
Normalize F at y=3, then choose the board B at x=3 agreeing on the
common row. Its square-symmetry representative is at least F.
Reflecting y fixes F and chooses the smaller of two images of B.

For each other x plane, intersect bitsets of all legal 12-boards with
the row prescribed by F avoiding cells already blocked by secants.
For the first branch test whether a candidate has a compatible board
in each other open plane. Recurse on survivors, updating secants.
All [200 shards](counts/uniform84.csv) failed, with no branch even
reaching five completed x planes. An independent [root count](uniform_roots.cpp)
agrees on all 508,462,161 starts. The search itself has not been
independently replicated at side seven.

At maximum 13, the budget search also excluded the case where every
13 lies on a face. Thus a hypothetical 84 needs a 13 in the interior
and has no plane larger than 13.
