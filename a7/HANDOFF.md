# Side seven research handoff

Work on `attack-a7`. The goal is an exact value. The current interval is
**74–84**. The lower bound has a Lean proof. The upper bound comes from
one C++ search with internal cross-checks. See [README](README.md) for
the case split. Independent reproduction of the upper bound is outstanding.

## Current work: can a 75 have symmetry?

Show that no legal 75 is invariant under a nontrivial symmetry of the cube.
This would not prove a(7) = 74, because a 75 without symmetry would remain
possible. This statement concerns exactly 75 points. Removing points from a larger
symmetric set may destroy its symmetry.

Five classes are now excluded. A symmetric 75 would have to be
invariant under an edge half turn. In the coordinates of case 4 its
unique fixed point must be (3,t,t) with t in {0,6}. The planes y=z and
x=3 each hold at most 11 points and their union at most 17. See the
two-plane endpoint exclusions below. Cases 3 and 5
ran to completion in 2,792 and 2,352 jobs respectively. Their local
logs are build/a7/slices3-75.log and build/a7/fast5-full.log.

Every nontrivial symmetry group contains an element of order 2 or 3. Up to
conjugacy there are six of these (m = 6), so six cases suffice.

| Case | Symmetry | Is a 75 possible? |
| --- | --- | --- |
| 1 | centre: (m-x, m-y, m-z) | No, by parity |
| 2 | half turn: (m-x, m-y, z) | No, complete search, 41,908,048 nodes, 3 s |
| 3 | middle mirror: (m-x, y, z) | No, complete search, 9,866,227,489 nodes, 1,167 s |
| 4 | edge half turn: (m-x, z, y) | Open only for t = 0, 6. See split below |
| 5 | diagonal mirror: (y, x, z) | No, complete search, 94,340,490,172 nodes, 872.73 s |
| 6 | third turn: (y, z, x) | No, complete search, 12,045,240,095 nodes, 217 s |

Case 1: the centre is the midpoint of every invariant pair, so a set with
at least three points omits it and has even size. The table uses 10 threads. Cases 3 and 5
shared the CPU with other searches.
The original shuffled samples suggested about 12 minutes for case 3
and over 5.5 hours each for cases 4 and 5. Job times vary widely.

`third.cpp` settles case 6. `slices.cpp` treats cases 2-5. It cuts the cube
into slices that the symmetry maps to themselves and combines the legal
symmetric boards of each slice. Its header explains why each set is reached
once.

    mkdir -p build/a7
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/slices.cpp -o build/a7/slices
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/fast_slices.cpp -o build/a7/fast_slices
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/third.cpp -o build/a7/third
    build/a7/slices 7 2 75 10
    build/a7/slices 7 3 75 10 print      # n, case, size, threads, print sets
    build/a7/third 75 10
    build/a7/fast_slices 7 5 75 10 print

Checks so far:

* For n = 3 and 4, `slices` agrees with the exact counts from `symshadow` in
  cases 2-5, for every size from 10 (n = 3) or 23 (n = 4) to the maximum.
* For n = 5 it finds 2, 0, 60 and 54 sets of 40 in cases 2, 3, 4 and 5, and
  no set of 41. The fast solver reproduces cases 4 and 5 using the same
  catalogue. Independent confirmation at n = 5 is outstanding.
* For n = 7, `third` finds exactly the 34 sets of 72 that sampling found.

### Review of slices.cpp

The original search is sound for the reported exclusions. The following
checks cover cases 2 through 5.

* The height is linear and invariant. Local coordinates x,y determine z,
  including on a sloping plane where z = c-y. A triple on a line is either
  within one height or at three different heights. The catalogue takes
  whole orbits in increasing order and tests all triples involving a new
  point. For three heights, the integer interpolation in setup tests
  divisibility and the cube bounds on all three coordinates. When the
  second of two boards is placed, put excludes all their secants on every
  still open plane. The order of the planes does not matter.
* For a half turn the unique fixed point, when present in a plane, is
  the midpoint of every other orbit there. Hence that plane is a singleton
  if chosen. The fixed points lie on one line, so there are at most two.
  The empty choice is included. The remaining points occur in pairs.
  Two fixed points can only forbid another fixed point by themselves.
* For equal widths the first maximum by index has all earlier boards
  strictly smaller. The second maximum uses the same rule after the first
  is removed. Both upper bounds remain in force. A negative cap signals
  an impossible tie. The sentinel exceeds all possible remaining capacity
  in magnitude. Case 4 chooses the widest open planes without imposing
  any size ordering.
* Each local row and column is a straight line even for height y+z.
  Summing min(2, available cells) in either partition is safe. The
  column constant has bits 0,7,...,42. Further bans can only lower the
  maximum fitting size. The minimum allowed size on a plane subtracts
  every other maximum from the remaining target. Counting candidates
  chooses the branch order only. The empty board remains available.
* One original edge case affected n=3, case 2, two fixed points. There
  is only one ordinary plane left, so the second-board loop never ran.
  This can affect sizes at most 8. The updated code dispatches that
  state directly to search. The side-seven search is unchanged.

An additional local check stepped along primitive integer directions and
compared all intersections with hit for 100,842 ordered cross-plane pairs
per case in cases 2, 3, 5 and 106,330 in case 4. At n=7, for 1,000 seeded
random forbidden masks per plane in cases 4 and 5, both the indexed lists
and the maximum table matched direct catalogue scans.

### Reproducing the checks

    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/slices.cpp -o build/a7/slices-test
    python3 -m a7.test_slices build/a7/slices-test
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/fast_slices.cpp -o build/a7/fast_slices
    python3 -m a7.test_slices build/a7/fast_slices 4 5

The checks passed for all sizes 0–16 at n=3, 23–28 at n=4 and 40–41
at n=5. The first two use symshadow enumeration counts. The last uses
the original solver's counts. Each test refers to one particular symmetry,
including all copies. At n=7 the controls restrict the first choices
to a known witness, then search freely with three open planes. They
check for the actual coordinates exactly once. These are partial searches.
Cases 2 and 4 use rotated local search results, case 3 uses a symshadow
sample, and case 5 reads results/n7.txt and rotates by (y,6-z,6-x).
The baseline returned one set each in 40, 17, 13, 63 nodes respectively
(all under half a second by the solver clock).

### Faster search for cases 4 and 5

The fast solver shares the catalogue, secants and final coordinate check.
A bit denotes an orbit. A table indexed by forbidden bits gives the
largest fitting board. Initialize the complement of each board with its
size, then propagate maxima to subsets one bit at a time. Ignoring a size
gap below a cap can only overestimate availability. Word intersections
filter the candidate list in chunks of seven forbidden bits. A cache
combines secants through each prospective orbit with all selected points,
including singleton axis points separately.

The two extra commuting operations are x reversal and simultaneous y,z
reversal for case 4, and simultaneous x,y reversal and z reversal for
case 5. In case 4 keep the smaller of the two axis masks under reversal.
In case 5 break size ties by distance to the middle and then index. A first
maximum in the right half can be moved left by reversal. If the first
maximum is central, reversal fixes it pointwise and can move the
second maximum left. The within-plane
operation preserves both choices so its smaller first board suffices.
Some ties leave multiple representatives. Expand all four images and
deduplicate by the full coordinate masks before counting. Control runs
allow the corresponding images of the witness.

### Timing samples only

The following two measurements used an earlier ordering from the ends
inward, before changing to the current middle-first order.

    STRIDE=256 build/a7/fast_slices 7 5 75 6
    STRIDE=16384 build/a7/fast_slices 7 4 75 6

A seeded offset selects every STRIDE-th second board per first board.
Do not use STRIDE or SAMPLE for an exclusion. Case 3 ran concurrently.
Before indexing the candidate lists, these samples took 24.53 s for
1,024,507,222 nodes in case 5 and 8.11 s for 569,352,525 in case 4.
After indexing, the same counts took 13.60 s and 8.82 s. No 75 appeared
in either sample. First-board samples alone had very uneven runtimes.

For the middle-first order with preference for heavily blocked planes,
the controls returned 4 sets each in 65 nodes (case 4, 0.15 s) and
94 nodes (case 5, 1.85 s). The runs below found no 75.

    STRIDE=128 build/a7/fast_slices 7 5 75 6     # 719,860,028 nodes, 12.16 s
    STRIDE=4096 build/a7/fast_slices 7 4 75 6    # 1,088,312,789 nodes, 15.92 s

### Case 4 by axis position

The fixed points have coordinates (3,t,t). The odd target forces exactly
one. Under simultaneous reversal of y and z, t goes to 6-t. Thus
AXIS=min(t,6-t) has four cases. For each AXIS run, the smaller axis
mask fixes the plane with height 2*AXIS. Neither orientation of the
remaining boards is lost. The counts from AXIS runs sum to the ordinary
count, checked at (n,k) = (3,11), (3,13), (5,39) with totals 330, 82, 48.
The following runs use all second boards.

    AXIS=3 build/a7/fast_slices 7 4 75 4 print   # 0 sets, 1,147,767,055 nodes, 37.41 s
    AXIS=2 build/a7/fast_slices 7 4 75 4 print   # 0 sets, 24,327,678,863 nodes, 543.48 s
    AXIS=1 build/a7/fast_slices 7 4 75 10 print  # 0 sets, 306,289,008,177 nodes, 1,575.20 s

These exclude t = 1 through 5. Logs are build/a7/axis{1,2,3}-full.log.
The only remaining case is AXIS=0, which covers both endpoints by
reversal. Its unrestricted run was not started. The user wants an estimate and
approval before any run over 30 minutes. Look for a cheaper proof first.

### Estimates for case 4

Timing samples for the two outer distances follow. The workload
estimate scales node counts by the stride. Wall times included other
concurrent searches.

    AXIS=1 STRIDE=8192 build/a7/fast_slices 7 4 75 4    # 35,766,675 nodes, 1.02 s
    AXIS=0 STRIDE=65536 build/a7/fast_slices 7 4 75 4   # 57,435,473 nodes, 1.50 s

With the machine otherwise idle the ten-thread estimates were about
25 minutes for distance 1 and 5.6 hours for distance 0. Neither timing
sample is evidence of exhaustive exclusion.

    AXIS=1 STRIDE=128 build/a7/fast_slices 7 4 75 10   # 2,395,608,750 nodes, 11.80 s
    AXIS=0 STRIDE=2048 build/a7/fast_slices 7 4 75 10  # 2,007,591,831 nodes, 9.93 s

### Endpoint search using two intersecting planes

With the fixed point normalized to (3,0,0), write D for y=z and M for
x=3. Their intersection contains exactly the fixed point. Let d and m
count the other pairs in D and M respectively. Their union holds
1+2(d+m) points. Each plane can hold at most 13 by parity and the
ordinary row bound. There are 965 legal choices on D and 1,715 on M.

| Pairs | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| D | 1 | 18 | 128 | 359 | 360 | 95 | 4 |
| M | 1 | 21 | 177 | 615 | 716 | 183 | 2 |

`backbone.cpp` enumerates increasing lists of whole orbits in each
plane, checking triples as each point enters. For every height y+z it
groups the original legal boards by their exact intersection with D and
M. It retains the outside points of each board and tabulates their
maximum count under every forbidden mask. Thus each slice already obeys
all same-height constraints, including those involving its two fixed
plane patterns. The solver bans secants of selected points across heights,
then updates them with each new board. A line meeting two heights cannot
have two points at the same height. Both plane patterns are invariant
under x reversal, so that flip may orient the first residual board that
breaks it. Slice choice depends only on the state before that board.
The reflected solutions are restored and deduplicated as in fast_slices.

Optional LEARN=1 tests a prospective orbit by itself. If all other
slices together fall short even granting this slice its current maximum,
the orbit is impossible in every sibling. The rejection mask is local
to the node. No conflict is transferred to a different parent.

    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/backbone.cpp -o build/a7/backbone
    python3 -m a7.test_slices build/a7/backbone 4
    LEARN=1 python3 -m a7.test_slices build/a7/backbone 4
    python3 -m a7.test_backbone

The small counts and 73-point control passed with and without conflict
checks. The control returned four copies in 20 nodes with the checks
and 24 without.
The partition checks compared the actual endpoint solutions for every
d+m and an additional peak filter against fast_slices. All 292, 330,
48 and 9,928 sets matched for (n,k) = (3,7), (3,11), (5,39), (5,37).
The earlier solver's case 5 controls still recover the rotated 74.

### Endpoint exclusions by exhaustive search

With STRIDE unset the following two disjoint runs finished with zero sets.

    AXIS=0 MIN_PAIRS=9 build/a7/backbone 7 4 75 10 print
    AXIS=0 MIN_PEAK=6 MAX_PAIRS=8 build/a7/backbone 7 4 75 4 print

| Condition | Plane combinations | Nodes | Wall time |
| --- | ---: | ---: | ---: |
| d+m ≥ 9 | 158,977 | 92,891,435,088 | 544.95 s |
| max(d,m) ≥ 6 and d+m ≤ 8 | 1,090 | 4,648,747,552 | 85.72 s |

The local logs are build/a7/planes9-full.log and build/a7/peak6-full.log.
The first search ran before adding the optional conflict tests and peak
filter. Both options default to off. The second ran without learning.

Thus d,m ≤ 5 and d+m ≤ 8. Each plane contains at most 11 points,
and their union at most 17. At least 29 pairs must lie outside both.
Of 1,654,975 combinations, 1,494,908 remain untested by these exclusions.
The fraction of combinations removed does not estimate time saved.
A 55-second single-thread pilot at d=m=0 timed out without a result.
The unrestricted endpoint problem and asymmetric case both remain open.

### Next experiment for the endpoint

Pair the x-parallel rows at (y,z) and (z,y) for y < z. The half turn
reverses the x coordinates, so it suffices to fill one row per pair.
There are 21 representatives, each with at most two points. Include
the x=3 points here. Only D is omitted.

For fixed d, the representatives hold (75 − 1 − 2d)/2 = 37 − d points.
Their total shortage from capacity 42 is exactly 5 + d ≤ 10. Hence at
least 16 − d ≥ 11 representatives must be full. Also, each shortage
contributes to two planes y=t, once for each of the two values in the
row pair. The seven totals sum to at most 20. Some y=t plane therefore
has at most two missing points across its six off-diagonal rows, so it
has at least ten off-diagonal points and four full off-diagonal rows.

Try a row search with the shortage budget from third.cpp. Each row
has at most 29 choices of zero, one or two x coordinates. Place both
images together and prune when forced shortages exceed the budget.
Track m by counting representatives that use x=3. Require m ≤ 5 and
d+m ≤ 8. Compare with the small endpoint counts before timing a sample.
This is a proposed search. Its speed is unknown.

### Two-plane timing samples only

A pilot selecting every 4,096th plane combination with a random offset
took 22.23 s for 404 jobs and 3,839,258,970 nodes on ten threads.
The unrestricted plane-first ordering looks slower than fast_slices.
Use it selectively. The current sampling option shuffles within the
chosen range before keeping the first ceil(jobs/STRIDE) combinations.
On four threads alongside other work, the following samples with and
without LEARN=1 saved many nodes but only a little wall time.

    AXIS=0 MIN_PAIRS=9 MAX_PAIRS=12 STRIDE=512 build/a7/backbone 7 4 75 4
    AXIS=0 MIN_PAIRS=6 MAX_PAIRS=8 STRIDE=8192 build/a7/backbone 7 4 75 4

| d+m | Ordinary | With local conflicts |
| --- | --- | --- |
| 9–12 | 195,729,485 nodes, 3.92 s | 105,605,620 nodes, 3.53 s |
| 6–8 | 647,152,951 nodes, 12.73 s | 368,793,609 nodes, 11.93 s |

## A possible split for the unrestricted 75

No symmetry is assumed. For each direction let e count the empty
coordinate rows of that direction. Among its 49 rows, 26+e contain
two points and 23-2e contain one. Taking the union of the three sets
of points that are alone in their row leaves at least

    75 - (69 - 2*(e_x + e_y + e_z)) = 6 + 2*(e_x + e_y + e_z)

points with a partner in all three directions. Each such point gives
a four-point cross, with the three partners unique.

A rooted cross has exactly 1,771 shapes up to the full cube group.
In each direction record the ordered pair (root coordinate, partner
coordinate). There are 7*6 choices. End reversal pairs them without
fixed pairs, giving 21 types. The three directions form an unordered
multiset of size three, giving binomial(23,3). Every combination gives
a legal four-point cross. Only the cross is normalized. Its completion
can be entirely asymmetric.

Possible experiment, no exclusion yet: choose the least cross shape
present, fix its four points and forbid every smaller shape anywhere
else. Require at least six roots, with the stronger count above as rows
become empty. Compare first on small cubes. For a probability-based
test, conditioning whole boards on the same occupied cross would impose
extra consistency. Agreement just on the distribution of a shared row
already follows from shared first and second moments since a row holds
at most two points.

## Earlier work: the fractional 75

[TRIPLES](TRIPLES.md) describes a fractional 75, now excluded (see the last
section). Regenerate it with `.venv/bin/python -m a7.triples` from the
repository root. The arrays are local in `build/a7/triples.npz`. The separate
check is `.venv/bin/python -m a7.check_triples`. They contain moments, not a
point set. The [three-row pilot](rows.py) also needs SciPy.

## Four-row result

Run `python -m a7.four` with SciPy after generating the triple certificate.
For x = 3 and y = 0,2,4,6 the pilot found 230,920 legal four-row patterns
in 58,071 reflection orbits. The first 4,000 columns left positive error.
Adding 1,500 columns gave numerical feasibility with maximum orbit-sum
residual 7.23e-14. A single joint distribution covers all four overlapping
row triples, including unequal gaps. This uses the rounded data.

The next experiment targeted an entire x = 3 plane (done, see below). All 35 row
triples would then share one distribution. Work with the eight symmetries
of the square and one constraint per orbit of squarefree monomials of
degree 0–3 (2,579 orbits). Use the same orbit-sum convention as four.py.
Start with sampled boards, solve a restricted master LP, then price
omitted columns by maximizing the dual polynomial on legal boards.
Add a batch of high-scoring boards per iteration. For infeasibility,
verify a strict separating gap with rational coefficients and account
for the correction bound in TRIPLES.md. A separator cuts this candidate
only. Reoptimize the global relaxation afterward.

    clang++ -std=c++17 -O3 a7/price.cpp -o build/a7/price
    build/a7/price build/a7/weights

The pricing prototype visits all 101,612,896 legal planar subsets in
about two seconds. Its input is a native float64 array of shape (50,50,50)
in C order. Index each monomial by its increasing cell IDs in 0–48 and
pad on the right with 49. Use identical weights for every image in an
orbit. A local pilot in ignored build/a7/plane_lp.py ended abnormally
on 28,018 sampled boards. Its tentative dual, normalized to target 1
by build/a7/price.py, scored 8.377214 on a legal board. This rules out
that separator. The last section below settles the question.

## Whole planes: resolved for the saved 75

The saved fractional 75 is excluded. For each of x = 0, 1, 2, 3 no
distribution on legal boards has its moments. Find the separators, then
check them with integer weights against all 101,612,896 boards, allowing
for the repair bound of TRIPLES.md (SciPy needed):

    python -m a7.plane 0 1 2 3
    python -m a7.check_plane 0 1 2 3

This excludes one candidate. It does not change the interval 74-84.

The remaining notes are floating point or heuristic. Scripts are local in
ignored build/a7/explore and contain absolute scratch paths.

* Put plane hulls (normals 100, 110, 111) into the full triple relaxation,
  without line slack products or semidefinite conditions. It allows 16 and
  excludes 17 at n = 3, allows 28 and excludes 29 at n = 4, allows 45 and
  excludes 46 at n = 5 (true maximum 40). It is not exact at n = 5.
* Conditioning coordinate planes on an outside cell lowers the n = 4
  cutoff from above 28.5 to below 28.2. The n = 5 run is unfinished.
* Annealing found 52, 60 and 68 points in the first 4, 5 and 6 layers.
  Tests that see only six layers therefore cannot exclude 75.
* The best sets are hollow, but forcing any single cell except the centre
  still gave 73 (centre 72). A large cost per inner point is false.

## Sampling results

These are evidence, not proof. Headers describe the methods and their limits.

* `symshadow.cpp` looks for large invariant sets. The largest it found at
  n = 7 in cases 1-6 have 72, 72, 72, 73, 74 and 73 points.
* `shadow.cpp` looks for large sets in general. At n = 7 it found many sets
  of 73 but missed the known 74, so it says nothing about 75.
* Among 47 classes of sets with at least 73 points, 30 have no symmetry.
