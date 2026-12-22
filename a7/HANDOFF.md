# Side seven research handoff

Work on `attack-a7`. The goal is an exact value. The interval from our own computations is
**74–84**. The lower bound has a Lean proof. The upper bound comes from
one C++ search with internal cross-checks. See [README](README.md) for
the case split. Independent reproduction of the upper bound is outstanding.

## 21 December 2026 update for CC

Yu reports **74–80**. See [the 80 search and 75 split](yu80/README.md)
for source, build, results and next experiment. Start with the 173
unequally spaced profiles with gap ratio 1 to 2. Keep the 80 search
separate. Its MML and MLM rectangles are complete and independently
rechecked at the final DFS stage. Sixteen other types remain open.

See [perpendicular planes](#perpendicular-planes-at-75) for unrestricted
constraints on a 75. The symmetry result below is independent of them.

## Current work: can a 75 have symmetry?

**Settled by exhaustive computation on 2026-12-18.** Every legal
75-point set in the 7×7×7 grid has trivial stabilizer under the 48
cube symmetries. Any such set would have 48 distinct images. Existence
of an asymmetric 75 remains open, so the interval for a(7) stays 74–84.

The cube group consists of signed coordinate permutations about the
centre. Every nonidentity element has a power of order 2 or 3.
`test_dense.py` checks all 47 elements against the six representatives
in the historical table below. Their conjugacy classes have sizes 1, 3,
3, 6, 6 and 8. An invariant set is invariant under every power, and a
change of coordinates takes conjugate symmetries to the same case.
In case 1 odd size forces the centre, which is the midpoint of
every other pair. The complete logs for cases 2, 3, 5 and 6 all
end with zero sets. The four complete case 4 searches cover every
possible position of the fixed point.

| AXIS | t | Sets | Nodes | Seconds |
| ---: | --- | ---: | ---: | ---: |
| 0 | 0, 6 | 0 | 111,146,264,194 | 921.29 |
| 1 | 1, 5 | 0 | 306,289,008,177 | 1,575.20 |
| 2 | 2, 4 | 0 | 24,327,678,863 | 543.48 |
| 3 | 3 | 0 | 1,147,767,055 | 37.41 |

The new AXIS=0 run used all 4,938 first-board jobs, every eligible
second board, ten threads and no control file. The process exited
successfully after joining all workers. The local log is
`build/a7/edgepilot/dense-full.log`. Run these commands from the repository root.

    mkdir -p build/a7/edgepilot
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/fast_slices.cpp -o build/a7/edgepilot/fast_slices
    unset SAMPLE STRIDE
    DENSE=1 AXIS=0 build/a7/edgepilot/fast_slices 7 4 75 10 print
    # AXIS n 7 type 4 target 75: 0 sets, 111146264194 nodes, 921.29 s

The other rows use the earlier full runs under “Case 4 by axis
position”. Earlier descriptions of an open endpoint below are historical.

### Adaptive search for the last two axis endpoints

For the edge half turn, the fixed points (3,t,t) are collinear, so
at most two can be present. All other points come in pairs. A set of
75 therefore has exactly one fixed point. Simultaneous reversal of y
and z exchanges the endpoints and commutes with the half turn. It
suffices to test (3,0,0). No bounds from the two-plane search are
needed.

With `DENSE=1`, case 4 still begins with the widest open slice A.
Reversal of x fixes the axis and preserves every slice, so we may
keep the smaller orientation of A. The next slice B is a fullest
remaining slice **within** heights |y+z−6| ≤ 3, also including the
widest remaining slice in the candidate pool. Every completion has
a unique B after breaking ties by smaller height. If B has v points,
earlier heights in the pool have at most v−2 and later ones at most v.
This uses the fact that all open slices have even size. Slices outside
the pool keep their old bounds.

After B, a slice's cap is the smaller of its inherited bound and the
largest board fitting the current bans. The sum of caps minus the
remaining target is the slack. A negative slack rules out completion.
For any open slice with positive cap h, try every fitting board of size
h. All other completions have at most h−2 there. This second branch
costs two units of slack and leaves the slice open, so we can choose
another slice first. When all caps are zero only empty boards remain.
Each step closes a slice or decreases a cap. The score used to choose
the slice affects only the order. This partition also works if there
is no fitting board of exactly the capped size.

#### Checks

Run from the repository root in a clean build directory with `SAMPLE`,
`STRIDE` and `AXIS` unset. The local run used a separate directory
under `build/a7/edgepilot` to preserve older binaries.

    mkdir -p build/a7
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/fast_slices.cpp -o build/a7/fast_slices
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/backbone.cpp -o build/a7/backbone
    DENSE=1 python3 -m a7.test_slices build/a7/fast_slices 4 5
    python3 -m a7.test_slices build/a7/backbone 4
    LEARN=1 python3 -m a7.test_slices build/a7/backbone 4
    DENSE=1 python3 -m a7.test_backbone
    python3 -m a7.test_dense build/a7/fast_slices

The small-grid counts passed. The endpoint comparisons matched all
292, 330, 48 and 9,928 sets. The axis splits from the endpoints inward
were (330,0), (82,0) and (48,0,0) at (n,k) = (3,11), (3,13) and (5,39).
At (5,35) the two endpoints gave 528,394 sets. The side-seven controls
recovered four copies each of the known 73 and rotated 74 in 211 nodes
(0.16 s) and 94 nodes (1.92 s). Backbone recovered the 73 in 24 nodes
(1.06 s), or 20 nodes (1.07 s) with learning. These are restricted
positive controls. A separate unrestricted repeat for the centre gave
the same exclusion as before.

    DENSE=1 AXIS=3 build/a7/edgepilot/fast_slices 7 4 75 4 print  # 0 sets, 136,564,404 nodes, 3.84 s

#### Endpoint timing samples only

    DENSE=1 AXIS=0 STRIDE=1024 build/a7/edgepilot/fast_slices 7 4 75 10 print  # 110,250,129 nodes, 1.12 s
    DENSE=1 AXIS=0 STRIDE=128  build/a7/edgepilot/fast_slices 7 4 75 10 print  # 868,956,985 nodes, 7.62 s
    DENSE=1 AXIS=0 STRIDE=32   build/a7/edgepilot/fast_slices 7 4 75 10 print  # 3,478,602,219 nodes, 27.68 s

The last sample projected about 15 minutes, compared with the earlier
5.6-hour estimate. The second-board partition changed, so these samples
and the earlier ones cover different branches. In separate scratch tests
at stride 16,384 the y/z shortage check alone cut 235,802,907 visits
(1.18 s) to 234,797,632 (1.33 s). Adding forced orbit checks and the
earlier two-plane exclusions gave 205,445,483 visits (1.13 s). None
of these scratch filters are in the adaptive solver.

### Earlier symmetry notes before the endpoint run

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
  catalogue. The unrestricted rectangle pilot below independently
  reproduces all four fixed-set counts.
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

### Row-unit endpoint search (endpoint.cpp)

A different exact search for case 4, any fixed-point position t. With
F = (m,t,t), the half turn maps the x-parallel row (y,z) onto (z,y) and
reverses x. The 21 row pairs with y < z are units holding 0, 1 or 2
points (each doubled by the symmetry). The 6 diagonal rows (y,y), y != t,
hold at most one mirror pair. Row (t,t) holds only F. Hence the size is
1 + 2 * (units used), and for 75 the total shortfall from 48 full units
is exactly 11. The search branches on the unit with fewest open cells and
prunes on the shortfall forced by blocked cells, plus the shortage of the
y-parallel lines (exactly 98 - k in total).

    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/endpoint.cpp -o build/a7/endpoint
    THREADS=10 CUT=6 build/a7/endpoint 7 0 75 print   # n t k

Checks: an independent orbit brute force at n = 3 matches every count for
k = 9, 11, 13 and t = 0, 1, 2 (for example 220, 165, 41 at t = 0). At n = 5
the counts for k = 35-41 match fast_slices with AXIS=t exactly, allowing
for AXIS counting both endpoints (264,197 x 2 = 528,394 at k = 35, t = 0;
24 x 2 = 48 at k = 39; 0 at 41). It is sound but slow at n = 7: with CUT=6
no 1% of the 711 (t = 3) or 965 (t = 0) jobs finished in 150 s, so it is
slower than fast_slices, which closed t = 3 in 37 s. Do not use it for the
exclusion as it stands. Lines through F are no help: F lies on an edge, so
they are rays, and 269 rays are available for 74 points.

**Open task:** the endpoint AXIS=0. The existing validated route is
`AXIS=0 build/a7/fast_slices 7 4 75 10 print`, estimated at 5.6 hours on
ten threads from a stride sample. Untried speedups: the y/z line shortage
budget across slices (each direction is short by exactly 23 points), and
restricting fast_slices to the part not already excluded by backbone
(d, m <= 5 and d + m <= 8).

**Update (2026-12-18).** The adaptive search at the top of this file
closed AXIS=0 without either restriction. Only the unrestricted
existence question remains for 75.

## Unrestricted rectangle pilot

A full row holds two points. Two parallel planes sharing two full row
indices give a rectangle in the projection along the rows. Its four
corners represent eight points. Full columns give a second direction.
The following computations allow asymmetric sets throughout.

    mkdir -p build/a7
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/rectangles.cpp -o build/a7/rectangles
    python3 -m a7.test_rectangles
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/rectangle_pairs.cpp -o build/a7/rectangle_pairs
    build/a7/rectangle_pairs

### Side five

The two largest x planes in a 41 have sizes at least 9 and 8 since no
plane exceeds 10. Hence they have at least 4 and 3 full rows and likewise
columns. Among five indices there are at least two shared in each direction.
This is automatic from the sizes. The solver asserts the rectangle
property on every starting pair. It does not take credit for eliminating
any pairs this way.

The solver tries the two largest planes A,B, resolving ties by lower
height. By reversing x if necessary the first maximum is at height 0,
1 or 2. Within the plane, a square symmetry puts A in minimum mask
order. These transformations apply to the whole set. Try every legal
B and cap each remaining plane using both tie rules. The first two
modes need no comparison with the other axes. In mode 2 rotate a
globally fullest plane to be perpendicular to x first. This allows
capping every transverse plane by the size of A.

Each pair of selected points at distinct heights forbids its integral
secant intersections on every other plane. Triples at one height are
already checked in the planar catalogue. The subset maximum table gives
the exact largest legal board in each unblocked mask. For transverse
planes use the already chosen cells plus all unblocked cells in the
open layers. Ignoring the requirement to include the chosen cells gives
a safe upper bound. Drop a branch if any axis falls short. Otherwise
enumerate all boards large enough for the other planes still to supply
the balance. Two bitset lookups test the two halves of the forbidden
mask. The leading size and orientation reductions may retain duplicates
up to the cube group.

    build/a7/rectangles 41 10 1 2    # target threads stride mode

Only stride 1 is exhaustive. All three modes covered 3,850,560 starting
pairs each, with no 41. Any larger legal set would contain a 41.

| Mode | Nodes | Example wall time |
| --- | ---: | ---: |
| 0, x bounds only | 321,971,080 | 0.58 s |
| 1, all axes | 275,819,907 | 0.50 s |
| 2, all axes and global maximum | 266,513,082 | 0.51 s |

For 40 the test first recovers results/n5.txt after orientation. Then
it runs without any witness in all three modes. Expanding the outputs
by all 48 cube symmetries gives the same **4,898 sets in 119 classes**
in each mode. Of these, 87 classes have trivial stabilizer (48 images),
29 have 24 images, two have 12 images and one has two images. The
independent Python checker verifies one representative per class.
Counting the sets fixed by the four involutions gives 2, 0, 60, 54,
in agreement with the earlier symmetric searches.

### What transfers to seven

In any direction of a hypothetical 75 there are two parallel planes
of size at least 11 sharing two full rows AND two full columns.
If the maximum is at least 12 then the runner-up has at least 11
since the maximum is at most 14. They share at least 5+4−7=2
full indices in each direction.

Otherwise at least five planes have 11 points (four would allow only
74). Choose five of these. For each plane take the indices of its
non-full rows and pad this set to three indices arbitrarily. Connect
two planes when their triples are disjoint. This graph is bipartite.
A triangle would require nine indices, and around a five-cycle each
index occurs at most twice, allowing only 14 of the required 15
occurrences. These are all possible odd cycles on five vertices.
Repeat with columns. Two planes agree on both bipartition colors by
pigeonhole. Their padded row triples intersect, so their union has at
most five elements, leaving at least two rows full in both planes.
The same holds for columns. The result promises some pair, so one
cannot impose it on a preselected tie-break pair of 11s.

The exact side-seven catalogue contains 4,399,596 boards of size 11.
Counting ordered pairs by masks of full rows and columns leaves
18,155,307,405,804 out of 19,356,444,963,216 pairs at two specified
heights. This tests only the shared rectangle condition. These counts
are not counts of extendible pairs. Direct pair enumeration looks
expensive. A next test is to group boards by their intersections
with perpendicular planes and require support from all three axes
before enumerating individual board pairs.

### Perpendicular plane support pilot for 75 (sampling only)

Assume all coordinate planes hold at most 11. In each direction the
seven deficits from 11 sum to two, so five or more heights have size
11. Every five-element subset of 0 through 6 contains a three-term
arithmetic progression. This small check also gives a cover by just
012, 123 and 036 up to reversal. Here 012 means heights 0,1,2.

    from itertools import combinations
    triples = [{0,1,2}, {1,2,3}, {0,3,6}]
    cover = triples + [{6-i for i in t} for t in triples]
    assert all(any(t <= set(p) for t in cover) for p in combinations(range(7), 5))

This is a separate choice of starting planes. Do not assume that
the equally spaced planes also satisfy the rectangle tie condition.

    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/support.cpp -o build/a7/support
    build/a7/support 1000 17

The pilot samples 1,000 ordered pairs of 11-point boards with replacement
for the outer two heights. For each it enumerates all legal 11-point
middle boards avoiding the cross-plane secants. The same outer pairs
and middle boards work at all six spacings up to translation and scaling.
The tests on the other four heights change with the placement.

1. Group perpendicular planes by the exact three row masks forced by
   the selected boards. Cache the maximum size of a legal completion
   with those rows, capped at 11. Sum the seven maxima in each direction.
2. Recompute these maxima accounting for cells forbidden by *all* secants
   between the three selected boards, including secants not contained
   in the perpendicular plane.
3. Check capacities on the four remaining parallel planes as well.

A sum below 75 rejects the triple. It suffices to search down to 9
points per plane since any lower capacity already violates the budget.
All 27 placements from results/n7.txt passed a control using its actual
target 74 with cap 13. The pilot does not require symmetry.

| Heights | Middle boards | After row groups | After all secants | After parallel check | Outer pairs left | Seconds |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 012 | 4,194,692 | 4,123,007 | 227,378 | 191,124 | 678 | 5.51 |
| 123 | 4,194,692 | 4,061,652 | 5,135 | 3,236 | 177 | 4.10 |
| 234 | 4,194,692 | 3,649,525 | 41 | 30 | 7 | 3.13 |
| 024 | 4,194,692 | 4,119,397 | 3,472 | 2,600 | 162 | 4.47 |
| 135 | 4,194,692 | 4,061,334 | 169,208 | 154,211 | 731 | 5.62 |
| 036 | 4,194,692 | 3,974,792 | 532,650 | 532,532 | 856 | 6.74 |

The counts apply to sampled board triples, not completed cubes. The
intersection signatures alone did little. The big reduction came from
outside secants at heights 234. Even there, 1,000 outer pairs is a tiny
sample of over 19 trillion. No new exclusion follows.

Next experiment: always anchor at 234, allowing the middle three sizes
to sum to 31, 32 or 33. This covers every profile under the ceiling 11.
Measure both survival and the cost of the much larger size-9 and size-10
catalogues. Compare to the 012 and 036 cases per profile. In particular,
profile (11,11,10,11,11,10,11) has only 036 at size 11 throughout.
Test partial middle boards before enumerating all completions if the
extra catalogue sizes dominate. The separate case with a plane of 12
or more remains open.

### Negative pilots for the unrestricted 75 (sampling only)

Sources are local in build/a7/pilots. None of these is an exclusion.

* `central.cpp` (any size profile, three equally spaced planes) is sound:
  `python3 -m a7.test_central` matched the exact n = 5 sets in the cases it
  finished. As an exhaustive method it needs about 10^17 tests at n = 7,
  because the test on the two outer planes alone removes only about 1%.
* Two adjacent 11-point planes alone prune almost nothing: for a sampled
  first board, 99.99% of all 4.4 million second boards pass the exact
  capacity test on the other five planes; 2,000 of 2,000 sampled pairs also
  pass the perpendicular-plane test (adj.cpp, adj2.cpp).
* Three mutually perpendicular planes of 12-14 points that agree on their
  common lines: all sampled pairs pass, and 7-100% of compatible third
  planes pass, about 10^12-10^13 survivors per height triple (cross.cpp).
  There are 471,860 / 15,532 / 132 boards of size 12 / 13 / 14.
* No saved 73 or 74 has every coordinate plane at most 11.
* Pair-level linear relaxation (x_i, y_ij; line, emptiness and total
  constraints, lazily separated; rlt.py, slim.py): it allows 30 at n = 4
  (true 28) and fixing one plane excluded 29 in 24 of 24 samples, but at
  n = 5 it allows 41 even with a 9-point plane fixed (6 of 6 samples).
  Dead, and too slow at n = 7 anyway.
* Wang-Landau counting of legal sets by size (wl.cpp) reproduces n = 5:
  about 5,100 sets of 40 against the exact 4,898, in one minute. A smooth
  extrapolation of the extension counts predicts about 30 sets of 41 where
  there are none, so it overestimates near the maximum. At n = 7 the walk
  reached only 70-71 in three minutes; converged counts up to 74 would take
  hours and still give evidence, not proof.
* Plain CP-SAT with a cap on every coordinate plane (build/a7/pilots/ceil.py:
  one constraint per line, plane sizes as bounded sums, larger outer plane
  first on each axis; OR-Tools 9.15, 6 workers). n = 5, 40 points, cap 8:
  found a set with every plane 8 in 1.1 s. n = 5, 41 points, cap 10 (no
  restriction): UNKNOWN after 300 s, so it cannot even reprove a(5) = 40.
  n = 7, 72 points, cap 11: UNKNOWN after 150 s, although saved 72s with all
  planes ≤ 11 exist (build/a7/run8-712.txt). Not a route to the ceiling-11 case.
* Plain CDCL (PySAT 1.9: CaDiCaL 1.9.5 and Glucose 4; one clause per collinear
  triple, sequential counter or totalizer for the total; build/a7/pilots/satpilot.py)
  is no better: n = 4, 29 UNSAT in 0.1 s; n = 5, 40 SAT in 15 s; n = 5, 41
  UNKNOWN after 240 s in all three variants. For comparison, rectangles.cpp
  excludes 41 in 0.5 s. General solvers lose to the custom searches here.
* Exact side-five pattern (all 4,898 sets of 40, via `PRINT_ALL=1
  build/a7/rectangles 40 10 1 2`): the centre is never used, all three central
  axis lines are empty in 275 of the 284 listed sets, the central planes hold
  4–8 of a possible 10, and the shell holds 33–40 of the 40. Every saved 73
  and 74 at side seven also leaves the centre empty.
* Local bounds cannot reach 74. Any bound built from maxima of sub-regions
  fails, because the four layers x = 0, 2, 4, 6 alone hold at least 52
  (annealing, after scaling x by two) and any two of the other three hold
  28 (two legal 14-point boards never form a line with each other). That
  is 80 > 74. This includes unions of parity colours: both parts are unions
  of four colours. More generally, a linear program whose constraints say
  |S ∩ R| ≤ max(R) for chosen regions R allows density min max(R)/|R| in
  every cell. Its value is at least 343 times that. To go below 75 some R
  needs density under 75/343 = 0.219, but six consecutive layers already
  allow 68/294 = 0.231. Only regions that are almost the whole cube could help.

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

### When crosses must meet (exact)

Join two points if they share an axis-parallel row, at any distance.
Write E for the total empty rows in all three directions, n_i for the
number of points of degree i, and R = n_3 for the number of cross roots.
For 75 points the graph has M = 78 + E edges. The degree sum gives

    R = 6 + 2E + n_1 + 2 n_0.

Let A count edges joining two roots and B count edges with no root.
Counting edge ends at roots gives 3R = M + A − B. Thus

    A = 5E − 60 + 3 n_1 + 6 n_0 + B.

At E ≥ 13 at least five pairs of roots share rows. At E = 12, avoiding
such a pair requires exactly 30 roots, 45 degree-two points, and every
edge between those two groups. Each direction must then have exactly
30 full rows and four empty ones.

Even when the roots do not share a row, two crosses can share an arm
point. Let S count nonroots with two root neighbours. The nonroots
receive 3R − 2A edges from roots and can take at most one each, plus
one extra per shared point. Hence 2A + S ≥ 4R + n_0 − 75. At E ≥ 7
some crosses must meet. If **all** crosses are disjoint then E ≤ 6.
Taking the direction with most empty rows as the normal leaves at most
four empty rows in the other two directions together. At least three
of the seven parallel planes then have every in-plane row and column
occupied. These are necessary conditions only.

There are **84,537** shapes of a marked linked pair, up to the cube
group. Order the roots temporarily and fix the direction joining them.
The joining coordinate has 21 types up to reversal. Each transverse
coordinate has 7×6×6/2 = 126 types (shared root coordinate, then the two
arm coordinates, modulo reversal). Take an unordered pair of transverse
types, then identify simultaneous root swaps. The test below enumerates
this quotient. Every shape is legal by itself since the two parallel
planes each contain just three noncollinear points.

### Cross compatibility pilot (sampling only)

`cross_links.cpp` includes `central.cpp`. Assume the ceiling 11 and
start with three consecutive 11-point planes. Sample ordered outer
pairs, enumerate all middle boards, apply the independent capacity
checks, then keep up to 1,000 survivors by reservoir sampling. This
does not cover all size profiles. The pilot tests consistency of the
cross arms without assuming they all have partners.

Each plane has a list of possible boards. After deletion, the largest
sizes in each direction must still sum to at least 75. Drop boards too
small to reach that total even with the other six maxima. Iterate each
level to stability. A real completion witnesses every required match.

0. Match y and z boards on the entire x row they share.
1. Add the remaining x planes and match rows in all directions.
2. At each occupied cell require the other two planes to agree on
   the third line through the cell while matching the first plane.
3. On each full row require one choice of the second plane to work
   at both ends at once.
4. Require that same choice to work at all seven positions, even
   where the shared row is empty at that position.

Run from the repository root with the earlier fast_slices and rectangles
test binaries available. The optional run files are local examples.

    mkdir -p build/a7/links
    for n in 3 5 7; do
        clang++ -std=c++17 -O3 -mcpu=native -DN=$n a7/cross_links.cpp -o build/a7/links/link$n
    done
    python3 -m a7.test_cross_links
    python3 -m a7.test_cross_links build/a7/run*-7*.txt
    DIRECT=1 build/a7/links/link7 2 3000 1000 46
    DIRECT=1 build/a7/links/link7 1 1000 1000 46
    DIRECT=1 build/a7/links/link7 0 1000 1000 46

The controls use the witness plane sizes and check retention of every
witness board in all three orientations. All 246, 852 and 3 placements
passed at n = 3, 5 and 7 respectively. The side-five inputs expand to
the known 4,898 sets. The known 74 has E = 13, R = 37 and A = 37.
Among 15 distinct local classes of 73 the ranges were 6–24, 30–52 and
24–63. The existing test_slices, test_backbone and test_dense passed.

| Heights | Triples | Independent | Pilot | Unknown | L0 | L1 | L2 | L3 | L4 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 234 | 12,406,593 | 56 | 56 | 0 | 1 | 1 | 1 | 1 | 0 |
| 123 | 4,194,974 | 4,113 | 1,000 | 1 | 66 | 14 | 13 | 13 | 1 |
| 012 | 4,194,974 | 170,609 | 1,000 | 21 | 125 | 50 | 42 | 42 | 1 |

Unknown means the trial exceeded 500,000 stored board entries. Those
trials are omitted from the level counts and included in the independent
direct completion comparison. Timings below separate anchor generation
from the two alternatives for the same pilot triples.

| Heights | Anchor seconds | Board entries generated | Filter seconds | Direct nodes | Direct seconds |
| --- | ---: | ---: | ---: | ---: | ---: |
| 234 | 11.669 | 32,805 | 0.013 | 31,780 | 0.019 |
| 123 | 3.425 | 4,503,615 | 1.613 | 239,780 | 0.136 |
| 012 | 5.235 | 24,396,540 | 7.244 | 729,798 | 0.190 |

Direct completion found zero sets on these 2,056 sampled triples.
Level 3 removed none of the 56 survivors from level 2. Checking all
seven positions left two. Direct completion was cheaper overall.
The main cost for central triples was generating the anchors. A useful
next test would apply the shared-row condition **before** enumerating
the middle board, with the remaining cells represented by possible
row masks. No general exclusion follows from the pilot.

### Early row checks (sampling only)

`early_rows.cpp` tests the suggestion above on consecutive size-11
triples under a global ceiling of 11. No symmetry is imposed. The
arguments are first height, number of sampled outer pairs, number of
middle rows left at the check, and seed. Each mode gets the same pairs.

    mkdir -p build/a7/early
    for n in 3 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -DN=$n a7/early_rows.cpp -o build/a7/early/link$n
    done
    (echo 74; tail -n +2 results/n7.txt) | build/a7/early/link7 control
    build/a7/fast_slices 3 4 13 4 print | awk '/^SET /{print NF-1;for(i=2;i<=NF;i++)print substr($i,1,1),substr($i,2,1),substr($i,3,1)}' | build/a7/early/link3 control
    PRINT_ALL=1 build/a7/rectangles 40 10 1 2 | awk '/^SET /{print NF-1;for(i=2;i<=NF;i++)print substr($i,1,1),substr($i,2,1),substr($i,3,1)}' | build/a7/early/link5 control
    build/a7/early/link7 2 3000 1 46
    build/a7/early/link7 1 250 1 46
    build/a7/early/link7 0 50 1 46

Mode 0 uses the original enumeration and independent plane capacities
from central.cpp. Modes 1–3 fill the middle board in that same order
and still run the original test at every surviving leaf. Checks on an
unfinished board retain all selected points and give undecided rows
every cell still available. Precompute the outside cells blocked by
each possible middle point together with the outer pair. Future choices
can only remove possibilities.

1. Bound the outside boards by row and column counts. Each x-line
   contributes at most two available cells to its two transverse planes.
2. Also compute the maximum legal size in each transverse plane with
   the selected cells required. The seven maxima must sum to at least
   75 in each direction.
3. Also enumerate transverse boards large enough given the other six
   maxima. Keep a board only if each intersecting plane can match its
   complete shared row, including empty positions. Iterate to stability.
   At more than 1,024 boards for a plane, abandon the check and keep
   the branch. A completion supplies a matching board at every step.

| Heights | Mode | DFS nodes | Completed middles | Pass | Seconds |
| --- | ---: | ---: | ---: | ---: | ---: |
| 234 | 0 | uncounted | 12,406,593 | 56 | 12.851 |
| 234 | 1 | 19,022,226 | 1,802,095 | 56 | 2.941 |
| 234 | 2 | 17,188,443 | 2,986 | 56 | 1.162 |
| 234 | 3 | 17,186,047 | 597 | 24 | 1.324 |
| 123 | 0 | uncounted | 914,565 | 988 | 0.744 |
| 123 | 1 | 1,877,797 | 539,440 | 988 | 0.548 |
| 123 | 2 | 1,339,011 | 15,779 | 988 | 0.397 |
| 123 | 3 | 1,327,605 | 4,641 | 517 | 0.931 |
| 012 | 0 | uncounted | 158,443 | 7,315 | 0.216 |
| 012 | 1 | 408,149 | 136,545 | 7,315 | 0.211 |
| 012 | 2 | 290,722 | 23,107 | 7,315 | 0.240 |
| 012 | 3 | 276,941 | 9,754 | 4,879 | 1.233 |

Times exclude shared setup and the audit. Mode 3 skipped the expensive
check on 229, 1,699 and 4,051 prefixes respectively. The original
completion DFS found zero completions for all 32, 471 and 2,436
additional rejections (18,475 nodes in 0.014 s, 40,460 in 0.016 s,
728,521 in 0.205 s). Both searches share geometry code. A pass means
only that these filters did not reject the triple.

    build/a7/early/link7 2 500 2 46   # mode 2, 1,224,061 nodes, 0.380 s
    build/a7/early/link7 2 500 1 46   # mode 2, 2,778,188 nodes, 0.197 s
    build/a7/early/link7 2 500 1 127  # mode 2, 3,075,358 nodes, 0.209 s

One row left was faster for the central sample. On the fresh seed,
mode 0 took 2.214 s and mode 2 retained the same 12 survivors.
Prefer mode 2 for 234 and 123. Full matching saved fewer direct
completion seconds than it cost. Even a tenfold improvement leaves
the trillions of possible starting pairs out of reach.

Controls followed known sets at both depths. All 492 side-three and
5,112 side-five checks passed without list cutoffs. On the known 74
all 30 checks passed the cheap bounds but hit the list limit. To test
full matching too, the control also fixes three extra outside planes
to the witness. All 30 restricted checks passed without cutoff.
The existing test_slices, test_backbone and test_dense checks passed.

### Grouping outer boards (pilot)

`pair_groups.cpp` fixes A, then tries up to 32 boards C simultaneously.
Each middle cell has a bit mask of compatible choices of C. Intersect
these masks as cells enter. At the last row, take the union of cells
available outside the triple and remove only cells forbidden for every
possible C contributing to a selected middle point. This overestimates
the space available for each individual C. Reject the whole branch if
the four outside planes cannot supply 42 points. Otherwise check each
surviving lane with the early row solver. The pilot compares the actual
surviving middle boards, sorted separately for every pair.

    mkdir -p build/a7/groups
    for n in 3 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -DN=$n a7/pair_groups.cpp -o build/a7/groups/link$n
    done
    build/a7/groups/link7 2 80 8 46
    SIGNATURE=1 CENSUS=1 build/a7/groups/link7 2 128 8 46

The first sample grouped consecutive catalogue entries at heights 234.
Single and grouped visits were 3,983,023 and 3,649,351 (0.286 and
0.290 s). Both retained two triples. The second sample fixed A to mask
299178851829280 and sorted C by the set of forbidden midpoints.
Sorting took 0.170 s. Visits fell from 6,860,706 to 4,274,457, but
times excluding sorting were 0.496 and 0.487 s. Both retained 16 triples.

**Separate exact count for this one A.** CENSUS tested every C for
existence of an 11-point middle board ignoring the four outside planes.
For a sorted block test the union of allowed cells. On failure all
members fail. On success split unless all masks agree. There were
1,930,921 distinct forbidden masks, 4,981,576 range checks in 0.735 s
and only 34,828 out of 4,399,596 boards C rejected. Of those, 22,688
were rejected in groups. This explains why reducing the workload
requires more than checking the middle plane alone for this A.

For the control commands use the same inputs as for early_rows above
with `groups` in place of `early`. All 246 and 2,556 small placements
matched full independent-capacity enumeration for eight orientations
of C. All 15 restricted side-seven witness placements passed.

### Choosing the central board first (timing samples)

Fix a plane with ten points in the central 5×5 square. At heights
2,3,4 all of size 11, compare putting this board at height 2 and
filling 3 last against putting it at 3 and filling 4 last. Different
placements are different subproblems. The comparison selects which
subproblem to attack. It cannot exclude a placement.

    build/a7/inner/link7 outer 10000 10
    build/a7/inner/link7 middle 10000 10
    build/a7/wider/link7 wide 12000 5 11 11 9
    build/a7/wider/link7 wide 12000 5 10 11 10

With 10,000 sampled partners per representative, outer used 633,926,861
nodes in 2.085 s. Middle used 4,031,486 in 0.023 s. With 12,000
partners per representative, the wider spacing used 4,892,003
nodes before completion in each profile. The two pilots took 0.568
and 0.388 s including completion. Times sum the per-representative
timers and exclude catalogue construction. Sample sizes above zero
shuffle and truncate the partner catalogue.

### Central 5×5 square search under the ceiling 11

**Exhaustive result.** If a legal 75 has every coordinate plane of
size at most 11, each of the three central planes contains at most
nine points in its central 5×5 square. No symmetry assumption is needed.
All six runs exited successfully with zero sets and passed the log
audit. Times sum the five representative searches per run, excluding
setup. Some searches ran concurrently.

| Sizes at 2,3,4 | Initial DFS nodes | Triples passed | Completion nodes | Seconds |
| --- | ---: | ---: | ---: | ---: |
| 11,10,10 | 6,173,584,391 | 187,157 | 6,936,824 | 89.534 |
| 11,10,11 | 1,587,539,849 | 2,084 | 276,500 | 9.814 |
| 11,11,10 | 6,899,716,589 | 40,378 | 7,925,087 | 127.489 |
| 11,11,11 | 1,768,218,714 | 212 | 78,251 | 9.257 |
| 10,11,10 | 1,799,189,635 | 4,925,744 | 191,735,704 | 125.023 |
| 11,11,9 | 1,799,189,635 | 2,452,301 | 454,560,138 | 107.629 |

Assume a legal 75 has at most 11 points in every coordinate plane.
Orient the central plane in question as x = 3. Its inner square is
1 ≤ y,z ≤ 5. If it has ten points there, all five inner rows and all
five inner columns are full. Any eleventh point in that plane must be
a corner. The two catalogues have 32 and 40 boards, each with five
classes under the eight square symmetries. Apply a square symmetry to
the entire cube to normalize this one board. No stabilizer is assumed.

Let (a,b,c) be the sizes at heights 2,3,4. Reversal of x fixes the
central board pointwise, so take a ≥ c. Since the other four planes
can hold at most 44, we need a+b+c ≥ 31. With b in {10,11} this
leaves exactly six profiles. In the two cases with b = 11 and sum 31,
heights 0,1,5,6 must all have size 11. Use heights 1,3,5 for the
initial triple in those cases (`wide`). The arguments a,b,c always
refer to heights 2,3,4. For the other profiles use 2,3,4 (`middle`).

Fix each central representative and try all 4,399,596 legal size-11
boards in the left plane of the triple. Enumerate the right plane
using mode 2 of early_rows with one row left. The secant table supports
interpolation and extrapolation. The chosen heights determine the open
planes and their remaining target. Complete surviving triples with
central.cpp, respecting the specified sizes. The workers check that
they processed every partner. No sampling or time-based cutoff occurs
inside a run with sample count zero.

    mkdir -p build/a7/wider
    for n in 3 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -DN=$n a7/inner.cpp -o build/a7/wider/link$n
    done
    build/a7/wider/link7 middle 0 10 11 11 11
    build/a7/wider/link7 middle 0 10 11 10 11
    build/a7/wider/link7 middle 0 10 11 10 10
    build/a7/wider/link7 middle 0 10 11 11 10
    build/a7/wider/link7 wide 0 10 10 11 10
    build/a7/wider/link7 wide 0 10 11 11 9
    python3 -m a7.test_inner
    python3 -m a7.test_inner build/a7/inner/f-*.log build/a7/wider/f-*.log

The local `middle` runs used the binary in build/a7/inner before
adding the optional spacing. The final source supports both spacings.
For controls use the early_rows inputs above with `wider` in place
of `early`. The final driver matched the original capacity search on
492 and 3,408 placements at sides three and five. All 12 restricted
controls on the 74 passed. The existing test_slices, test_backbone and
test_dense passed. The Python check enumerates all 10⁵ choices of two
points per inner row, tests the columns and triples independently, and
checks the four possible corners. Given the logs it also checks all
profile labels, representatives, multiplicities and partner counts.

## Perpendicular planes at 75

### Full planes in all three directions (exhaustive)

**A legal 75 has a direction in which every coordinate plane holds at
most 13 points.** Each plane holds at most 14 by its seven parallel
rows. We excluded one 14-point plane perpendicular to each axis. The
heights can differ and the set may be asymmetric. This strengthens
the full-plane part of the earlier 85 search. It says nothing about
the remaining case of that split at 75.

Choose one such plane per axis. Reverse coordinates and permute axes
to obtain heights 0 ≤ a ≤ b ≤ c ≤ 3. Try all legal 14-point boards
X(y,z), Y(x,z), Z(x,y) at these heights, requiring equality along
each common line. Among permutations preserving the three heights
keep a least union. Every completion can be taken along with its
union by the same symmetry. There were 18,086 consistent triples
before this last reduction and 7,987 after it. Of these, 1,148 had
legal unions. The complete search took 717,194,411 recursive visits
in 48.631 s, with zero sets. The log is build/a7/orth/full75.log.

### Central planes at 75 (exhaustive)

**In any legal 75 the sizes of x = 3, y = 3 and z = 3 sum to at most
38.** Count a point once for every plane it belongs to. In particular
at least one of these planes has at most 12 points. The result allows
arbitrary asymmetry and imposes no lower bound on any other plane.

Each size is at most 14. If their sum reaches 39 then either all three
are at least 13, or the decreasing sizes are (14,14,12), (14,14,11)
or (14,13,12). The four runs below cover these cases and found zero
solutions. All jobs finished without cutoffs. Times are the worker
phase in seconds, excluding setup.

| Central sizes | Tried | Legal unions | Nodes | Seconds |
| --- | ---: | ---: | ---: | ---: |
| All ≥ 13 | 19,080,050 | 897,042 | 654,974,798 | 42.588 |
| 14,14,12 | 275,883 | 17,167 | 20,981,089 | 1.522 |
| 14,14,11 | 1,607,243 | 145,364 | 479,883,791 | 28.802 |
| 14,13,12 | 22,422,307 | 1,572,909 | 4,272,562,706 | 211.236 |

For the threshold run, take the least of the three boards after
minimizing each over the eight square symmetries. Put that board in
Z in its minimizing orientation. The other two keys are at least its
key. Reversal of z fixes Z pointwise and orients X. For prescribed
sizes, assign the sizes to Z, X, Y in order. Orient Z by reversing
x and y independently, then X by reversing z. Avoid swapping x and y
since their required sizes can differ. In both cases take all triples
agreeing on their three common lines. Ties can duplicate work.

Both perpendicular-plane exclusions extend to larger sets. Keep the
union of the offending planes (at most 42 points) and delete elsewhere
until 75 remain. This would contradict the corresponding exclusion.
Neither result rules out broadly balanced plane counts.

### Completion and soundness

All three drivers use `orthogonal.cpp` and the planar routines from
`central.cpp`. For a chosen point m in the middle layer and p in
another layer, 2m−p is already excluded by the secant calculation.
The extra information here is that the full contents of three crossing
planes are fixed, including absent points.

* Use z as the stack coordinate. Every layer outside Z has a fixed row
  and column. Forbid all other cells on those lines. Check triples and
  exclude secants of the fixed union both within and across heights.
  A line spans either one height or three distinct heights.
* For each possible addition, precompute the bans it produces with
  all fixed points at other heights. When adding a board, also ban
  secants between its new points and previous additions. These cover
  all cross-height triples independent of the order of the layers.
* In each open layer compute the maximum legal additions to the fixed
  points within the available mask. A thread-local cache checks the
  entire mask and the job number within the thread. A collision causes
  recomputation. A layer of capacity zero can be closed immediately.
  If the sum of capacities falls short, stop. Otherwise choose a layer
  with few available cells. Enumerate every legal board between the
  remaining target less all other capacities and the layer's capacity,
  capped at the remaining target. Reaching the target leaves all other
  layers at their fixed contents. Check every result from its coordinates.

### Build and controls

    mkdir -p build/a7/orth
    for n in 3 5 7; do
        clang++ -O3 -mcpu=native -std=c++17 -pthread -DN=$n a7/orthogonal.cpp -o build/a7/orth/o$n
        clang++ -O3 -mcpu=native -std=c++17 -pthread -DN=$n a7/heart.cpp -o build/a7/orth/h$n
        clang++ -O3 -mcpu=native -std=c++17 -pthread -DN=$n a7/central_sizes.cpp -o build/a7/orth/z$n
    done
    python3 -m a7.test_orthogonal

The full runs and log audit use the following paths.

    build/a7/orth/o7 75 10 1 0 > build/a7/orth/full75.log
    build/a7/orth/h7 75 13 10 1 0 > build/a7/orth/heart13.log
    build/a7/orth/z7 75 14 14 12 10 1 0 > build/a7/orth/full-14-14-12.log
    build/a7/orth/z7 75 14 14 11 10 1 0 > build/a7/orth/full-14-14-11.log
    build/a7/orth/z7 75 14 13 12 10 1 0 > build/a7/orth/full-14-13-12.log
    python3 -m a7.audit_orthogonal

The audit reconstructed the full boards independently by walking
primitive directions, matched every height group's representative
count, checked the coverage of size triples of sum ≥ 39 and verified
the completed log summaries. It does not independently replay the
completion trees.

The controls use build/a7/slices and build/a7/rectangles as references.
Group known solutions by their exact three central planes and complete
each distinct union. This recovered the two sets of 16 at n = 3 in
5 nodes and all 4,898 sets of 40 at n = 5 from 1,265 unions in 191,560
nodes. The three-full-plane enumeration expanded to 2 and 144 sets
respectively. The central minimum-size test recovered 2 sets at
threshold 4 and 26 at threshold 8. Exact sizes (4,4,4) and (8,8,7)
recovered 2 and 48 sets. All comparisons use actual coordinates.
Fixing x = 3, y = 1, z = 5 from results/n7.txt recovered exactly the
known 74 in 154,097 nodes, with all remaining cells searched freely.

### Timing pilots only

The final two arguments are stride and per-job node limit. Only 1 and
0 respectively give an exhaustive search. The driver labels every
other combination PILOT. Initial estimates used the following commands.

    build/a7/orth/o7 75 10 18 5000000
    build/a7/orth/h7 75 13 10 32 1000000
    build/a7/orth/z7 75 14 13 12 6 256 300000
    build/a7/orth/z7 75 14 14 11 6 256 300000
    build/a7/orth/z7 75 14 14 12 6 256 300000

At heights 000 the first pilot visited 18,541,905 nodes in 2.461 s
with two cutoffs. The threshold pilot visited 20,277,379 nodes in
1.430 s. The exact-size pilots visited 17,789,358, 1,696,486 and
42,197 nodes in 2.357, 0.276 and 0.014 s respectively. The first had
three cutoffs. These times include some CPU contention.

## Plane sizes and row counts under the ceiling 11

**Verified by construction.** All 21 coordinate planes can simultaneously
avoid triples for every possible plane-size profile of a 75 under this
ceiling. This only covers lines with a zero direction component.

Along each axis there are 77 − 75 = 2 missing points. Record their plane
indices i ≤ j, repeated for a 9 (type A), distinct for two 10s (type B).
Reversal sends the pair to (6−j,6−i), so keep i+j ≤ 6. This leaves 16
of the 28 pairs. Sorting the three pairs under axis permutations gives
C(18,3) = 816 representatives of 21,952 labelled profiles.

One witness per representative is in a7/profile_masks.txt, in cases()
order, bit 49x+7y+z. The independent checker (0.8 s) tests every triple
in each plane by collinearity, all sizes, asymmetry and the bound of 9
on each central 5×5 square. **None is a legal 75.** Each breaks between
29 and 62 distinct oblique lines.

**Exact counts.** margins.cpp groups legal plane boards by their ordered
row and column sums. Every pair of vectors in {0,1,2}^7 with the indicated
sum occurs.

| Size | Boards | Pairs | Boards per pair | Seconds |
|---|---:|---:|---:|---:|
| 9 | 29,554,396 | 266² | 12–2,650 | 0.381 |
| 10 | 16,533,504 | 161² | 12–3,677 | 0.222 |
| 11 | 4,399,596 | 77² | 35–5,312 | 0.089 |

For fixed labelled sizes along two axes, test_margins.py counts possible
7×7 matrices of line counts along the third. It tries each row and caches
by sorted remaining column sums. AA gives 7,569,651,900, AB 9,324,476,700
and BB 11,454,443,520. These count abstract matrices only.

**Exact reconstruction for specified inputs.** row_lift.cpp takes all
three matrices, generates plane boards with those margins, and removes
boards without matching point masks along shared lines until stable.
It branches on a smallest unresolved plane list and checks obliques at
the leaves. Each of the 816 tested matrix triples forces exactly one
arrangement before checking obliques. This uniqueness is sample-specific.

| Input | Matrix triples | DFS nodes | Before obliques | Legal | Test seconds |
|---|---:|---:|---:|---:|---:|
| n=3, size 16 | 1 | 3 | 2 | 2 | 0.293 |
| n=5, size 40 | 4,873 | 5,019 | 4,946 | 4,898 | 7.078 |
| results/n7.txt | 1 | 1 | 1 | 1 | 0.026 |
| Plane witnesses | 816 | 44,262 | 816 | 0 | 15.217 |

Run from the root with build/a7/slices and build/a7/rectangles available
for the small reference sets.

```sh
mkdir -p build/a7/margins
d=build/a7/margins
for n in 3 5 7; do
  clang++ -std=c++17 -O3 -mcpu=native -DN=$n a7/margins.cpp -o $d/m$n
  clang++ -std=c++17 -O3 -mcpu=native -DN=$n a7/row_lift.cpp -o $d/l$n
  $d/m$n
done
python3 -m a7.profile_check
python3 -m a7.test_margins
```

**Heuristic only.** The longer walk found all 816 plane witnesses in
2,146,930,176 steps (37.85 s, 10 threads). With one restart budget of
1.5 million steps per profile, the 2,121 coordinate-plane lines gave
353/816 successes (997,128,059 steps, 17.29 s). Adding the 244 lines
with absolute primitive step (1,1,1) gave 0/816 at the same budget
(1,224,000,000 steps, 18.91 s). This excludes no profile. Try propagating
those diagonals before fixing all row counts.

```sh
d=build/a7/margins
clang++ -std=c++17 -O3 -mcpu=native -pthread a7/profile_walk.cpp -o $d/walk
python3 -m a7.profile_check prepare
$d/walk $d/lines0 2000000 36 10 < $d/jobs > $d/answers
# Optional regeneration replaces a7/profile_masks.txt
python3 -m a7.profile_check pack
$d/walk $d/lines0 1500000 1 10 < $d/jobs > $d/matched_plain
$d/walk $d/lines1 1500000 1 10 < $d/jobs > $d/probe111_all
```

## Diagonal propagation with two projections

**Scope.** Each test fixes the row and column totals of some parallel
planes. A finished empty tree excludes those exact totals, even if the
remaining planes are unrestricted. No entire plane-size profile has
been excluded by this test. The inputs are drawn from the 816 constructed
witnesses above, one per profile, with no claim of random sampling.

two_views.cpp enumerates each plane by rows. The row and column totals
come from the input point list, whose precise positions are
then forgotten. Each row has at most two points. Its pairs are confined
to that row, and every pair from different rows bans its entire line in
future rows. The search selects the plane with fewest surviving boards.
Each pair of selected planes bans the intersections of their secants
with every open plane. Thus the number of surviving boards bounds the
remaining choices, and zero proves failure. Mode 0 keeps only secants
with a constant coordinate, mode 1 adds the 244 body diagonal lines,
and mode 2 keeps all. A cross-plane triple has three distinct heights
and is detected when its last plane is assigned. Truncating the input
to a slab sets other planes empty, which is sound for exclusion by
restricting any proposed solution to that slab.

    mkdir -p build/a7/views
    for n in 3 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -DN=$n a7/two_views.cpp -o build/a7/views/v$n
    done
    python3 -m a7.test_views
    python3 -m a7.slab_views

**Exact controls.** Mode 2 with no limit compared the actual output
sets to the references. Side 3 gave both 16s from one input in 6 nodes
(0.28 s), side 5 all 4,898 sets of 40 from 4,861 inputs in 3,261,205
nodes (8.16 s), and the projections of results/n7.txt gave only that
74 in 243,579 nodes (0.83 s).

**Pilots.** Eight workers. The 51 inputs are indices 0,16,...,800.
The first three runs have identical budgets. One mode 0 tree and ten
first-four trees finished with solutions to their respective relaxations.
All other finished trees were empty. A cutoff gives no exclusion.
Times include varying CPU contention.

| Planes | Mode | Inputs | Limit each | Finished empty | Cut off | Nodes | Seconds |
|---|---:|---:|---:|---:|---:|---:|---:|
| All | 0 | 51 | 100000 | 0 | 50 | 5,061,439 | 1.01 |
| All | 1 | 51 | 100000 | 5 | 46 | 4,879,459 | 1.16 |
| All | 2 | 51 | 100000 | 14 | 37 | 4,391,769 | 1.60 |
| All | 2 | 816 | 500000 | 493 | 323 | 241,701,971 | 60.89 |
| First 4 | 2 | 51 | 200004 | 2 | 39 | 9,023,134 | 1.03 |
| First 5 | 2 | 51 | 200005 | 12 | 39 | 9,126,890 | 1.88 |
| First 6 | 2 | 51 | 200006 | 17 | 34 | 8,565,828 | 2.89 |
| First 5 | 2 | 51 | 5000000 | 43 | 8 | 75,896,755 | 14.11 |
| Chosen 5 | 2 | 816 | 500005 | 644 | 172 | 160,666,262 | 16.83 |

For the two impossible four-plane inputs, these are the ordered
row/column sums for x = 0 through 3.

    480 (18,536 nodes) 0202222/1022212 2222120/1112222 2221121/2120222 1121222/2221112
    496 (76,491 nodes) 1222102/2012122 2112221/2222210 1211222/1121222 2121122/1211222

slab_views.py minimizes the product of the five individual board counts
over nine consecutive windows (three axes, three starts). Translate the
chosen window to start at zero. This changes which projections are fixed.
The chosen-window test and the full mode-2 test together found a
contradiction on at least one projection choice for 746 distinct witness
indices. This is evidence about how to order searches. There are billions
of choices of even one projection for a single profile.

## Dropping margins from the four-plane examples

Throughout this section the target is 75 and **all 21 coordinate
planes have at most 11 points**. This ceiling matters. The previous
four-plane contradictions needed no assumptions outside their slabs.
Indices below are zero-based in profile_masks.txt.

With only the two vectors of line counts on each of x = 1,2,3 fixed,
free_views.cpp excludes 480 and 496 in 1,356,345 partial nodes and
862,535 completion nodes combined (0.56 s). All other planes are free.
The driver generates boards by two_views.cpp and uses complete() from
central.cpp to try every legal completion under the ceiling, including
different plane sizes. A positive node budget is checked between
completion trees and can overshoot. The two-plane-only timing pilot
(mask 10, limit 2000000) cut off after 4 and 3 partial nodes plus
2,633,734 and 2,163,078 completion nodes respectively in 2.79 s total.

Next keep just one vector at x = 2, trying all 77 possibilities for
the other one. loose_views.py uses a bipartite degree realization only
to pass counts to the driver. Each trial starts afresh from the counts.
All four runs finished with zero solutions.

| Index | Retained at 2 | Partial nodes | Completion nodes | Seconds |
|---|---|---:|---:|---:|
| 480 | y | 38,973,374 | 24,254,724 | 2.85 |
| 480 | z | 44,050,078 | 32,731,125 | 3.63 |
| 496 | y | 83,051,678 | 61,950,563 | 5.56 |
| 496 | z | 31,633,474 | 18,966,516 | 2.01 |

For 623, middle_views.py went through all 77² pairs of middle vectors,
with no solution in 208,587,627 partial and 60,404,800 completion nodes
(8.28 s). Thus only the size 11 is needed at x = 2 in this example.

    d=build/a7/views
    mkdir -p "$d"
    for n in 3 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -DN=$n a7/free_views.cpp -o $d/f$n
        clang++ -O3 -std=c++17 -mcpu=native -pthread -DN=$n a7/bridge.cpp -o $d/b$n
    done
    python3 -m a7.test_free_views
    python3 -m a7.loose_views
    python3 -m a7.middle_views
    python3 -m a7.test_bridge
    clang++ -O3 -std=c++17 -mcpu=native a7/check_bridge.cpp -o $d/check
    python3 -c 'from a7.test_bridge import *; print(data(7,[[(6-x,y,z) for x,y,z in load("results/n7.txt")[1]]]),end="")' > $d/reverse
    $d/check < $d/reverse
    python3 -c 'from a7.test_bridge import *; print(data(7,[s for i,(_,s) in enumerate(read(Path("a7/profile_masks.txt"))) if i in (480,496,623)]),end="")' > $d/examples
    $d/b7 256 8 11 < $d/examples
    $d/b7 1 8 11 < $d/examples
    python3 -m a7.count_free_views

Exact controls for free_views compared coordinates. Side 3 (mask 5)
recovered both 16s in 7+6 nodes (0.30 s). Side 5 (mask 14) recovered
all 4,898 sets of 40 from 2,331 inputs in 8,120,344+5,478,829 nodes
(7.86 s). Side 7 (mask 109, ceiling 13) recovered exactly the known
74 in 289,709+427 nodes (0.14 s).

bridge.cpp loops over all legal boards of the specified two margins
at x = 1 and x = 3, forbids their lattice midpoints and enumerates
every remaining legal size-11 board at x = 2. Each resulting triple
goes to the same completion routine. This covers all cross-plane lines
of the initial triple because the heights are consecutive. Stride 256
is a timing sample only, with 6,314,673, 10,818,284 and 282,369 nodes
in 0.47, 0.57 and 0.02 s. Only stride 1 gives exhaustive results.

check_bridge.cpp uses the reflected 74 as a positive control. It finds
the two actual boards once each in the catalogues, finds their actual
middle board once, then recovers the 74 from those three boards in
33,332 nodes (0.41 s). An earlier stride-512 pilot with only margins
at 1 and 3 and size at 2 on the 74 was interrupted for cost.

The bridge controls compare actual output coordinates. With the heights
shifted to 0,1,2 on side 3 there was one input, two triples and two
nodes giving both 16s in 0.27 s. On side 5 there were 1,897 inputs,
714,470,585 triples and 714,672,157 nodes giving all 4,898 sets of 40
in 168.02 s.

**Exact result.** Under the ceiling, if plane x = 2 has 11 points,
none of these combinations of margins at x = 1 and x = 3 can occur
in a 75. Each string gives counts at successive y or z values.
No point positions or other margins are fixed.

| Index | x = 1 y/z | x = 3 y/z | Outer board counts | Legal triples | Completion nodes | Seconds |
|---|---|---|---:|---:|---:|---:|
| 480 | 2222120/1112222 | 1121222/2221112 | 235 × 988 | 1,635,948,566 | 1,729,279,598 | 164.68 |
| 496 | 2112221/2222210 | 2121122/1211222 | 236 × 2,209 | 2,809,415,478 | 2,891,215,015 | 166.46 |
| 623 | 2122202/0221222 | 2211212/2222201 | 87 × 327 | 60,207,510 | 60,404,800 | 2.83 |

All three stride-1 runs returned zero. For 623 the completion node
count also agrees with the separate 77² searches above.

**Counting the scope.** Consider only abstract pairs of 7×7 matrices of
line totals along z and y respectively. Entries are 0 through 2, both
matrices have the same x row sums, and all row and column sums are at
most 11. Condition on x = 1,2,3 having 11 each and total size 75.
There are four ways to place the remaining 9 or six ways to place two
10s. For each choice, the two matrices can be counted independently.
count_free_views.py fills rows, caching by sorted remaining column
capacities. This preserves the number of labelled continuations by
permuting the columns. It cross-checks the unrestricted denominator
against the counts in test_margins.py. The word unrestricted here
still assumes the stated three sizes and the ceiling.

Reflections of y and z and exchanging those axes give 24 distinct
ordered margin patterns across the three examples. These are disjoint
because the two outer margins are fixed. Together they exclude
1,051,035,968,485,011,408 of 808,744,496,836,461,064,034,400 pairs
in this conditional space, about 1.30 per million.

This counts abstract projection pairs only. Many of them could already
be impossible for unrelated reasons. No fraction of actual solutions
or running time follows from the fraction of projection pairs.

## Shared empty lines

See [CLAUDE_NEXT.md](CLAUDE_NEXT.md) for executable follow-up tasks.
Assume a 75 with all coordinate planes of size at most 11. Study the
central stack x=2,3,4 with 11 on each plane. If both outside boards
omit the same row y=u and column z=v, each of those transverse planes
has two empty x rows. Its size lies between 9 and 10, so each remaining
x row is occupied and at least four of the five are doubles. This is
a new case suggested by the earlier empty lines. The three earlier
examples need not share their empty lines.

voids.cpp enumerates every outer 11-board outside the two stripes.
The other five doubled rows and five doubled columns on each board
can lie anywhere among its six occupied rows and columns. The operator
exchanging x=2 and x=4 is reflection in x=3. When u=v simultaneous
transposition of both boards is also available. Use the least ordered
pair in each orbit. For b boards and t symmetric boards the expected
pair counts are b(b+1)/2 for u≠v and (b²+2b+t²)/4 for u=v, by counting
fixed points of the identity, exchange, transpose and their product.
No symmetry of a solution is assumed.

For each pair early_rows.cpp mode 2 checks partial boards with one
row left. Its domains overestimate what remains after completing that
row. Every legal triple surviving the capacity tests goes to complete()
in central.cpp. The cap of 11 applies in all directions. Only stride 1
gives an exhaustive result. Use the following commands from the root.

    d=build/a7/voids
    mkdir -p "$d"
    for n in 3 5 7; do
        clang++ -std=c++17 -O3 -mcpu=native -pthread -DN=$n a7/voids.cpp -o $d/new$n && mv $d/new$n $d/v$n
    done
    python3 -m a7.test_voids
    $d/v7 1 1 1 8 11
    $d/v7 0 1 1 8 11
    $d/v7 0 0 1 8 11
    python3 -m a7.audit_voids
    python3 -m a7.count_voids

The independent audit uses ordinary Python row subsets and collinearity
tests to generate boards. Omitting a row and column in an 11 forces the
other six rows to have five doubles and one single, likewise columns.
The audit groups unordered pairs first, then counts pairs invariant
under transpose for u=v. It matched all three board and orbit counts
in 65,912, 47,087 and 52,907 row nodes respectively (0.12, 0.08 and
0.10 s). It does not replay the middle or completion search.

The controls fix the actual two outer boards and only the middle size
and compare all output coordinates. They exercise the middle search
and completion, bypassing the missing-stripe catalogue and quotient.
The final comparison recovered both 16s from 2 inputs (8 middle nodes,
2 completion nodes, 0.006 s), all 4,898 sets of 40 from 2,586 inputs
(1,257,944 and 122,234 nodes, 0.42 s), and the known 74 from one
input (254 and 34,407 nodes, 0.04 s). The side-seven control uses
ceiling 13. An interrupted binary replacement run was discarded.

**Timing samples only.** The optional fifth argument is the middle
size, default 11. The stride-4093 pilots used four workers under load.
Do fresh pilots before extrapolating. The first 11 pilots used eight.

| u,v | Middle | Stride | Sampled | Middle DFS | Passed | Completion nodes | Seconds |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1,1 | 11 | 251 | 12,096 | 18,026,392 | 1 | 11 | 0.106 |
| 0,1 | 11 | 509 | 14,527 | 44,244,311 | 0 | 0 | 0.148 |
| 0,0 | 11 | 509 | 15,700 | 124,718,511 | 0 | 0 | 0.422 |
| 1,1 | 10 | 4093 | 743 | 4,032,471 | 0 | 0 | 0.145 |
| 0,1 | 10 | 4093 | 1,798 | 21,550,961 | 0 | 0 | 0.261 |
| 0,0 | 10 | 4093 | 1,944 | 55,555,623 | 0 | 0 | 0.638 |
| 1,1 | 9 | 4093 | 743 | 10,219,341 | 7 | 28 | 0.310 |
| 0,1 | 9 | 4093 | 1,798 | 51,299,667 | 0 | 0 | 0.685 |
| 0,0 | 9 | 4093 | 1,944 | 123,257,521 | 0 | 0 | 1.468 |

**Logged reruns of the middle-11 cases (exhaustive).** The earlier middle-11
runs had no saved output, so Claude reran all three from a fresh build
after `python3 -m a7.test_voids` passed (8/2/2, 1,257,944/122,234/4,898 and
254/34,407/1 nodes and sets). Each exited 0 with DONE, the expected pair
count and zero hits. Logs: build/a7/voids/m11-{11,01,00}.log.

| u,v | Boards | Pairs | Middle DFS | Passed | Completion nodes | Hits | Seconds |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1,1 | 3,466 | 3,005,218 | 4,360,885,464 | 35 | 3,599 | 0 | 18.6 |
| 0,1 | 3,838 | 7,367,041 | 21,977,356,205 | 0 | 0 | 0 | 79.5 |
| 0,0 | 5,664 | 8,023,380 | 64,324,084,954 | 0 | 0 | 0 | 225.9 |

**Line capacity check (optional, `LINES=k`).** `early::Search::lines` runs
with k middle rows left, before mode 2. It takes the domains used by
check(): base minus the losses of the partial middle board, and m | free
on x = 3. It caps each transverse y plane j by
min(K, Σₓ min(2, |avail[x] ∩ row j|), Σ_z min(2, #x with (j,z) available)).
Both sums count lines with at most two points each. A plane's points lie
on its seven x-parallel lines and on its seven in-plane lines, so each sum
bounds the plane. The caps must sum to the goal; repeat for z planes with
columns. It needs no special-hole reasoning. It applies to any goal and
ceiling, and it subsumes the special-row condition in CLAUDE_NEXT step 2
(the row through the hole automatically gets two empty lines). Default
k = 0 leaves the original code path unchanged. `KEEP=1` prints each
surviving middle triple as three masks. Build the variant from the same
sources as `l3`, `l5`, `l7`. Backups of the sources before this change are
build/a7/voids/{early_rows,voids}.before-lines.cpp.

Validation: the test_voids controls (both 16s, all 4,898 sets of 40, the
known 74) pass with k = 1, 2, 3 and 4. With k = 2 the side-five middle DFS
nodes drop from 1,257,944 to 1,015,144. At side seven, (1,1) with stride 257
gives sorted KEEP lists identical to the original path (k unset).

| Middle | Path | Middle DFS | Passed | Completion nodes | Line cuts | Seconds |
|---:|---|---:|---:|---:|---:|---:|
| 10 | original | 68,317,550 | 9 | 241 | – | 0.576 |
| 10 | k = 3 | 20,563,771 | 9 | 241 | 2,851,978 | 0.319 |
| 10 | k = 2 | 24,900,081 | 9 | 241 | 14,260,798 | 0.251 |
| 9 | original | 171,375,675 | 160 | 2,756 | – | 1.971 |
| 9 | k = 3 | 57,697,664 | 160 | 2,756 | 3,535,448 | 1.200 |
| 9 | k = 2 | 51,511,947 | 160 | 2,756 | 26,195,711 | 0.888 |

**(1,1) closed for every middle size (exhaustive).** With the ceiling 11 the
centre plane has 9, 10 or 11 points (75 − 6×11 = 9). Runs used `LINES=2
build/a7/voids/l7 1 1 1 8 m`, logs build/a7/voids/m{10,9}-11.log; both exited 0.

| Middle | Pairs | Middle DFS | Line cuts | Passed | Completion nodes | Hits | Seconds |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 10 | 3,005,218 | 6,355,441,649 | 3,668,976,371 | 3,259 | 219,963 | 0 | 60.2 |
| 9 | 3,005,218 | 13,122,849,121 | 6,745,447,129 | 51,112 | 848,759 | 0 | 244.2 |

Result: no legal 75 with every coordinate plane at most 11 has two planes two
steps apart, on either side of a central plane, that both omit the same row
and the same column, each at distance one from the boundary. The same holds
under all cube symmetries.

Same runs for the other boundary holes (logs build/a7/voids/m{10,9}-{01,00}.log):

| u,v | Middle | Pairs | Middle DFS | Line cuts | Passed | Completion nodes | Hits | Seconds |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 0,1 | 10 | 7,367,041 | 21,667,064,273 | 15,966,691,819 | 62 | 1,605 | 0 | 113.9 |
| 0,1 | 9 | 7,367,041 | 40,468,134,744 | 27,219,856,221 | 2,151 | 23,708 | 0 | 361.3 |
| 0,0 | 10 | 8,023,380 | 55,467,318,337 | 43,067,068,532 | 13 | 80 | 0 | 229.4 |
| 0,0 | 9 | 8,023,380 | 89,816,960,491 | 69,118,372,165 | 209 | 1,261 | 0 | 3,771 CPU s (paused run) |

All three boundary holes are closed for every middle size, so the case in
CLAUDE_NEXT step 3 is closed. The (0,0) middle-9 run was paused with SIGSTOP
and resumed. It exited 0 with DONE. Its printed 3034 s includes the pause.
/usr/bin/time reported 205 s real and 3,771 s user. The real figure matches
neither, so only the user time is recorded.

**Result (exhaustive, no symmetry assumed).** Suppose a legal 75 has every
coordinate plane at most 11. Suppose also that two planes two steps apart,
on either side of a central plane, both omit the same row and the same
column, each within one step of the transverse boundary. No such 75 exists.
Cube symmetries carry this to every equivalent position.
This does not settle 75.

Step 4 prep (not yet timed): `DEPTH=k` moves the exact mode-2 check to k
rows left (default 1). The controls pass with DEPTH=2 and DEPTH=3 with
LINES=3 (binaries build/a7/voids/d3, d5, d7). Time it against DEPTH=1 on
identical strides before using it. The deficit bookkeeping in step 4 is
already implied by the line check, since caps summing to 75 under the
ceiling 11 force the deficit pattern.

## Cost map by the largest plane (estimates only)

`maxplane.cpp` splits every legal set by its largest coordinate plane M over
all three axes. Rotate a largest plane A into x, reflect so its height a is
at most 3, and normalize A under the eight square symmetries. B is a fullest
remaining x plane, earliest height on ties, so |B| ≥ ⌈(75 − M)/6⌉. Other x
planes are capped by |B| (|B| − 1 before B), and every plane is capped by M.
Then complete with the central.cpp tests (per-plane caps). No symmetry is
assumed. `exhaust` is a complete search. `estimate` is Knuth's random-probe
estimate of the same tree (nodes, and CPU seconds from timing each probed node).

    mkdir -p build/a7/mp
    for n in 3 5 7; do clang++ -std=c++17 -O3 -mcpu=native -pthread -DN=$n a7/maxplane.cpp -o build/a7/mp/m$n; done
    build/a7/mp/m5 exhaust 41 M a 8          # M = 9, 10; a = 0, 1, 2
    build/a7/mp/m5 exhaust 40 M a 8          # M = 8, 9, 10; a = 0, 1, 2
    build/a7/mp/m7 estimate 75 M a 4000 7 10

Validation at side five: 41 gives zero hits in all six (M, a) cases (3.6 s
total). The 40 runs over all nine cases print 267 distinct sets whose orbits
under the 48 cube symmetries are exactly the 4,898 known sets. The estimator
on (41, M=9, a=0) gave 1.45e8 and 1.54e8 nodes with 20,000 probes against the
exact 146,081,626. On (40, 9, 1) it gave 2.93e8 against 295,491,616. Its CPU
seconds were about 1.4 times the measured total (21–23 against about 15).

Side seven, goal 75, 4,000 probes each, CPU seconds (sampling only, wide spread):

| M | a = 0 | a = 1 | a = 2 | a = 3 |
|---:|---:|---:|---:|---:|
| 14 (22 roots) | 4.3e12 | 3.0e11 | 2.1e9 | 9.9e10 |
| 13 (1,954 roots) | 7.1e14 | 4.6e13 | 2.9e11 | 1.3e13 |
| 12 (59,287 roots) | 5.0e15 | 3.2e14 | 1.1e13 | 1.0e15 |

That is about 1.5e5 CPU-years for M = 14, 2.5e7 for M = 13 and 2e8 for M = 12.
Almost every probe dies at depth 3 or 4: the cost is the number of third
boards after one pair, times one test each. Height 2 for the largest plane
is consistently about 100 times cheaper than heights 0 and 3. Even the cheapest
case needs a reduction of at least 10³–10⁵ in the third-board step before an
exhaustive run is realistic. M ≤ 11 was not estimated here; see the
ceiling-11 notes.

### Pruning partial boards in maxplane (`PRUNE=D`)

With D rows of the next board left, `partial()` tests the partial board m
(free = cells allowed in its unfilled rows). Every open parallel plane loses
each cell on a secant through a point of m and a fixed point. Its row and
column bound, capped by its per-plane cap, plus the fixed points and the
target size v must reach 75. Each transverse plane is capped by
min(M, its x-line bound, its in-plane line bound), and the caps must reach 75.
These are upper bounds only. The default PRUNE=0 is the original enumeration.
The source before this change is build/a7/mp/maxplane.before-prune.cpp.

Side five, all six (M, a) cases of 41 (zero hits each time), totals:

| PRUNE | Nodes | Seconds |
|---:|---:|---:|
| 0 | 234,329,866 | 3.76 |
| 1 | 8,764,819 | 1.51 |
| 2 | 44,505,579 | 1.46 |
| 3 | 134,104,167 | 2.51 |

For every depth 1–3 the nine 40 runs again give 267 sets whose orbits are
exactly the 4,898 known sets.

Side seven estimates (2,000 probes, CPU seconds, sampling only):

| M, a | PRUNE 0 | 1 | 2 | 3 |
|---|---:|---:|---:|---:|
| 14, 2 | 3.4e9 | 5.7e8 | 4.3e8 | 2.2e9 |
| 14, 3 | 1.4e11 | 3.1e9 | 3.0e9 | 2.5e10 |
| 13, 2 | 3.7e11 | 3.6e10 | 3.9e10 | 3.6e10 |

A gain of 8–45 times. The cheapest piece (M = 14, a = 2) is still about
4e8 CPU seconds, roughly 14 CPU-years before the 1.4 calibration. Not yet runnable.

### Where the maxplane time goes, and the exact partial check (`EXACT=1`)

The estimator now also splits CPU seconds by depth and counts which test
rejects a node with three fixed planes. On (M = 14, a = 2, PRUNE = 1) almost
all time is spent on third boards C: 1,977 of 2,000 probes end with three
planes fixed. The rejections there were parallel 1,858, rows 66, columns 18,
pass 38. So the exact capacity of the other x planes is what kills (A, B, C).
`EXACT=1` adds that exact capacity (capacity() on each open plane's remaining
cells, an upper bound) to the partial check.

Side five with EXACT=1 PRUNE=1: 41 again gives zero hits (5,176,569 nodes, 1.49 s
over the six cases). The 40 runs give 269 SET lines with 267 distinct sets,
because sets with tied largest planes appear in two cases. Their orbits are
exactly the 4,898 known sets.

Side seven estimates with EXACT=1 PRUNE=1 (2,000 probes, CPU seconds):

| M, a | Before pruning | PRUNE 1 | EXACT, PRUNE 1 |
|---|---:|---:|---:|
| 14, 0 | 4.3e12 | – | 8.7e10 |
| 14, 1 | 3.0e11 | – | 1.6e10 |
| 14, 2 | 3.4e9 | 5.7e8 | 3.6e8 |
| 14, 3 | 1.4e11 | 3.1e9 | 1.8e9 |

PRUNE 2–4 with EXACT were no better at (14, 2): 4.7e8, 9.0e8, 5.1e8.
The whole M = 14 case drops from about 150,000 to about 3,300 CPU-years.
The cheapest piece is about 11 CPU-years. The remaining cost is the
number of (A, B) pairs (22 × 29.3M per height) times third-board work.
Changing the order of later planes no longer helps much. Next, the second
plane itself needs pruning, or a stronger reason to choose it.

### Perpendicular second plane (negative, estimates only)

`perpplane.cpp` keeps the largest plane A, but takes as second plane P a fullest
y plane, earliest index on ties. P has at least ⌈75/7⌉ = 11 points and must
agree with A on their common line. Its points fix row j in every other x plane.
x and z planes are capped by M, y planes by |P| (|P| − 1 before P). The other x
planes are filled around their fixed row with the central.cpp tests. Same
`exhaust` and `estimate` interface as maxplane.

    for n in 3 5 7; do clang++ -std=c++17 -O3 -mcpu=native -pthread -DN=$n a7/perpplane.cpp -o build/a7/mp/q$n; done

Side five: 41 gives zero hits in all six cases (106,969,077 nodes, 4.16 s).
The 40 runs give 269 lines and 267 distinct sets, whose orbits are exactly the
4,898 known sets (36.8 s). `maxplane perp` counts the second-plane candidates:
about 1.0–1.2 million per root, against 29.3 million under the parallel rule
(M = 14, a = 0, 2, 3; M = 13, a = 2: 1.16 million against 24.9 million).

Side seven, M = 14, 2,000 probes, no partial pruning: a = 2 gives 1.3e11 CPU
seconds and a = 3 gives 1.1e11. Compare 3.4e9 and 1.4e11 for maxplane without
pruning. Losing the caps from the second largest parallel plane costs more
than the 25-fold narrower second level saves; time piles up at depth 4.
Not pursued. The parallel rule with EXACT=1 PRUNE=1 stays the best order.

### Stack perpendicular to the largest plane (`perpplane s…`, best so far)

Rotate a largest plane F (size M) to the y plane J ≤ 3 and normalize it under
the eight symmetries of its square. Then stack along x. B is a fullest x
plane, earliest on ties, so |B| ≥ ⌈75/7⌉ = 11. It must contain exactly F's
points on their common line. The other x planes are capped by |B| (|B| − 1
before B), and every plane by M. Each open x plane already holds its points
from F in row J and nothing else there. So secants through B and F block cells
in every other x plane at once, and the parallel caps from B remain. With
M = 14 every x plane meets F in two points. `PRUNE=D` checks a partial
board with D rows left: every other open x plane loses the cells on secants
through a new point and a fixed point of a third plane. Their exact largest
boards (containing their fixed points, capped) must still reach 75.
Sources before these changes: build/a7/mp/perpplane.before-{stack,prune}.cpp.

    build/a7/mp/q5 sexhaust 41 M J 8      # M = 9, 10; J = 0, 1, 2
    PRUNE=1 build/a7/mp/q7 sestimate 75 M J 2000 7 10

Side five: 41 gives zero hits in all six cases (56,978,427 nodes, 2.13 s
unpruned). With PRUNE 1, 2, 3: 10,274,821, 23,344,329 and 41,250,722 nodes;
1.64, 1.69 and 2.02 s. The 40 runs, unpruned (12.5 s) and with PRUNE=1, give
269 lines and 267 distinct sets, whose orbits are exactly the 4,898 known sets.

Side seven, 2,000 probes, CPU seconds (sampling only). J is F's height:

| M, J | Stack | Stack, PRUNE 1 | Stack, PRUNE 2 | Best earlier (maxplane EXACT) |
|---|---:|---:|---:|---:|
| 14, 0 | 1.6e11 | 3.8e9 | 5.6e9 | 8.7e10 |
| 14, 1 | 2.4e10 | 8.6e9 | 5.7e10 | 1.6e10 |
| 14, 2 | 1.9e9 | 2.1e8 | 3.9e8 | 3.6e8 |
| 14, 3 | 3.3e8 | 1.4e8 | 9.3e7 | 1.8e9 |
| 13, 0 | – | 2.8e11 | – | 7.1e14 (unpruned) |
| 13, 1 | – | 1.9e12 | – | 4.6e13 (unpruned) |
| 13, 2 | – | 4.2e10 | – | 2.9e11 (unpruned) |
| 13, 3 | – | 1.1e10 | – | 1.3e13 (unpruned) |

M = 14 in total is about 1.3e10 CPU seconds (about 400 CPU-years, from 3,300).
M = 13 is about 2.2e12 (about 70,000 CPU-years, from about 25 million).
J = 0 and 1 dominate now.

Follow-ups on stack mode (estimates only, M = 14):

* `TLINES=1` adds the transverse line caps of voids (y planes capped by ycap,
  z planes by M) to the partial check. Side five still passes (41: zero hits,
  9,903,275 nodes with PRUNE 1; 40: the 4,898 sets). At side seven the node
  estimates are identical to PRUNE 1 alone (3.64e14, 9.81e14, 1.21e13, 8.27e12
  at J = 0, 1, 2, 3). The exact parallel capacities already imply it. Off by default.
* With PRUNE 1 at J = 0 (4,000 probes), nodes whose test runs with two complete
  x planes: parallel failure 565, z planes 13, pass 1,466, and 1,011 of those
  passes have no admissible next board. Time is spent at the following level.
* `PRUNE2=k` sets the partial-check depth for the fourth board only:
  k = 1, 2, 3 gave 3.3e9, 3.9e9 and 5.8e9 CPU seconds at J = 0. No gain.

### Layers behind a full face (exact, negative)

`face.cpp` takes each of the 22 canonical 14-point boards F on the face y = 0.
Layers Y1, Y2 at y = 1, 2 interact with F only through r = 2q − p (p in F,
q in Y1, r in Y2). Two points in one layer keep the line in that layer. It
finds the largest |Y1| + |Y2| exactly, best first over |Y1| from 14 down, with
capacity() on the cells left in Y2.

    for n in 5 7; do clang++ -std=c++17 -O3 -mcpu=native -pthread -DN=$n a7/face.cpp -o build/a7/mp/face$n; done
    build/a7/mp/face7 10        # 7.2 s

Result: the maximum is 26–28 depending on F. Two faces allow 28 (14 + 14), six
allow 27 and the rest 26. g(14) ranges over 11–14 and g(13) over 13–14. At side
five every full face allows 18 of 20. A full face barely constrains the next
two layers, so caps per pair of layers cannot drive the face case. Not pursued.

## Vertical-plane LP (exact, negative)

Every line not parallel to z lies in a vertical plane ax + by = c, whose
legal sets are those of a k × n grid. The LP gives each vertical plane with
≥ 3 base points a distribution over its legal boards, and requires the
planes through each z-line to induce the same distribution of patterns on
it (subsets of size ≤ 2). Whole-integer solutions are exactly the legal
sets. It was solved by column generation in HiGHS, pricing by a scan over
all legal boards.

| n | planes | legal boards (k = 3, 4, 5) | LP bound | a(n) |
|---|---:|---|---:|---:|
| 3 | 8 | 230 | 16 | 16 |
| 4 | 14 | 885, 4,812 | 32 (every cell ½) | 28 |
| 5 | 32 | 2,689, 20,149, 109,536 | 48 (84 s) | 40 |

It misses the gate of 41 at n = 5, and at n = 4 it reaches the trivial
2n². Adding the planes that stand on the x- and y-axes cannot help at
n = 4: each family accepts the all-½ solution, and the families meet only
in cell averages. Planes that share one line carry only pairwise
information, the same thing that left the two- and three-slice bounds
loose. Scripts: build/a7/vplane/common.py and vlp.py (scratch venv with
highspy, `vlp.py n`).

## Colour-by-colour order (estimates, negative)

Every line alternates between two parity colours, so constraints between
colours are pairwise. [colours.cpp](colours.cpp) is a cell-by-cell search
(include or exclude) with secant blocking and the best axis-line bound over
the three directions. Only the cell order changes: the 8 colour classes in
turn (`c`), or planes z-major (`p`).

* Controls: both orders give 2 sets of 16 and none of 17 at n = 3, and 14
  of 28 and none of 29 at n = 4. Knuth estimates at n = 4 match the exact
  node counts within 3% (1.35M against 1.38M, 1.29M against 1.31M).
* Estimates with 300,000 probes (seed 7):

| | colour order | plane order |
|---|---:|---:|
| n = 5, target 41 | 2.1·10¹² ± 0.5·10¹² nodes | 2.2·10¹² ± 0.1·10¹² |
| n = 7, target 75 | 2.7·10²⁵ ± 2.1·10²⁵ | 4.6·10²⁵ ± 1.9·10²⁵ |

The orders agree within error. Smaller samples (20,000 probes) had
suggested a 2–6× edge for colours, which came from the heavy tail. Without
board catalogues, a search one cell at a time is about 10⁶× slower than
rectangles.cpp at n = 5 (days against 0.5 s). The exhaustive n = 5 runs were
stopped after 10 minutes. Build: `clang++ -std=c++17 -O3 -DN=7 a7/colours.cpp
-o build/a7/colours/c7`, then `c7 c estimate 75 300000 7`.

## Proven facts inside the stack search (estimates, negative)

`perpplane.cpp` now has two options, both off by default:
* `CENTRAL=k`: in each direction the central plane must hold at least the
  goal minus the capacities of the other six planes (and at least its fixed
  points). The search prunes if these three lower bounds sum to more than k.
  Use k = 38 at side seven (section "Central planes").
* `FULL3=1`: when F (a full y plane) and B (the largest x plane) are both
  full, every z plane is capped at 13.

Side-five controls (sexhaust 40, M = 8, 9, 10, J = 0, 1, 2): the baseline
gives 269 lines, the same as before the change (identical sorted output to
the old source at M = 9, 10). CENTRAL=20 keeps exactly the 148 lines whose
central sum is ≤ 20. FULL3=1 keeps exactly the 257 without full x, y and z
planes. Both together keep exactly the expected 136. With both options, 41
gives zero hits in all six cases.

Side seven, `PRUNE=1 CENTRAL=38 FULL3=1 r7 sestimate 75 M J 2000 7 10`:
central cuts 0 in all eight cases (M = 13, 14; J = 0–3), and the node
estimates equal the baseline (3.64e14, 9.81e14, 1.21e13, 8.27e12 for
M = 14). The six non-central planes in each direction always have capacity
well above 75 at the levels the search reaches, so neither the central plane
nor a z cap of 13 is ever forced. Both facts bind only near complete sets.
Log: build/a7/mp/val/est7.log. Source before: build/a7/mp/perpplane.before-central.cpp.

## Which line families carry the obstruction (sampling, plus constructions)

[line_families.py](line_families.py) runs ls.c with no symmetry on chosen
direction classes (sorted absolute primitive steps), 10 seeds each.
Dropping lines gives a relaxation, so a set found above the record is a
real construction showing the dropped class is needed. Failing to find
one is only sampling.

    python3 -m a7.line_families 5 10 10 drop
    python3 -m a7.line_families 7 60 10 drop
    python3 -m a7.line_families 7 120 10 keep 001 011 012 013 023 111 112

Side five (all lines: 40). Dropping (0,0,1), (0,1,1), (0,1,2) or (1,1,1)
gives 56, 48, 42 and 42. Dropping (1,1,2) or (1,2,2) gives 40. Keeping
only (0,0,1), (0,1,1), (0,1,2), (1,1,1) still gave 40. Dropping (1,1,1)
or (0,1,2) from that set gives 42.

Side seven (all lines: 73 and 74 in two runs; the 74 is the first found
without imposed symmetry):

| dropped class | lines | best |
|---|---:|---:|
| (0,0,1) | 147 | 104 |
| (0,1,1) | 378 | 92 |
| (0,1,2) | 924 | 80 |
| (1,1,1) | 244 | 78 |
| (1,1,2) | 708 | 75 |
| (0,1,3), (0,2,3), (1,1,3), (1,2,2), (1,2,3) | | 74 |
| (1,3,3), (2,2,3), (2,3,3) | | 73 |

Kept sets: all in-plane classes plus (1,1,1) give 76. (0,0,1), (0,1,1),
(0,1,2), (1,1,1), (1,1,2) give 78: (0,1,3) and (0,2,3) back each other
up. All in-plane classes plus (1,1,1) and (1,1,2) give 75, breaking two
(1,2,2), two (1,2,3) and one (2,3,3) line. Adding (1,2,2) gave 74 (8
classes), breaking two (1,2,3) lines.

So the obstruction is spread over at least 8 of the 13 classes: every
in-plane class plus (1,1,1), (1,1,2) and (1,2,2). Only the five classes
with a 3 outside the plane look idle. Their lines have exactly 3 points,
spaced 3 apart (coordinates 0, 3, 6 in the long direction). Concentrating
the obstruction in a few line families is not possible.

## Pair moments plus plane distributions (exact small cases, negative)

[lasserre_planes.py](lasserre_planes.py) (scratch venv with cvxpy and Clarabel):
* Pair moments: Lasserre level 2, M = [[1, x], [x, Y]] PSD.
* 0 ≤ Y_pq ≤ x_p and x_p + x_q − Y_pq ≤ 1.
* Every line not inside a coordinate plane: sum ≤ 2, also multiplied by
  x_p and by 1 − x_p.
* Every coordinate plane: a distribution over its legal boards whose cell
  and pair marginals equal x and Y. Boards are added by column generation,
  with all boards listed under `--full` and seeds from known sets under
  `--seed FILE`.

| n | pair model alone (`--noplanes`) | with plane distributions | a(n) |
|---|---:|---:|---:|
| 3 | 16.62 | 16.00 (full and column generation agree) | 16 |
| 4 | 30.51 | 29.11 (full and column generation agree, 62 s) | 28 |
| 5 | 48.60 | not finished | 40 |

Planes close 1.4 of the 2.5 gap at n = 4 and cannot prove a(4) = 28. At
n = 5 they would have to close 7.6 of an 8.6 gap to pass the gate of 41,
so the run was stopped. Without seeds, column generation from the empty
board stays at 0 for at least 6 rounds at n = 5, because boards of
different planes must agree on shared lines.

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

### Exact results for shared empty lines
Middle 11, stride 1, eight threads, zero hits for each completed search.
* (1,1) 3,466 boards, 3,005,218 pairs, 4,360,885,464 middle nodes, 35 passed, 3,599 completion nodes, 17.951 s.
* (0,1) 3,838 boards, 7,367,041 pairs, 21,977,356,205 middle nodes, none passed, 0 completion nodes, 82.587 s.

## Spending the stack deficit across several planes

### Method and exact checks

[budget.cpp](budget.cpp) reuses perpplane.cpp as a library. Only a guard
around the old main changed there. Keep F, its height J, the perpendicular
maximum B at x=b with v points, the tie caps, test() and PRUNE=1. The
change is the partition of completions after F and B. It generalizes the
adaptive cap branch of the old involution search to arbitrary stacks with
a fixed row in every plane. No symmetry of the set is assumed.

Let c[i] be the tested capacities, with actual sizes on closed planes.
Every completion spends exactly sum(c) − goal units of deficit. Pick
an open height i. Emit all legal boards of size c[i] passing the usual
partial test there. Store the current caps with these children. On the
residual branch lower c[i] by one and choose again, possibly a different
height. Stop on negative slack or after trying the fixed row alone at
its size. Every completion takes the first size it meets, and skipping
every size is impossible. Previously skipped sizes stay excluded in
descendants. This last condition avoids duplicate paths. The heuristic
chooses the minimum of C(free cells, cap − fixed count) times the fraction
of legal boards at that size. At side seven below size 9 the fraction
is approximated by 0.985 raised to C(size,3). No score is used to prune.

Commands from the repository root, with optional environment switches
CENTRAL, FULL3, TLINES, TRACE_SET and PRUNE2 unset. Logs below are local
in build/a7/budget. Four arguments after the executable are not supported.
Three arguments mean exhaustive, so use five for every side-seven pilot.

    d=build/a7/budget
    mkdir -p $d
    for n in 3 4 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -pthread -DN=$n a7/budget.cpp -o $d/b$n
    done
    python3 -m a7.test_budget > $d/final.log
    clang++ -O3 -std=c++17 -mcpu=native -pthread -DN=5 a7/perpplane.cpp -o $d/base5
    export PRUNE=1
    for M in 9 10; do for j in 0 1 2; do
        $d/base5 sexhaust 41 $M $j 8
        $d/b5 41 $M $j
    done; done > $d/compare5

Exact counts after expanding cube images, with raw DFS nodes before
expansion. The 40s also matched the actual coordinate sets generated by
rectangles.cpp mode 2, which independently rejected 41.

| n | Size | Nodes | Sets |
|---|---:|---:|---:|
| 3 | 16 | 8 | 2 |
| 3 | 17 | 3 | 0 |
| 4 | 28 | 2,046 | 14 |
| 4 | 29 | 67 | 0 |
| 5 | 40 | 55,848,467 | 4,898 |
| 5 | 41 | 2,195,834 | 0 |

In compare5, baseline and adaptive sums for 41 were 10,274,821 vs
2,195,834 nodes (4.68× fewer). The six reported timers summed to
1.94 vs 0.391 s. The adaptive timer omits setup and score calibration,
so prefer nodes for an exact comparison. The known 74 positive control
followed its normalized F (size 13, J=3) and B through all six choices.
There was exactly one matching child at each step among 93,704, 159,
13, 1, 1 and 1 children. No sibling search was needed.

### Paired estimates only

Each stratum is one size v and height b of B. Count all matching
canonical F and B pairs exactly by the mask on the shared row. Sample
uniformly within that list with replacement. Compare both algorithms
on the same starting pair, alternating which runs first. For each
algorithm descend through one uniformly sampled child at each level,
weighting later nodes and branch times by the product of the preceding
child counts. Multiply each stratum mean by its pair count and sum.
Timings measure branch generation by steady clock on eight workers,
omitting setup, descent and deallocation. They are noisy proxies for
CPU work. The probes are not full solves. PRUNE=1 applies to the
baseline. The adaptive version always uses the one-row partial check.

    d=build/a7/budget
    export PRUNE=1
    for j in 0 1; do $d/b7 75 14 $j 4 7 > $d/test$j; done
    for j in 0 1; do $d/b7 75 14 $j 8 19 > $d/second$j; done
    for j in 0 1; do $d/b7 75 13 $j 4 31 > $d/c13-$j; done
    $d/b5 41 9 0 256 7 > $d/cal5
    $d/b5 41 9 0 4096 19 > $d/check5
    for f in test0 test1 second0 second1 c13-0 c13-1 check5; do
        python3 -m a7.budget_report $d/$f
    done > $d/report.log

At n=5, M=9, J=0 the longer calibration gave 5.372M vs 0.988M estimated
nodes in 20,480 probes (0.19 s), against 5.301M vs 0.974M exact. The
1,280-probe pilot gave 5.914M vs 0.906M (0.01 s). The side-seven rows
below list baseline then adaptive. Last column is actual pilot wall
time from the driver. Some timings overlapped compilation or controls.

| M,J | Seed | Probes | Estimated nodes | Estimated branch seconds | Strata ≥3× faster | Wall s |
|---|---:|---:|---|---|---:|---:|
| 14,0 | 7 | 96 | 7.13e14 / 3.45e13 | 4.82e9 / 5.87e8 | 19/24 | 19.80 |
| 14,1 | 7 | 96 | 1.91e15 / 8.35e12 | 3.00e10 / 7.30e7 | 22/24 | 25.82 |
| 14,0 | 19 | 192 | 3.65e14 / 1.49e13 | 4.42e9 / 1.07e8 | 23/24 | 28.74 |
| 14,1 | 19 | 192 | 2.48e15 / 4.25e13 | 3.61e10 / 2.50e8 | 21/24 | 41.97 |
| 13,0 | 31 | 68 | 2.03e16 / 3.53e14 | 1.42e11 / 2.23e9 | 15/17 | 13.41 |
| 13,1 | 31 | 68 | 1.39e17 / 1.51e15 | 1.58e12 / 1.72e10 | 16/17 | 27.75 |

The preselected 3× screening gate passed for both costly heights at
M=14 on both seeds. M=13 has only one seed. A single path contributed
91% of the adaptive estimate at (14,0) seed 7. Do not convert these
ratios to a revised proof cost. For concentration, the four baseline
M=14 samples put 92–99% of work on v in {12,13}, b in {0,1,6}. This
group was identified after seeing the data. The same group accounted
for only 52–96% after the change. No reliable 90% shortcut established.

Next pilot: get a lower-variance estimate by splitting heavy children
into several paths, sampling separately by the chosen next height and
size. Require agreement across seeds and no path over 5% before pricing
a long run. Also measure M=12 before extrapolating. An untested alternative
is to cache failure certificates for the sum of open capacities with F
fixed. Delete bans one at a time while the sum still fails. Reuse only
when fixed rows match, new caps are no larger and every retained ban
still holds. Require at least half the costly capacity checks skipped on
fresh branches plus a wall-time win. This targets late global failures,
where the old no-middle-board cache could not apply.

### Can small exchanges force a full plane? Exact control, negative

test_budget.py takes every optimal set as a vertex. Edge cost is half
the size of the symmetric difference, the number of points replaced.
At radius two, side five has 44,628 edges and 482 components. Only
4,692 of 4,898 sets can reach a full plane. Multi-source minimax
Dijkstra starting at all 3,708 full-plane sets gives the following
smallest possible largest move along any path through optimal sets.
The separate asymmetry breakdown was rerun on the same complete family
from rectangles.cpp (asymmetric.log). Intermediates may have symmetry.

| Required move | 1 | 2 | 4 | 7 | 11 | 16 |
|---|---:|---:|---:|---:|---:|---:|
| Nonfull starts | 960 | 24 | 48 | 108 | 48 | 2 |
| Asymmetric nonfull starts | 816 | 0 | 0 | 48 | 48 | 0 |

All side-three and side-four optima already have a full plane. For
results/n7.txt every new point lies on at least two occupied secants.
For each deletion of one or two points, list new cells whose occupied
secants are all broken. Check pairs of additions against every retained
point too. There is no legal one- or two-point move preserving 74.
This rules out the easy exchange analogy only. It says nothing decisive
about the existence or maximum plane size of a 75.

## Size 12, split estimates and capacity reuse

**Sampling only.** SPLIT=8 in budget.cpp takes the first fanout of at
least 64 children on each probe, partitions its ordered list into eight
contiguous intervals, and samples a child uniformly in each. Each path
is weighted by the actual interval length times the incoming weight.
Later levels resume ordinary single-path estimation. This keeps the
conditional mean and shares prefix work. Intervals may cross size
boundaries. The independent sampling unit remains the starting pair.
Default SPLIT=1 samples a single child using uniform_int_distribution,
so the old modulo-based paths can differ even with identical seeds.

    d=build/a7/budget
    mkdir -p $d/reuse
    for n in 3 4 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -pthread -DN=$n a7/budget.cpp -o $d/b$n
        clang++ -O3 -std=c++17 -mcpu=native -pthread -DREUSE -DN=$n a7/budget.cpp -o $d/reuse/b$n
    done
    python3 -m a7.test_budget > $d/split-controls.log
    sed 's|build/a7/budget|build/a7/budget/reuse|g' a7/test_budget.py | python3 - > $d/reuse/controls.log 2> $d/reuse/queries.log
    export PRUNE=1 SPLIT=8
    $d/b5 41 9 0 4096 43 > $d/cal-split
    $d/b7 75 12 0 8 43 > $d/p12-0-43
    for seed in 47 53; do
        for j in 0 1 2 3; do
            r=8
            if [ "$j" -lt 2 ]; then r=16; fi
            $d/b7 75 12 $j $r $seed > $d/p12-$j-$seed
        done
    done
    for f in $d/cal-split $d/p12-*; do python3 -m a7.budget_report "$f"; done

Both builds passed the exact controls above with the same DFS node counts,
all 4,898 sets of 40, no 41, and the known 74 trace. The split estimator
on (5,41,9,0) gave 5.372M and 0.982M nodes in 20,480 probes (0.205 s).
Both lie within 1.4% of exact. Below, baseline then adaptive, without
reuse. Share is the largest contribution of one starting pair to the
adaptive time estimate. Pilot seconds exclude setup. Some runs overlapped
controls or compilation.

| J | Seed | Pairs | Estimated nodes | Estimated branch seconds | Share | Pilot s |
|---|---:|---:|---|---|---:|---:|
| 0 | 43 | 80 | 1.12e18 / 7.08e16 | 7.75e12 / 5.35e11 | 46.0% | 4.69 |
| 0 | 47 | 160 | 2.46e18 / 2.82e17 | 2.64e13 / 1.62e12 | 38.7% | 13.94 |
| 0 | 53 | 160 | 1.44e18 / 8.86e16 | 1.75e13 / 6.69e11 | 34.8% | 11.40 |
| 1 | 47 | 160 | 4.79e18 / 2.66e17 | 4.69e13 / 1.48e12 | 44.9% | 16.31 |
| 1 | 53 | 160 | 3.56e18 / 1.61e17 | 2.91e13 / 1.03e12 | 10.7% | 15.61 |
| 2 | 47 | 80 | 1.55e17 / 9.40e15 | 1.93e12 / 9.45e10 | 37.5% | 6.20 |
| 2 | 53 | 80 | 1.79e17 / 3.08e15 | 1.82e12 / 4.19e10 | 11.0% | 6.35 |
| 3 | 47 | 80 | 2.74e17 / 8.41e15 | 2.14e12 / 6.53e10 | 36.0% | 5.80 |
| 3 | 53 | 80 | 2.03e17 / 3.74e15 | 1.95e12 / 3.04e10 | 14.3% | 4.26 |

Every comparison cleared the 3× screen. None cleared the 5% concentration
gate. J=0,1 together account for over 90% of adaptive estimated work on
both main seeds. The scale still looks prohibitive. Sample more distinct
starts at those heights before spending more samples within a start.

### Reusing capacity results

-DREUSE enables [reuse.hpp](reuse.hpp) inside partialS. For each other
open plane remember the eight most recent computed capacities within
one call, where fixed points and cap are constant. A previous board
reaching the cap proves the same capacity if all its extra points are
still available. Conversely a previous upper bound below the current
required size proves failure for a subset of the available cells.
When capacity returns floor−1 on failure this is still an upper bound.
No results are reused across different fixed rows or changed caps.
This tests a simpler alternative to minimizing global failure certificates.

    $d/reuse/b7 75 12 0 8 43 > $d/reuse/p12-0-43 2> $d/reuse/q7
    for dir in $d $d/reuse; do
        $dir/b7 75 12 0 8 67 > $dir/matched-67 2> $dir/matched-67.err
    done
    for dir in $d/reuse $d; do
        $dir/b7 75 12 1 8 71 > $dir/matched-71 2> $dir/matched-71.err
    done

All 80 paired node estimates agreed with reuse off and on for each seed.
The times below are wall seconds for running both probe algorithms,
not a measure of the gain in a full proof.

| Seed | Queries | Feasible hits | Failure hits | Off / on s |
|---|---:|---:|---:|---:|
| 43 | 59,306,817 | 44,404,774 | 2,681,935 | 4.69 / 2.40 |
| 67 | 58,642,273 | 44,078,909 | 2,490,858 | 4.92 / 2.01 |
| 71 | 124,513,952 | 97,443,405 | 3,958,125 | 11.19 / 4.23 |

Reuse avoided 79–81% of queries and passed the pilot wall-time gate.
Failure-only reuse would have missed the gate. On the two fresh seeds
the weighted adaptive branch estimates improved only from 3.385e11 to
3.017e11 and from 1.043e12 to 8.233e11 seconds. Frequent prefix work is
overrepresented in the raw pilot timers. Do not multiply the wall-time
ratio into the cost map.

## Prioritizing interior maxima

**Exact partition rule, no new exclusion.** Let depth(i) be the distance
from coordinate i to its nearer boundary. budget.cpp now has four modes.
All search the adaptive tree with the same size budget. With TIES=0 use
the original rules. With TIES=1 choose B among the fullest x planes by
greatest depth, then least index. If B has size v, earlier planes in
this order have cap v−1. Thus N*v minus B's rank must reach the goal.
In particular the height loop must not stop at the first failed rank.

TIES=2 also chooses F among all globally fullest planes by greatest
depth. A deeper plane has cap M−1. Apply that cap to x and y, rejecting
B itself if necessary. Leaving z at M is a safe relaxation. TIES=3
additionally chooses F by smallest square-symmetry-normalized mask
among the remaining ties. Reject an equally large and equally deep B
if any of its eight square images is smaller than F. This works because
depth and the normalized mask are invariant under cube symmetries.
Choose F before rotating the cube. Reflect to put F at height J and
normalize its board, then choose B in the resulting coordinates. No
assumption of a symmetric completion is used. Ties not tested may still
generate duplicates.

At M=12 and J=0 this rules out v=12 at any of b=1 through 5 as a
starting choice. Such a solution is covered under an interior F instead.
With v=11 only the first three ranks can supply 75. The corresponding
heights are 3,2,4. These statements concern the representatives chosen,
not necessary positions of the maximum planes in every solution.

    d=build/a7/ties
    mkdir -p $d
    for n in 3 4 5 7; do
        clang++ -std=c++17 -O3 -mcpu=native -pthread -DREUSE -DN=$n a7/budget.cpp -o $d/b$n
    done
    export PRUNE=1 SPLIT=8
    for t in 1 2 3; do
        sed 's|build/a7/budget|build/a7/ties|g; /        graph(n,sets)/d' a7/test_budget.py | TIES=$t python3 - >$d/control$t 2>$d/log$t
    done
    for seed in 67 71; do for j in 0 1; do for t in 2 1 0 3; do
        f=$d/p-$seed-$j-$t
        TIES=$t $d/b7 75 12 $j 8 $seed >$f 2>$f.err
    done; done; done
    for j in 0 1 2 3; do for t in 0 3; do
        f=$d/p-89-$j-$t
        TIES=$t $d/b7 75 12 $j 16 89 >$f 2>$f.err
    done; done
    for f in $d/p-*-?-?; do python3 -m a7.budget_report "$f"; done

The final executable and control3 log used build/a7/ties3, with probe
logs under build/a7/ties. Control runs omit the unrelated exchange graph.
All rules recovered 2, 14 and exactly the 4,898 reference sets and no
17, 29 or 41. Every choice on the known 74 trace was unique. Exact DFS
nodes summed across the exhaustive size and position cases follow.

| Goal | Original | B depth | F and B depth | Also F shape |
|---|---:|---:|---:|---:|
| 16 | 8 | 8 | 8 | 8 |
| 17 | 3 | 3 | 3 | 3 |
| 28 | 2,046 | 1,950 | 1,180 | 733 |
| 29 | 67 | 67 | 55 | 37 |
| 40 | 55,848,467 | 30,339,745 | 10,237,333 | 7,467,274 |
| 41 | 2,195,834 | 2,184,972 | 1,635,848 | 1,025,377 |

**Sampling only.** Compare the adaptive columns of the paired logs
across TIES values. Sample within each admissible (v,b) stratum.
Impossible strata have zero cost. Roots rejected by the shape test
contribute zero descendant cost, keeping the original stratum width.
Probe timing omits root setup and thus the cost of the tie check itself.
The method changes the admissible strata, so comparisons use the same
seeds but not necessarily the same starting boards. Each table entry
is estimated nodes / estimated branch seconds / actual pilot wall seconds.

| Seed,J | Original | B depth | F and B depth | Also F shape |
|---|---|---|---|---|
| 67,0 | 7.5e+16 / 2.79e+11 / 1.996 | 8.74e+16 / 3.68e+11 / 1.956 | 1.22e+16 / 7.1e+10 / 0.481 | 6.85e+15 / 4.2e+10 / 0.478 |
| 67,1 | 3.84e+17 / 1.91e+12 / 4.422 | 1.31e+17 / 4.97e+11 / 5.050 | 1.2e+17 / 4.14e+11 / 1.690 | 9.11e+16 / 3.43e+11 / 1.716 |
| 71,0 | 1.43e+17 / 9.62e+11 / 2.845 | 8.62e+16 / 3.83e+11 / 2.714 | 2.93e+16 / 1.52e+11 / 0.665 | 2.02e+16 / 8.19e+10 / 0.571 |
| 71,1 | 1.82e+17 / 9.4e+11 / 5.152 | 1.04e+17 / 6.86e+11 / 5.468 | 1.02e+17 / 6.41e+11 / 2.237 | 5.19e+16 / 3.44e+11 / 1.753 |
| 89,0 | 1.06e+17 / 7.34e+11 / 4.149 | – | – | 3.18e+15 / 2.66e+10 / 0.545 |
| 89,1 | 2.15e+17 / 1.06e+12 / 7.535 | – | – | 7.88e+16 / 4.81e+11 / 2.024 |
| 89,2 | 5.96e+15 / 3.64e+10 / 4.107 | – | – | 3.23e+15 / 2.8e+10 / 2.848 |
| 89,3 | 3.88e+15 / 2.61e+10 / 2.796 | – | – | 4.43e+15 / 4.57e+10 / 3.297 |

On seeds 67 and 71 the combined J=0,1 time estimates favored TIES=3 by
5.68× and 4.46×. Fresh seed 89 favored it by 3.20× over all four heights,
but J=1 improved by only 2.20× and J=3 worsened. The strict gate of 3×
at each costly position across seeds failed. One starting pair supplied
62% of the TIES=3 estimate at J=1. No revised runtime projection is justified.
Retain the flag for comparison. Next target the residual J=1 cost by
stratifying the v=M, depth(b)=depth(J) samples into the two board
orderings before descent. This avoids spending probes on rejected pairs
and tests whether the apparent effect is dominated by a rare surviving F.

## Dense arithmetic progressions at 75 (exact profile lemma)

In **each direction** write p[i] for the sizes. Some equally spaced
triple has sum at least 33. Count 012 and 456 twice apiece and 123,
345 and 036 once apiece. Each index appears three times, so the
seven sums total 225, above 7 × 32. This uses no plane ceiling.

An extra condition makes the two outer boards cheaper to enumerate.
Ask for a pair of the same index parity with sum at least 23. If
none exists, write a group's largest size as 11+d when it exceeds 11.
Every other member is then at most 11−d. A parity group of length L
therefore loses at least (L−2)d from 11L. Groups without a large
member also have nonnegative loss. The two losses sum to 2. Thus
there is no 14. A 13 must be odd-indexed, forcing the other odd sizes
to be 9 and all four even sizes to be 11. For an even-indexed 12
the other evens are 10 and all odds 11. For an odd-indexed 12 either
the other odds are 9,10 and the evens all 11, or the other odds are
10,10 with one even 10 and three even 11s. Including the 28 ceiling-11
profiles gives 3 + 4 + 6 + 12 + 28 = 53 labelled exceptions.

**Exact census.** For each profile take the best triple sum over
same-parity pairs reaching 23 and their respective midpoints. None
means no such pair. The maximum here is for one axis only.

| Maximum | None | 31 | 32 | ≥33 |
|---|---:|---:|---:|---:|
| 11 | 28 | 0 | 0 | 0 |
| 12 | 22 | 7 | 76 | 4,872 |
| 13 | 3 | 21 | 256 | 69,132 |
| 14 | 0 | 55 | 568 | 378,959 |

    TIES=3 python3 -m a7.progressions > build/a7/ties3/census.log 2> build/a7/ties3/census.err

453,999 vectors in 0.96 s, checked against C(29,6) − 7 C(14,6) by
counting deficits from 14. The first run caught an off-by-one in
a hardcoded expected total, replaced by this formula. The controls
repeated the TIES=3 small searches above and checked the profile and
triple generators against direct enumeration at both targets for
n=3,4,5. The known 74 has best qualifying sums 35,33,33.

A split requiring both 23 outside and 33 total has 1,036 exceptional
vectors, including all ceiling-11 vectors. These counts give no
probability measure on solutions. Even a single ordered 12/11 pair of
sizes permits 471,860 × 4,399,596 board pairs. Use the lemma to select
anchors or constrain the exceptional branch, never to discard it.

## Cost of a progression split and secant-based ordering

**Exact catalogue count.** For the 452,963 one-axis profiles admitting
23 points on the ends and 33 including the midpoint, key the ends by
their heights and sizes, modulo stack reversal. Allow reuse for any
middle size. There are 31,632 profiles with a unique eligible key.
They force 93 distinct keys, including all nine 11/12 keys. Summing the
two planar catalogue sizes multiplied together over these keys gives
22,804,467,416,352 raw ordered board pairs. Choosing the cheapest key
per profile gives 99 keys costing 23,074,013,752,752 pairs. Thus a
better choice of key alone can save at most 1.2% against that rule.
This is a bound for a direct catalogue covering all labelled profiles
in a preselected axis, before square symmetry or geometric checks.
It is not a lower bound for a search selecting its axis adaptively
or restricting boards by other constraints.

    TIES=3 python3 -m a7.progression_cost > build/a7/ties3/cost.log 2> build/a7/ties3/cost.err

The census took 0.57 s after repeating progressions.py controls. The
board counts are from margins.cpp. The 1,036 exceptions cost extra.

**Ordering pilot.** SHADOW=1 in budget.cpp biases the first choice
after F and B towards planes that will block many cells in at least
one remaining plane. If k new cells are selected from f available
positions, and d of those positions block q by some secant with B,
a uniform k-subset leaves q with probability C(f−d,k)/C(f,k).
Take the least mean survival fraction across remaining nonempty
domains and multiply the old cost score by its sixth power. This
uses all integral spacings including midpoints. It ignores legality
in this probability model and never removes a candidate. Default off.

    d=build/a7/shadow_order
    mkdir -p $d
    for n in 3 4 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -pthread -DREUSE -DN=$n a7/budget.cpp -o $d/b$n
    done
    export TIES=3 PRUNE=1 SPLIT=8 SHADOW=1
    sed 's|build/a7/budget|build/a7/shadow_order|g; /        graph(n,sets)/d' a7/test_budget.py | python3 - >$d/control 2>$d/log
    for seed in 67 71 89; do for j in 0 1; do
        r=8
        if [ "$seed" = 89 ]; then r=16; fi
        f=$d/p-$seed-$j-3
        $d/b7 75 12 $j $r $seed >$f 2>$f.err
        python3 -m a7.budget_report $f
    done; done

Exact controls passed, including the known 74 trace. Nodes for 16/17
were 8/3, for 28/29 were 686/37, for 40/41 were 7,317,006/971,177.
The 41 proof used 5.3% fewer nodes than TIES=3 alone. All 4,898 sets
of 40 matched the reference. Side seven below is sampling only.

| Seed,J | Estimated adaptive nodes | Estimated branch seconds | Pilot s |
|---|---:|---:|---:|
| 67,0 | 6.15e15 | 3.87e10 | 0.467 |
| 67,1 | 1.01e17 | 3.59e11 | 1.694 |
| 71,0 | 1.19e16 | 5.23e10 | 0.537 |
| 71,1 | 3.24e16 | 1.67e11 | 1.728 |
| 89,0 | 9.98e15 | 1.09e11 | 0.549 |
| 89,1 | 4.71e16 | 2.11e11 | 2.090 |

Against the TIES=3 logs the combined J=0,1 estimate was about flat on
67 and improved under 2× on 71 and 89. One pair accounts for 87.6%
at (89,0). The 3× screening gate failed. Keep this switch off.

## Global tests: secant meetings and involution orbits

Commit d6a903a records the earlier progression work. The two pilots
here use the TIES=3 controls. Build the control binaries from the repo
root if missing. No side-seven exclusion is claimed.

    mkdir -p build/a7/ties3 build/a7/meeting
    for n in 3 4 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -pthread -DREUSE -DN=$n a7/budget.cpp -o build/a7/ties3/b$n
    done
    TIES=3 python3 -m a7.secant_meetings >build/a7/meeting/check.log 2>build/a7/meeting/check.err
    TIES=3 python3 -m a7.fold_pilot >build/a7/meeting/fold2.log 2>build/a7/meeting/fold2.err

Both drivers reran all exact TIES=3 controls. DFS nodes for targets
16/17 were 8/3, for 28/29 were 733/37, and for 40/41 were
7,467,274/1,025,377. Both recovered the two 16s, fourteen 28s and
4,898 sets of 40 (matching rectangles.cpp by coordinates) and no set
one point larger. They verify the saved 74. Times below exclude these
reference searches.

### Integer secant collision inequality (exact, weak on controls)

Let b(h) count lines through h holding two selected points other than
h. This vanishes on selected points. In any cell class write B for
the sum of b, C for the sum of binom(b,2), H for the number of holes.
For each positive integer r,

    H binom(r+1,2) >= r B - C.

At each hole the difference is (b-r)(b-r-1)/2. Two different lines
meeting at h determine a unique plane. Thus C counts four-point
configurations that can be charged to individual planes, including
oblique planes, with no ambiguity. This goes beyond third moments.

For diagnostics maximize the lower bound on H over r, first on the
whole cube and then separately on each cell orbit of the cube group.
The gap is actual holes minus this real lower bound, before rounding.
At n=3,4,5 the global gaps were respectively 0.5, 2–2.4, 6.9–18.87.
Splitting by orbits gives 0, 0–0.67, 0–8.5. Only two of the 4,898
side-five optima had an orbit gap below one. The saved 74 gives
B=1,635, C=4,687, global gap 526/21 and orbit gap 182503/13860.
Times for n=3,4,5,7 were 0.001, 0.003, 0.165, 0.053 s. These are
values on known sets, not bounds on the gap for an unknown 75.

### Recovering orientations of occupied orbits (exact conditional result)

Choose any nonidentity order-two cube symmetry g. Specify the occupancy
count of each orbit of g, including its fixed cells. Write I for the
selected fixed cells and all points in doubly occupied pairs. A
singly occupied pair has one unknown bit. Both S and gS must be legal.
An occupied core point and two singletons on a line force exactly one
of those two sites to be selected. Three singleton sites on a line
must not all have the same occupancy. These relations are global even
when the set itself has no symmetry.

For this diagnostic name each bit by whether its pair flips relative
to the supplied legal solution. The binary rule then equates two flip
bits. For a triple, if the two sites with equal original occupancy
are already constrained to flip together, the third must flip with
them too. Iterate merges until stable. This is a necessary condition
only. When one component remains, the two legal orientations S and gS
exhaust the possibilities. With c components there are at most 2^c
orientations.

One representative per cube orbit, all 19 order-two maps except those
fixing that set. Count (representative,g) pairs equally, not weighted
by orbit size. The columns give the number collapsing to one component.
The last two columns are samples using the exact core and a shuffled
floor(2/3) of the singly occupied pairs with seed 17. Medians are the
upper middle order statistic. The run times are 0.001, 0.013, 2.26
and 0.225 seconds respectively.

| n | Pairs tested | Binary only | After closure | Partial median bits | Partial median groups |
|---|---:|---:|---:|---:|---:|
| 3 | 10 | 10 | 10 | 2 | 1 |
| 4 | 36 | 12 | 16 | 18 | 18 |
| 5 | 2217 | 589 | 1919 | 14 | 3 |
| 7 | 18 | 0 | 18 | 38 | 4 |

**Saved 74 only.** For all 18 maps changing it, the orbit counts
determine the set up to g. There were 44–68 singletons and 2–46
components before triple propagation. In the partial sample, orient
the largest component toward the witness, allowed by the global flip.
Eliminate each unused pair whose two sites both lie on secants of
this component and I. The median excess of remaining candidate pairs
over the number still needed was six, range 0–82. The pilot knows the
core and part of the support. It does not show those are cheap to find.

**General overlap guarantee.** Every 75 shares at least ten points with
some nonidentity product of coordinate reflections. For the group of
eight such maps, including identity, sum |S intersect gS| over g.
An orbit of size m with s selected points contributes 8s²/m. There
are 27, 27, 9 and 1 orbits of sizes 8, 4, 2 and 1. The 75 cheapest
marginal costs are 27 ones, 27 twos and 21 threes, totaling 144.
Subtracting the identity leaves at least 69 over seven maps. The
symmetry exclusion means none fixes a 75. This only guarantees a
core of ten, not that the remaining orientations will collapse.

**Next gate.** Build a signed union-find using canonical endpoints
instead of witness-relative flips. Grow supports from a fixed core,
testing candidate pairs for inconsistent cycles and checking triple
relations incrementally. Compare with the identical support search
deferring signs until the leaf. Check complete orientation lists
against direct enumeration at small sides. Benchmark on wrong branches
as well as witness prefixes before attempting any enumeration of cores.

## Fold search with signed orientation propagation (exact controls, pruned)

Sources: [fold_search.cpp](fold_search.cpp), [test_fold.py](test_fold.py).
Each two-cell orbit of an involution g is empty, double or singleton;
a singleton has one bit (canonical endpoint a<b, bit 0 selects a). On a
line with k core points and m singleton sites, legality of S and gS is
exactly k + sel <= 2 and k + (m - sel) <= 2 (XOR, NAE and two-of-four
are special cases; both cells of one orbit on a line are handled).
Rollback signed union-find, complete line-local deduction (units and
pairwise relations over <= 4 roots), flip broken on the first singleton.
EAGER=0 is the identical search with only m <= 2(2-k) inside the tree.

    clang++ -O3 -std=c++17 -mcpu=native a7/fold_search.cpp -o build/a7/fold/fold
    TIES=3 python3 -m a7.test_fold orient   # build/a7/fold/orient.log
    TIES=3 python3 -m a7.test_fold full     # build/a7/fold/full.log

**Validation (exact).** Orientation lists equal direct enumeration on
716 instances, both modes, half with wrong supports: n=3 149, n=4 211,
n=5 298, n=7 58 (saved 74). Full mode (cores enumerated too) recovers
exactly the 2 sets of 16 and 14 sets of 28 and no 17 or 29, for all
five involution classes. Exact-core support search recovers exactly the
known sets with that core and nothing one larger for every (set
representative, involution) at n=3 (10 runs) and n=4 (36 runs). The n=5
support validation and the n=7 bounded pilots were stopped before
finishing; no n=5 or n=7 claim.

**Exact-core support search, n=4 (all 36 runs, targets 28 and 29):**
eager 11,231,200 nodes in 46.8 s, deferred 11,293,947 in 50.2 s. With
the core fixed, propagation removes 0.6% of nodes.

**Benchmark (exact, n=4, target 28 / 29), nodes and seconds:**

| class | eager 28 | deferred 28 | eager 29 | deferred 29 |
|---|---|---|---|---|
| plane | 6.9M, 8.2 s | 16.4M, 5.7 s | 1.19M, 1.18 s | 2.81M, 0.71 s |
| face-turn | 19.3M, 12.6 s | 111M, 13.3 s | 3.52M, 2.07 s | 22.5M, 2.05 s |
| diag-plane | 19.1M, 3.65 s | 39.9M, 2.42 s | 3.34M, 0.62 s | 7.04M, 0.43 s |
| edge-turn | 90.3M, 42.5 s | 250M, 22.9 s | 14.8M, 6.35 s | 44.2M, 3.56 s |
| point | 156M, 63.2 s | 440M, 42.9 s | 30.3M, 11.2 s | 96.4M, 7.92 s |

Node ratio 2.1–6.4x, wall time 1.0–2x **slower** for eager at n=4.
This does **not** carry over to n=7 (next subsection): side-four lines
hold at most four cells, so the orientation rules rarely bite. In both modes nearly every leaf whose
support reaches the target has no legal orientation (n=3 x-reflection
deferred: 6 of 7 leaves; n=4 x-reflection eager: 64,339 of 64,342), so propagation
alone does not decide the orientations either. Direction pruned by the
user on 18 Dec 2026 on the n=4 numbers; the n=7 pilot below reverses
the gate verdict but not the overall conclusion.

### n=7 pilot and the large-core pivot (sampling only)

    PYTHONPATH=. python3 a7/fold_cores.py 200        # support cost vs core size
    # complete fold search: mode full, PROBES=300 SEED=11 (build/a7/fold/full7.log)
    # per-node cost: LIMIT=3000000 (build/a7/fold/pernode.log)

**Exact-core support search, target 75, Knuth estimates (200 probes,
heavy tails).** Cores S & gS of the saved 74 under its 18
non-stabilising involutions (6–30 points, 45–69 singletons): eager
3.5e11–1.5e29 nodes, deferred 5.4e13–7.8e32, node ratio 150x to 1e8x.
Per node eager costs 2x (diag-plane, core 30: 0.40 vs 0.19 us), 5x
(plane, core 27) and 37x (point, core 6: 10.0 vs 0.27 us). Estimated
wall gain 31–86x on those three. **The 10x/3x gate passes at n=7** as
an estimate. Synthetic large cores from the stabiliser g0 with j
doubles removed: core 72–58 cost 130–1,050 nodes, core 50 cost
5.9e3–5.3e4, with no difference between modes.

**Complete search (full mode, cores and supports together, one g per
class, 300 probes):** eager 2.2e25 (plane), 1.8e26 (diag-plane), 2.0e28
(face-turn), 2.2e31 (point), 2.0e30 (edge-turn) nodes; deferred
6.6e32–3.1e36. Even the best is ~1e11 CPU-years against ~400 for the
stack search (M=14). Propagation is strong, but the fold search's other
pruning (cell order, axis-line bound) is far weaker.

**Large cores in known optima (exact data).** Over all 19 involutions,
each of the 4,176 asymmetric sets of 40 at n=5 has a core of at least
25 (median class 36–38); 722 sets are symmetric. The saved 74's
nonstabilising cores are at most 30. Only a core of 10 is proven for a
75 (orbit count above).

**Verdict.** A per-core support search is cheap only for cores of
roughly 50 or more (about 1e4 nodes); at core 30 it is already about
1e11 nodes per core, before counting cores. The pivot would need a
proof that every 75 has an involution core of about 50, plus an
enumeration of g-invariant legal cores of that size. Neither exists,
and the counting argument gives 10. Not pursued further.

## Joint plane capacities and binary equations (negative pilots)

Both compile-time options in budget.cpp keep the original TIES=3 adaptive
branch order. With either option, the two probe columns compare adaptive
without and with the extra check. Each interval at the first split gets
a separate random stream, so an early cut cannot change sibling samples.
Discard the exploratory logs in build/a7/joint32 from before that change
when comparing nodes. Default builds are unchanged.

* JOINT=32 (joint.hpp). If the sum of x capacities exceeds the target by
  s, at most s open planes miss their cap. Seek a compatible collection
  of top boards by branching on hitting each cap or spending one skip.
  Keep the fixed rows even in skipped planes. Each new board blocks
  secants with all previously fixed points in every remaining plane.
  A completion witnesses a successful path by restriction. After 32
  board trials return unknown and keep the node. Omit the test when
  fewer than two top boards are required.
* AFFINE=64 (affine.hpp). In each axis separately compute slack s.
  At plane cap c list every board from c down to max(fixed count,c−s).
  Omit constraints from lists exceeding 64 boards. Orthogonal vectors
  to the differences from the first board give parity checks common to
  all boards. Embed in global coordinates and eliminate over GF(2) along
  with parity of the remaining target. Reject only an inconsistent system.

**Why the algebra weakens.** Whenever s is positive, every optional
cell occurring in an admissible board of size above the floor can be
deleted on its own. The two boards differ by a unit vector, forcing
its coefficient to zero in every common parity equation. In particular
this happens for every optional cell on any top board. Rich parity
relations need tight planes or additional conditioning.

Reproduce from the root. Logs under build/a7/coexist and build/a7/binary.
The controls skip the unrelated exchange analysis.

    export TIES=3 PRUNE=1 SPLIT=8
    for variant in coexist binary; do
        d=build/a7/$variant
        mkdir -p "$d"
        flag=JOINT=32
        if [ "$variant" = binary ]; then flag=AFFINE=64; fi
        for n in 3 4 5 7; do
            clang++ -O3 -std=c++17 -mcpu=native -pthread -DREUSE "-D$flag" -DN=$n a7/budget.cpp -o $d/b$n
        done
        sed "s|build/a7/budget|$d|g; /        graph(n,sets)/d" a7/test_budget.py | python3 - >$d/control 2>$d/check.log
        for seed in 89 97 101; do for j in 0 1; do
            f=$d/p-$seed-$j
            $d/b7 75 12 $j 32 $seed >$f 2>$f.err
            awk '$1=="P" && $8<$10{exit 1}' $f
        done; done
        for j in 0 1; do python3 -m a7.budget_report $d/p-*-$j; done
    done

**Exact controls.** Both builds recovered 2, 14 and 4,898 distinct sets,
matched the side-five coordinate reference and excluded 17, 29, 41.
The normalized 74 had one matching child at each of six steps in both.
Raw nodes in target order 16,17,28,29,40,41, then summed reported
seconds for 40 and 41 (excluding setup).

| Build | 16 | 17 | 28 | 29 | 40 | 41 | s40 | s41 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Joint | 6 | 3 | 659 | 34 | 7,129,957 | 1,001,407 | 1.213 | 0.194 |
| Binary | 6 | 3 | 707 | 37 | 7,294,202 | 1,021,871 | 2.599 | 0.400 |

**Sampling only, M=12.** Pooled over three seeds with 96 probes per
stratum, 480 starts at J=0 and 672 at J=1 per variant. Counts of
cuts/calls are unweighted, nodes and branch seconds are weighted
Knuth estimates. Pilot seconds sum the executable timers, both modes
together. Each paired probe had at most its baseline node estimate.

| Check,J | Cuts/calls | Nodes before / after | Branch seconds before / after | Pilot s |
|---|---:|---:|---:|---:|
| Joint,0 | 1005/2094 | 1.59531e16 / 1.59203e16 | 7.06e10 / 7.20e10 | 1.709 |
| Joint,1 | 1320/4217 | 8.19283e16 / 8.17986e16 | 5.49e11 / 6.02e11 | 3.506 |
| Binary,0 | 113/2107 | 1.59531e16 / 1.59530e16 | 7.49e10 / 1.32e11 | 1.774 |
| Binary,1 | 103/4373 | 8.19283e16 / 8.19227e16 | 5.39e11 / 1.10e12 | 3.470 |

Joint returned unknown on 923 and 2458 calls respectively. Node savings
were 0.205% and 0.158% for Joint and below 0.01% for Binary. One start
contributed up to 68% of a single seed's time estimate. Neither pilot
supports scaling up, and neither excludes a side-seven case.

## Independent coordinate relabeling

Exact for the supplied incidence patterns. [relabel.cpp](relabel.cpp)
takes a set of triples with at most two points per axis line. Assign an
arbitrary permutation to the values of each coordinate. Reversing the
output of each permutation preserves legality, so keep p[0] < p[n−1].
Permuting the three axes adds no cases for existence, since it can be
moved to the output by permuting the three assignments.

For a pair of axes, inspect triples in each plane of the remaining axis.
If two points agree on one varying coordinate, collinearity would force
all three to agree there, already excluded by the axis caps. Otherwise
the reduced signed fractions (p[k]−p[i])/(p[j]−p[i]) for the two axes
must differ, using the same three points in the same order. For each
order on the first axis remove matching orders on the second by bitset.
Every triple of orders passing the plane tests is a triangle in the
three compatibility tables, and conversely. Check each triangle against
every point triple by cross products.

    d=build/a7/relabel
    mkdir -p $d
    clang++ -O3 -std=c++17 -mcpu=native a7/relabel.cpp -o $d/check
    python3 -m a7.test_relabel >$d/run.log 2>&1

Needs the existing ties3 controls and rectangles. Raw logs n3, n4, n5,
witness and profiles under the same directory. PAIR rows count surviving
pairs after each plane in decreasing size (original index on ties) for
xy, xz, yz, followed by triangle count and legal order count. HIT gives
zero-based permutation indices. No search tree, one row per input.
The preliminary timing on the 74 and first five profiles was 0.1062 s.

**Exact controls.** Scramble one input per small-side cube class with
independent random permutations, seed 42. Python checked all returned
sets, and compared complete order lists with brute force at n=3,4.
Expanding the outputs recovered the exact 2, 14 and 4,898 sets from
TIES=3. Reference searches excluded 17, 29 and 41 and rectangles
independently matched the side-five results. Relabeling alone cannot
exclude a target without a complete list of incidence patterns.

| Input | Patterns | Pair table rows (all axes) | Triangles | Legal order triples | C++ seconds |
|---|---:|---:|---:|---:|---:|
| 16 at n=3 | 1 | 9 | 1 | 1 | 0.0000 |
| 28 at n=4 | 3 | 108 | 8 | 4 | 0.0001 |
| 40 at n=5 | 119 | 21,420 | 121 | 120 | 0.0052 |
| Saved 74 | 1 | 7,560 | 1 | 1 | 0.0168 |
| Saved plane-only 75s | 816 | 6,168,960 | 841 | 0 | 9.7661 |

**Side-five consequence.** The 119 representatives each have a legal
order and just one has a second. If two different cube classes merged
under independent permutations, each would have at least two legal
order triples modulo output reversals, one for each class. Thus all
119 remain distinct even after forgetting coordinate labels.

**Side seven, exact only for these inputs.** On the saved 74, after
the two largest planes the three pair tables retain 58, 33 and 7
pairs out of 6,350,400 each. The third plane leaves one in each table.
For the 816 witnesses in profile_masks.txt the numbers of patterns with
1, 2, 4 and 16 triangles were 807, 7, 1 and 1 respectively. Of 2,448
pair tables, 3 were unique after three planes, 1,738 after four and
2,359 after seven. Every triangle failed the full test. No assignment
of labels repairs any of these 816 patterns. Other patterns realizing
the same sizes remain open. The early loss of label freedom in these
examples gives little reason to expect a large reduction from merging
complete plane-legal arrangements. The cost of generating abstract
partial patterns was not measured.

## Forcing coordinate orders with part of the saved 74

Write W for results/n7.txt in the original coordinates and take
C = W intersect {x=3 or y=0 or z=5}, of size 32. Every order count
below is modulo independent output reversals. The legal orderings of
a subset are computed by relabel.cpp as above. The ban counts concern cells outside
the chosen planes, pulled back to the original coordinates. A common
ban lies on a secant in every legal ordering.

| Fixed part of W | Points | Orders | Original bans | Common bans |
|---|---:|---:|---:|---:|
| x=3 or y=0 | 23 | 13,324 | 46 | 0 |
| x=3 or y=1 (normalized TIES=3 start) | 23 | 9,792 | 59 | 0 |
| C | 32 | 8 | 97 | 1 |
| x=3 or y=1 or z=6 | 32 | 8 | 97 | 1 |

The last two rows are equivalent via (x,y,z) -> (x,6-z,6-y),
which preserves W. Postponing labels gives up almost all immediate
point bans on these examples. This comparison does not measure the
cost of a search that retains a separate domain per ordering.

**Exact for W.** Adding any one of the remaining 42 points to C fails
to force the order. Exactly 10 of the 861 pairs force it. Test each
of the seven alternate orders on triples containing one or both new
points. For example D = C union {(0,5,0),(0,6,1)} has a unique order.
Deleting any one of its 34 points admits another order, so D is
inclusion-minimal. No claim of minimum cardinality. The certificate
lists each deleted point followed by three alternate permutation indices.
Python verifies every deletion witness. There are 109 cells still free
after the secants of D. The initial random deletion pilot (rigid.log,
336 inputs, 634,986 order triangles, 5.015 s) gave an inclusion-minimal
42. The final run (extensions.log) used 87 inputs, 46,310 triangles
and 1.629 s. Only the final version generates the certificate used below.

    d=build/a7/relabel
    mkdir -p "$d"
    clang++ -O3 -std=c++17 -mcpu=native a7/relabel.cpp -o $d/check
    python3 -u -m a7.rigid >$d/extensions.log 2>&1
    d=build/a7/seeds
    mkdir -p "$d"
    for n in 7 3 4 5; do
        clang++ -O3 -std=c++17 -mcpu=native -pthread -DSEEDS -DN=$n a7/budget.cpp -o $d/b$n
    done
    python3 -u -m a7.test_seeds >$d/final.log 2>&1

**Completions.** With -DSEEDS and no arguments the budget driver
accepts positive points only. Initially every plane is open, J=-1
suppresses the closed-row mask in allowed(), and all caps are 2n.
Even planes used to define C may receive extra points. Each partial
plane already contains its seed points. Their secants are excluded
before the row recursion, which fills the remaining room in each row.
The adaptive size partition is unchanged. The initial limit is
100,000 DFS nodes each. The checker requires DONE on every job and
independently verifies emitted coordinates. A run reaching LIMIT
cannot justify an exclusion. Logs below are in build/a7/seeds.

**Exact controls.** The ordinary driver built with -DSEEDS still
returns 2, 14, 4,898 sets at 16, 28, 40 and none at 17, 29, 41.
The side-five sets match rectangles by coordinates. Seed mode was
checked against the entire reference list after fixing a random half
of each representative (seed 2026) and seeking both the optimum and
one more. Also tested the empty seed at side three. The 4, 6 and 238
jobs at sides 3, 4, 5 respectively took 38, 18 and 12,956 nodes and
returned the exact expected lists. The first full control run took
0.00003, 0.00004 and 0.03106 summed seed seconds respectively.

**Exact local exclusion.** C admits eight order triples modulo output
reversals. Among them, only the original extends to 74, and its only
completion is W. None reaches 75. More strongly, a 75 contains at
most 30 points of every independently relabeled copy of C. Indeed
delete any one point of C and enumerate legal orders anew on those
31 points. There are 3,076 jobs across the 32 deletions, including
orders that were illegal on C. Every one has zero completions to 75.
An arbitrary permutation of axes can be undone on the whole cube, so
it does not affect the exclusion. This is local to the specified
incidence pattern. There is no proof of a compulsory match.

Initial logs drop.log and retry.log. The first pass stopped at the
limit on jobs 422, 1361, 2810, 2914, 2982 and 3074 (1-based). Reran
those six from scratch at limit 2,000,000 via python3 -m a7.retry_seeds.
The largest took 209,219 nodes. The two passes together gave 4,830,009
completed-run nodes in 40.532 s, excluding six incomplete attempts
(600,000 nodes). The final driver automatically retries those jobs.

The first automatic retry passed (target, points) pairs where the
helper expected points alone. Fixed the adapter and reran end to end.
Final log final.log, with raw records seed34, cross0-75, cross0-74,
cross1-75, cross1-74, drop1 and retry. All jobs completed, reproducing
the same 4,830,009 nodes. Timings sum completed DFS runs only.

| Input | Jobs | Nodes | Hits | Seconds |
|---|---:|---:|---:|---:|
| D at 75 and 74 | 2 | 336 | 1 at 74 | 0.00226 |
| C at 75 | 8 | 2,608 | 0 | 0.02179 |
| C at 74 | 8 | 5,631 | 1 | 0.05458 |
| Reflected C at 75 | 8 | 2,934 | 0 | 0.02455 |
| Reflected C at 74 | 8 | 6,167 | 1 | 0.06111 |
| C minus one at 75 | 3,076 | 4,830,009 | 0 | 43.4565 |

## Mixed plane unions (exact counting lemma and catalogue size)

The proof in WRITEUP.md, “A 31-point union in every pair of directions”,
uses only the coordinate line caps. In any two directions there are two
parallel planes and one perpendicular plane, all with at least 11 points,
one attaining the maximum in those directions, with at least 31 points
in the union. When all planes have at most 11, each of six ordered
direction pairs admits at least two choices. This is a different pattern
from the three mutually perpendicular planes of the previous exclusion.

**Exact lower bound on a direct catalogue.** Fix F at x=0, B at y=0,
C at y=1, each of size k. Require one point on each of F's two shared
lines and match them in B and C. The union then has 3k−2 points. A
collinear triple containing two points in any one plane would be in
that plane, whose board is legal. Any remaining triple needs three
unshared sites, one per plane. Write the B site as (x,0,z) with x>0
and the F site as (0,t,q) with t≥2. Their line meets C at

    (x(t−1)/t, 1, z+(q−z)/t).

This is a grid cell exactly if t divides x and q−z. For each B, ban
those F sites, independently of the board on C. Every F avoiding all
bans can use any matching C. This sufficient condition makes a count
possible by grouping equal ban masks and multiplying by the number of
C boards. Different triples give distinct sets because restriction
recovers each board. At k=11 no other coordinate plane contains 11
points of the union (at most six in a z plane, four in another x plane
and two in another y plane). A cube symmetry mapping one counted set
to another must preserve the x face and the adjacent y pair as families.
At most z reversal remains. Thus even modulo cube symmetries this
subfamily has at least 3,321,621,960 classes.

    d=build/a7/anchor
    mkdir -p $d
    for n in 3 4 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -DN=$n a7/anchor_count.cpp -o $d/a$n
    done
    python3 -u -m a7.test_anchor >$d/test.log 2>&1

Logs tN-k and test.log. Requires the previous seeds build. Board counts
are per plane. Raw matches enforce both shared rows before the secant
test. Tests count mask comparisons in place of DFS nodes. The time is
the C++ catalogue timer after setup.

| n,k | Boards | Tests | Passing F,B | Raw matches | Certified unions | Seconds |
|---|---:|---:|---:|---:|---:|---:|
| 3,4 | 78 | 51 | 9 | 2,116 | 94 | <0.0001 |
| 4,6 | 998 | 1,874 | 30 | 905,752 | 2,198 | <0.0001 |
| 5,8 | 8,242 | 24,657 | 6 | 102,741,530 | 1,626 | 0.0002 |
| 7,11 | 4,399,596 | 1,418,999,122 | 42,022 | 7,208,809,386,537,988 | 6,643,243,920 | 0.2257 |
| 7,12 | 471,860 | 17,444,202 | 0 | 1,535,217,160,800 | 0 | 0.0254 |

Zero at 12 means only that the sufficient test admitted no pair.
No geometric placement or singleton condition in this catalogue is
claimed necessary. This lower bound concerns enumerating all such
starts, before tie-breaking or extension tests. It does not lower-bound
the size of a carefully chosen covering family.

**Controls.** Independently enumerated the small planar boards in
point order in Python, checked all row groups by direct collinearity,
and verified every certified small union. The exact controls recovered
2, 14, 4,898 and excluded 17, 29, 41, checked the side-five coordinates
and the unique path to the known 74. Its best qualifying union has 34
points. Tests after controls took 0.962 s.

**Saved inputs only.** For the 816 plane-only witnesses of size 75,
the best qualifying size was 31 in 33 examples and 32 in the other
783. The numbers of qualifying choices ranged from 24 to 105. All 816
have oblique violations. They show that raising 31 to 32 for this
large-plane rule would require more than coordinate-plane legality.

## Optimal placement covers under ceiling 11

**Scope.** Fix two axes. Choose one height i in one direction and
two heights j < k in the other, allowing the roles of the axes to
swap. All three planes must hold 11 and their union at least 31.
Reflect independently to i ≤ 3 and j+k ≤ 6. This gives 4×12 = 48
placements. A cover is a single list of placements guaranteed to
supply at least one such choice for every allowed matrix of line
counts. It can be used on any fixed pair of axes. The lower bounds
below apply to that counting model. They do not assume its matrices
have geometric realizations.

**Upper bounds.** Keep any five of the planes of size 11 on each
axis. Write d=2−occupancy in the 5×5 intersection. Its entries are
0,1,2 and row and column sums are at most 3, the entire deficit
of an 11-plane. The sum is at least seven by inclusion-exclusion
(the remaining 2×2 has capacity eight). Reduce positive entries
arbitrarily until the sum is exactly seven. A row and two columns
qualify if the corresponding two entries sum to at least two.
This test is monotone under restoring the deleted units. Repeat
on the transpose.

[cover.cpp](cover.cpp) adds seven units in nondecreasing cell order,
allowing a repeat only up to two. It checks 1,379,200 matrices. The
two omitted heights on either axis have 12 choices modulo reversal.
Swapping axes also transposes the matrix, hence 78 unordered choices
suffice. Both reported covers hit all 107,577,600 tests.

**Lower bounds.** Retain only cases where the omitted heights on
the two axes agree. For every distinct set of at most three qualifying
placements retain one witness. These give 15 singleton, 615 pair and
4,741 triple constraints. Python decodes each matrix and independently
constructs a complete 7×7 line-count table. The high rows need a
further eight deficit units in total. Split the remaining deficit of
each row equally across the two low columns, alternating the odd
units. Each low column receives four. Repeat for the high columns
and leave the low-low deficits zero. The resulting table has five
11s and two 10s on each axis. Recomputing all qualifying placements
from the table gives exactly the witness mask. Even three pair tables
sharing only plane totals could all use this same witness. Joint
realization by a cube would impose additional conditions.

[test_cover.py](test_cover.py) grows sets of omitted placements one
bit at a time, discarding any set containing an entire witness mask.
This leaves 29,704 candidate omission sets, with at most ten omissions.
It maximizes the number skipped and separately the sum of skipped costs.
Each resulting complement then passes the full upper-bound test. This
certifies both optima even though the lower bound used only short masks.
In particular the family cannot omit (0,0,1) on line counts alone. The
first witness in build/a7/cover/masks forces just that placement.

**Cost definition.** For one normalized height triple count legal
11-boards F on x=i, B on y=j and C on y=k that match on both shared
rows, with occupancies totaling at most two. For each F multiply the
numbers of B and C with their required masks in row i. Sum over F.
[cover_cost.cpp](cover_cost.cpp) uses a histogram of F's two rows.
One count per normalized placement, no multiplicity for its other
images and no further symmetry reduction. These counts precede tests
of triples crossing the boards, duplicate avoidance and completion.
They are not runtime estimates or counts of legal 31-point seeds.

**Exact results.** Bits are indexed by 12i plus the zero-based index
of (j,k) in lexicographic order with j<k and j+k≤6. A set bit means
keep. The size optimum breaks ties by lower raw cost.

| Selection | Mask | Placements | Raw board triples | Saved |
|---|---|---:|---:|---:|
| All | 0xffffffffffff | 48 | 1,900,862,992,363,955,902 | 0% |
| Fewest placements | 0x4c7fff7ff5bf | 38 | 1,470,678,107,222,635,706 | 22.631% |
| Least raw cost | 0xab5fff7ff7ff | 41 | 1,455,970,737,359,219,144 | 23.405% |

    d=build/a7/cover
    mkdir -p $d
    clang++ -O3 -std=c++17 -mcpu=native a7/cover.cpp -o $d/cover
    for n in 3 4 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -DN=$n a7/cover_cost.cpp -o $d/c$n
    done
    python3 -u -m a7.test_cover >$d/log 2>&1

Logs log, masks and weights{3,4,5,7} in that directory. Uses the seeds
controls above. The lower-bound pass took 0.0513 s for 16,550,400
tests, with 0.2249 and 0.2209 s for the two full passes. Side-seven
weights over the 4,399,596 boards took 0.1308 s. Total after controls
2.3385 s. Exact controls recovered 2, 14, 4,898, excluded 17, 29, 41,
matched the side-five reference coordinates and traced the saved 74.
An independent Python board enumeration matched every small cost at
(n,k)=(3,4),(4,6),(5,8). The 48-placement theorem is specific to
75 points under ceiling 11, so neither small optima nor the 74 satisfy
its hypotheses.

**Saved inputs only.** For the 2,448 axis pairs in the 816 plane-only
patterns, the 38-list retains 4–26 distinct placements and the 41-list
retains 3–27. None of these witnesses is a legal 75.

**Next lead.** The face placement (0,0,1) is forced by an
abstract table. Inspect its 5×5 witness and the other singleton masks.
Test whether the same restrictions can hold simultaneously on three
axes once the intersection lines must actually come from the same
points. A useful first gate would be to rule out a forced placement
across all its witnesses, or construct a plane-legal counterexample.
Eliminating just one table cannot remove a placement. No new bound
on a(7) follows from either cover.

### Simultaneous face placement on all three axis pairs

**Reduction by hand.** Under ceiling 11, suppose every qualifying
31-point triple of 11-planes has normalized placement (0,0,1).
Take any two directions and all their 11-planes. With r rows and
c columns of these planes the deficit matrix has sum D ≥ 3(r+c)−23,
as in the union lemma. A 2 entry would qualify with every other
column, impossible. Three 1s in a row would give three qualifying
pairs, also impossible since only {0,1} and {5,6} are allowed.
Only rows at heights 0 and 6 may have two 1s. Thus D ≤ r+2 and,
by transposition, D ≤ c+2. Since r,c ≥ 5 we get r=c=5 and D=7.
Both remaining planes in each direction have size 10.

Endpoint rows each have two 1s and all three other rows have one.
The same holds for columns. Endpoint rows cannot pick the same pair
because column 1 or 5 would have two 1s. So each direction has high
heights 0,6,1,5,h with h in {2,3,4}. For aligned endpoints the
deficit pairs are (0,0),(0,1),(1,0),(6,6),(6,5),(5,6),(h,h')
with h,h' the extra high heights. The other option reverses the
endpoint matching, keeping the extra heights paired. This describes
every high-high line on all three projections.

Reversing an axis toggles its two incident matching bits and sends
its extra height to 6−h. The desired common bit is the XOR of all
three, so zero or two edges need toggling. In the latter case reverse
their common axis. Permute axes to sort h and
identify simultaneous reversal. Six height triples times two common
bits remain.

**Search.** [shell.cpp](shell.cpp) generates legal boards of size
11 with these five specified row counts and five column counts.
For each pair of x faces, look up both y faces matching their two
shared lines, then both z faces matching all four shared lines.
Every remaining high plane must match four face lines. Choose the
shortest such list and check the shared lines with all previously
chosen interior planes. All lookups include zeros. This necessary
test ignores the six low planes and all oblique lines.

The fast version indexes possible second y faces in bitsets. A bit
must have at least one supporting board for each of the five z
heights given the two x boards and first y board. This drops exactly
the four-face prefixes that cannot fit some required z board. The
Python checker [test_shell.py](test_shell.py) verifies all emitted
15-board matches by integer cross products, then tries every filling
of the eight uncovered cells of the right size. It checks sizes and
planarity of the six low planes. A plane-only survivor would still
need an oblique check.

    d=build/a7/cover
    for n in 3 4 5 7; do
        clang++ -std=c++17 -O3 -mcpu=native -DN=$n a7/shell.cpp -o $d/s$n
    done
    python3 -u -m a7.test_shell >$d/pilot.log 2>&1
    $d/s7 2 2 2 0 100000 >$d/aligned.log

**Validation.** Exact seed controls recover 2, 14, 4,898 sets, match
the side-five reference, find no 17, 29, 41, and trace the known 74.
Replayed every one of these 4,915 sets as singleton board domains
and rejected a one-bit corruption of each. Replay tests matching,
not the specialized 7-board filters. The initial unfiltered search
(log shell.log, first match per case, 60 s timeout at 2247) and
the optimized run agree on the complete 2220 case at every depth
from 7 to 15. Of 5,488,536 x pairs the initial run tried 3,677,672,709
four-face matches and 1,499,653,356 six-face matches in 50.5466 s.
The optimized pass tried 78,062,604 and 423,347,777 respectively
in 13.9454 s. Both reached 84 nodes at depth 14 and zero at 15.

**Pilot only.** First 110 x=0 boards per case, biased by board order.
3,070,980 x pairs, 39,129,096 four-face matches, 291,546,355 six-face
matches, 11 high-plane matches, zero fillings in 9.8242 s of solver
time. Node fields in logs are depths 2 through 15, including zeros
for depths 3 and 5 which the solver skips.

**Exhaustive result.** No ceiling-11 configuration of 75 legal in
every coordinate plane can have (0,0,1) as its sole qualifying
placement across all axes. All 12 cases finished, including the
11 run in a batch with three workers and a 120 s wall cap (81.524 s
elapsed, no timeouts). Including 2220, summed solver time 243.286 s.
64,421,984 x pairs, 1,470,531,196 supported quadruples,
9,999,606,995 shells, 2,768 depth-14 nodes and 221 matches.
Matches by case in order 222,223,224,233,234,333 were 0,5,8,0,2,0
aligned and 78,12,0,0,116,0 crossed. All zero fillings.
[check_shell.py](check_shell.py) independently reconstructed each
match cell by cell. 68 had 68 points, 153 had 69. Each already
contained a collinear triple before any filling, allowing all slopes.

    PYTHONPATH=. python3 build/a7/cover/batch.py >build/a7/cover/batch.log 2>&1
    python3 -m a7.check_shell >build/a7/cover/audit.log

To reproduce from tracked sources after compiling as above, use
the serial equivalent instead of the separate aligned and batch runs.

    python3 -u -m a7.test_shell 100000 >build/a7/cover/full.log 2>&1
    python3 -m a7.check_shell

The serial driver saves completed logs as aligned.log and runHHHF,
where F is 0 for aligned and 7 for crossed. Check for no LIMIT in
full.log. Logs are in build/a7/cover. Only the counting model forces
inclusion of (0,0,1) via a singleton witness. This result alone
cannot remove it from either optimized cover, since a configuration
could also have hits among placements omitted from that cover.
The raw cost of (0,0,1) is 16,421,503,757,664,996, under 1% of
the full cost. A higher-cost target is (2,1,4) at 59,292,713,407,209,402.
The same endpoint argument applies after permuting reversal pairs,
but board generation must use the actual heights. The costliest
singleton (2,2,4) uses a reversal-invariant pair and needs a
different classification of the other three high heights.

### Interior pairs and secants under ceiling 11

**Exact.** Four further placements cannot individually be the only
qualifying placement across all three projections. They are (2,0,2),
(2,0,4), (2,1,2), (2,1,4). Mixtures remain possible. These exclusions
use oblique lines.

For a singleton depth u and pair {u,v} up to reversal, with u,v in
distinct noncentral reversal pairs, rename heights 0,6,1,5 in the
face argument to u,6−u,v,6−v. This commutes with reversal and preserves
the line-count argument. Only the classification uses renaming.
Generate boards at their true heights. Sort the three remaining
choices of extra height and use the same 12 cases as before.

In [shell.cpp](shell.cpp) SECANTS=1 projects all lines between the
two selected x boards onto the two y and two z boards. The existing
proj table is checked against primitive steps in setup. The x planes
are distinct and projections omit both x heights, so any occupied
projected cell would give three distinct collinear points. No other
new pruning. The default still tests coordinate planes only.

    d=build/a7/interior
    mkdir -p $d
    for n in 7 3 4 5; do
        clang++ -std=c++17 -O3 -mcpu=native -DN=$n a7/shell.cpp -o $d/s$n
    done
    python3 -u -m a7.test_interior >$d/controls.log 2>&1
    $d/s7 0 0 0 0 3 2 5 >$d/base0
    python3 -u -m a7.test_interior 2 5 3 >$d/small.log
    python3 -u -m a7.test_interior 2 5 100 >$d/pilot.log
    for v in 5 1 0 6; do
        python3 -u -m a7.test_interior 2 $v 100000 >$d/full2$v.log
    done

**Controls.** Exact seed checks again give 2,14,4898, no 17,29,41,
side-five reference equality and the 74 trace. With secants, all
4915 singleton-domain replays passed and their one-bit errors failed.
These test matching separately from the specialized deficit filters.

**Pilot only.** First three x boards of 25-0000, 18,486 pairs.
Without secants 436,054 four-plane and 8,157,183 six-plane matches
in 0.3288 s. With secants 2,578 and 566 in 0.2541 s including setup.
The reduction in nodes is much larger than the time saving.

**Exhaustive.** All 48 DONE. No 15-board matches. Raw logs in
build/a7/interior/2V-HHHF-100000. Depth totals 2 through 15 were
876392874 0 25917035 0 22728868 45234 31654 10907 2136 642 18 0 0 0.

    v   x pairs     four planes  six planes  solver seconds
    0   179072754    1499629       871575     11.1036
    6   301007526    3092194      1347990     18.8361
    1   121265778    6077427      4097816      8.0576
    5   275046816   15247785     16411487     16.9573

**Pilot only, (2,2,4) remains open.** Added a separate mode for
v=6−u after those runs. Again r=c=5 and D=7. Both distinguished
rows must use both distinguished columns, so the 2 by 2 block is
all ones. Remaining deficits form a permutation on the three other
high heights. Allow any single deficit on each such triple in each
inner board. Matching shared lines enforces the permutations, avoiding
216 explicit branches. The first three arguments are now bitmasks
of extra heights. Independent reversals give six possible masks per
axis up to reflection and 56 unordered triples. Only sampled the six
diagonal cases. Recompiled into build/a7/mirror as above.

    d=build/a7/mirror
    SECANTS=1 python3 -u -c "from a7 import test_interior as t; t.root=t.Path('$d'); t.validate()" >$d/controls.log 2>&1
    SECANTS=1 $d/s7 0 0 0 0 100 2 5
    for t in 11 35 67 41 73 42; do
        SECANTS=1 $d/s7 $t $t $t 0 5 2 4 >$d/sample$t
    done

Same controls passed and 25-0000 repeated all pilot depth counts at
limit 100. Mirror mode has no independent specialized validation yet.
First five x boards each, in the order above, reached 494, 17284076,
4420791, 7921, 834, 631 shells in 0.2195, 1.2750, 0.6785, 0.2199,
0.2193, 0.2339 s. Logs include all depths. The two hardest samples
both leave x=3 low. Try checking existence of a 10-point middle board
avoiding all x-pair midpoints before matching y boards.

### Sole (2,2,4) with high central planes

**Exact.** Under ceiling 11, if (2,2,4) is the only qualifying
placement across the three projections, at least one central plane
has size 10. Equivalently the central sum in this case is at most 32.
This leaves 36 of 56 mask triples open.

Use the reversal-invariant classification above. Each axis has two
low planes of size 10 and five high planes of size 11. Reversal of
any one axis preserves the distinguished pair and permutes the
unrestricted bijections on the other three high heights. If height
3 is high, the representative extra masks are 11,41,42,73, giving
20 unordered triples with repetition. Generate the full inner board
domain separately for each axis, with no fixed bijection. Matching
requires all 15 high boards to agree on their shared lines.

REVERSE=1 includes SECANTS and adds a reciprocal check. For each
first y board p and each cell on either x board, tabulate all cells
on the second y board forming a triple with that x cell and some
point in p. The x cell must be off the two y planes. OR these masks
over both x boards and reject any second y board meeting the union.
Also skip the second z loop when the first z board is already banned.

    d=build/a7/reverse
    mkdir -p $d
    for n in 7 3 4 5; do
        clang++ -std=c++17 -O3 -mcpu=native -DN=$n a7/shell.cpp -o $d/s$n
    done
    python3 -u -m a7.test_mirror >$d/controls.log 2>&1
    for t in 35 67 11; do REVERSE=1 $d/s7 $t $t $t 0 5 2 4 >$d/sample$t; done
    for t in 11 41 73 42; do REVERSE=1 $d/s7 $t $t $t 0 200 2 4 >$d/pilot$t; done
    python3 -u -m a7.test_mirror 3 >$d/full.log 2>&1
    clang++ -std=c++17 -O3 -mcpu=native a7/check_mirror.cpp -o $d/check
    python3 -m a7.test_mirror audit

**Validation.** Controls run via equivalent test_interior.validate
with root set to build/a7/reverse and REVERSE=1. Exact counts 2,
14,4898 and zero at 17,29,41. Reference agreement at five. Known
74 trace passed. All 4915 replays and corrupted negatives passed.
The audit checks every single-point reverse table entry by integer
interpolation and verifies all 300 domain sizes by line sums using
the same legal-board enumerator. All 20 logs passed.

**Exhaustive.** Logs fullA-B-C, three workers. All cases exhausted
in 122.6615 summed solver seconds. Depths 2 through 15 total
704392960 0 2246563 0 1434133 65 63 18 0 0 0 0 0 0.
No partial assignment even reached ten planes.

**Pilots only.** At limit 5 the 35,67,11 diagonal cases had
1218827,354446,2 shells in 0.3828,0.3162,0.2240 s respectively.
For 35 the previous 17284076 shells took 1.2750 s. Setup is included.
The 200-board pilots on the four central masks took 0.36–0.46 s each.
No extrapolation to the low-centre cases is used for proof.

The preliminary midpoint experiment was discarded as too slow.
Temporary patch build/a7/mid/pilot.patch against fe8dce1, compiled
as above for n=7. MIDDLE=1 build/a7/mid/s7 T T T 0 1 2 4 for T
35,67,11 tested 13189,12784,5967 x pairs and rejected 6448,7879,4
by asking for a legal central board avoiding x midpoints. For a low
central board it required two points on each low-low line, since
the high-high and two high-low blocks account for 7+8+8 deficits.
Reached 1453448,658675,4 shells in 5.2705,3.7907,0.2125 s.
This timing experiment was not validated or used for any exclusion.

### Sole (2,2,4) with exactly one low central plane

Same ceiling-11 and sole-placement hypotheses as above. A central
plane is low when it holds 10 points. The two extra masks without
the middle bit, 35 and 67, are the two possible types up to reversal.
Put the one low central plane on the x axis. The remaining two axes
give an unordered pair from 11,41,42,73, hence 20 cases. The solver
is unchanged from 6e22a74. The driver and domain audit now handle
both low and high masks.

**Order pilot only.** For the first 80 x boards, masks 35 11 11
in that order and the two other positions of 35 took 0.3667, 0.3599,
0.4290 s, reaching 100973, 14723, 14526 shells. Low x minimizes the
x pair count and gave a similar sample time to low y. For two low
planes, 35 35 11, 35 11 35, 11 35 35 took 0.6004, 0.7417, 0.7570 s,
reaching 1680991, 1778683, 676646 shells. No two-low conclusion.
Logs in build/a7/mixed/orders.log with counts by depth.

    d=build/a7/mixed
    mkdir -p $d
    cp build/a7/reverse/s7 $d/s7
    # For each mask triple A B C above
    REVERSE=1 $d/s7 A B C 0 80 2 4
    clang++ -std=c++17 -O3 -mcpu=native a7/check_mirror.cpp -o $d/check
    python3 -u -m a7.test_mirror >$d/controls.log 2>&1
    python3 -m a7.test_mirror audit
    python3 -u -m a7.test_mirror 3 1 >$d/full.log 2>&1
    python3 -m a7.test_mirror audit 1

**Exact.** All 20 cases finished with no matches. Logs fullA-B-C.
Three workers, 279.5751 summed solver seconds, depth totals 2–15
711556950 0 43862660 0 233295532 13115 11234 10282 3643 178 2 0 0 0.
The separate line-sum audit checked all 300 domain sizes and the
pair and terminal counts. Previous 20 logs passed their audit again.
Controls repeated 2,14,4898 and no 17,29,41 plus the 74 replay.

Together with the three-high result, at least two central planes
must have size 10 under these hypotheses, so their three sizes sum
to at most 31. The 12 two-low and 4 three-low cases remain open.

### Sole (2,2,4) with two or three low central planes

**Two low, exact.** Use an unordered pair from 35 and 67 on x,y,
and any of 11,41,42,73 on z. These 12 cases used the existing
REVERSE=1 executable from the previous mixed batch, four workers
and a 240 s cap per case. Every run finished, including all
1,004,389,500 pairs. Depth totals 2 to 15 in 598.9129 summed solver
seconds (build/a7/mixed/two.log and fullA-B-C) were
1004389500 0 247025641 0 4040036727 469145 435006 305051 81364 19439 917 40 48 0.
The domain and completion audit passed. Thus if this placement
alone qualifies under ceiling 11, all central planes must have 10.

    python3 -u -m a7.test_mirror 4 2 >build/a7/mixed/two.log 2>&1
    python3 -m a7.test_mirror audit 2

**Three low.** The last four cases are the unordered triples from
35 and 67. PACKED=1 groups y boards by the two required x lines.
For each cell store a bitset of boards containing it. OR the sets
for every cell blocked by the x pair to delete those boards in bulk.
With REVERSE=1 also project secants through the two y boards into
both z planes. A projected point is accepted as a ban only off
both y planes, exactly as in the x pair check.

    d=build/a7/packed
    mkdir -p $d
    for n in 7 3 4 5; do
        clang++ -std=c++17 -O3 -mcpu=native -DN=$n a7/shell.cpp -o $d/s$n
    done
    clang++ -std=c++17 -O3 -mcpu=native a7/check_mirror.cpp -o $d/check
    PACKED=1 python3 -u -m a7.test_mirror >$d/controls.log 2>&1
    python3 -u -m a7.test_mirror 4 3 >$d/three.log 2>&1
    python3 -m a7.test_mirror audit 3

**Controls.** Seed controls 2,14,4898 and none at 17,29,41,
side-five reference equality and known 74. Packed matching passed
all 4915 replays and their corrupted negatives. The audit directly
checks both projection tables by integer interpolation for every
possible input triple. It also checks the packed filter for no ban
and every single banned cell on every outer domain, including the
final partial word of each group. Unions follow by bitwise OR.

**Pilots only.** For T=35,67 use REVERSE=1 with arguments
T T T 0 40 2 4. Baseline logs build/a7/mixed/oldT, bitset-only
intermediate build/a7/packed/newT and final build/a7/packed/yzT.
The latter two used PACKED=1. Baseline and bitsets agreed at every
depth, reaching 18783539 and 4303856 shells in 1.1231/1.0428 and
0.9426/0.8029 s respectively. Adding y secants reduced those counts
to 368565 and 62885 in 0.8063 and 0.8023 s. Setup and concurrent
runs affect timings.

**Three low, exact.** All four processes finished within the 600 s
individual cap, four workers, 656.0564 summed solver seconds.
Depths 2 through 15 in build/a7/packed/fullA-B-C total
670565874 0 843826115 0 422777675 1077495 929796 594889 161639 27705 2922 146 8 4.
The original driver asserted zero terminal matches after writing
each log, so three.log reports an assertion for 35-35-35. All four
complete logs were retained. The updated driver reconstructs each
match cell by cell, requires agreement on all overlaps and checks
for a collinear triple with verify.collinear. See three-audit.log.
The two 70-point matches contain (0,0,0),(1,1,1),(4,4,4). The two
69-point matches contain (0,0,0),(1,1,1),(5,5,5). None can extend.
Re-audited the 20+20+12+4 logs with the updated driver.

    for l in 0 1 2 3; do python3 -m a7.test_mirror audit $l; done

**Consequence.** Under ceiling 11 the sole placement (2,2,4) is
impossible. This is the sixth individual sole placement excluded.

### A 40-placement cover allowing a choice of axes

**Exact.** Remove bit 0x800000000 for (2,2,4) from the 41-placement
cost optimum. The smaller list misses 126 trimmed tables, but the
complete hit mask of each is exactly that bit. This includes pairs
with different high heights. Repeated the original 38 and 41 checks
and reproduced the 5371 short masks byte for byte.

    d=build/a7/packed
    clang++ -std=c++17 -O3 -mcpu=native a7/cover.cpp -o $d/cover
    $d/cover 0xab57ff7ff7ff 0x800000000
    $d/cover 0xab57ff7ff7ff  # expected failure, 126 misses
    $d/cover 0xab5fff7ff7ff
    $d/cover 0x4c7fff7ff5bf

The exception pass took 0.3585 s for 1379200 matrices and
107577600 placements. Repeated test_cover with root redirected to
build/a7/packed and c3,c4,c5,c7 copied from build/a7/cover.
See cover-test.log, 3.258 s after controls. To reproduce with
default paths rebuild cover in build/a7/cover and run
python3 -m a7.test_cover.

Why trimming works here: if an actual qualifying union outside
(2,2,4) exists, select five high planes on each axis of its projection
including that union. The resulting 5 by 5 deficit matrix has sum
at least seven by the same intersection bound using 55+55 points
and at most eight outside both families. Keep two deficit units
witnessing that union and any five others. Every hit after trimming
was present before trimming. This table cannot be one of the 126,
so the reduced list hits the original projection. The sole-placement
exclusion guarantees such a union on at least one axis pair.

Thus with free choice of axes, 40 placements suffice at raw catalogue
cost 1364719972346273780 instead of 1455970737359219144, saving
28.205% over all 48. This is a count before cross-plane tests.
No runtime gain or optimality in the geometric model is claimed.

## Global shortage from a fixed prefix (CC_GLOBAL.md, negative pilot)

Question: once a prefix S is fixed, does one LP over all free cells,
paid for in all 21 coordinate planes at once, kill nodes a branching
level earlier? Variables v ∈ [0,1] on the free cells V; target R = goal − |S|.

* M1: plane caps of all 21 planes, plus the residual capacity 2 − |L∩S|
  of every geometric line L. A line with one fixed point is a clique,
  so all conflict-graph edges are included.
* M2: M1 plus triangles of the conflict graph whose edges lie on three
  different lines, extended greedily to cliques (all if ≤ 20,000, then
  separation for up to five rounds).
* M13: M1 plus complete board distributions in every plane whose list
  of boards (fixed points included, sizes max(fixed, c − s)..c) has at
  most 512 entries.
* M123: everything.

Code. `budget.cpp -DSNAP` with `SNAP=file` appends a SNAP line (S, free,
caps, depth, slack, parent, Knuth weight, fanout) for every adaptive
node that passes test and has children, plus a TIME line for every
adaptive node. It only reads state. [global.cpp](global.cpp) gives exact
caps and board lists. [global_lp.py](global_lp.py) runs GLOP from the
project .venv (ortools). [global_report.py](global_report.py) weights
each probe by stratum width / samples × Knuth weight and counts only
the topmost cut on each path.

Exact controls. With the dump on, the n=3,4,5 controls pass, and node
counts are identical to build/a7/ties3/control3. Known completions
satisfy every model constraint and appear in every complete list:
* the saved 74 at all 6 trace prefixes, goal 74;
* 128 traced sets of 40 at n=5, 512 prefixes;
* every traced set at n=3 and n=4.

The trace script was scratch: run b{n} with goal, M and J, then rerun
each SET with TRACE_SET=1 and SNAP, then run lists{n} and global_lp.py
with --set.

    d=build/a7/global; export TIES=3 PRUNE=1 SPLIT=8
    for n in 3 4 5 7; do clang++ -O3 -std=c++17 -mcpu=native -pthread -DREUSE -DSNAP -DN=$n a7/budget.cpp -o $d/b$n; done
    clang++ -O3 -std=c++17 -mcpu=native -pthread a7/global.cpp -o $d/lists
    for seed in 89 97 101; do for j in 0 1; do f=$d/s$seed-$j
      SNAP=$f.snap $d/b7 75 12 $j 8 $seed > $d/p$seed-$j
      $d/lists < $f.snap > $f.lists
      PYTHONPATH=. .venv/bin/python a7/global_lp.py 7 $f.snap $f.lists > $d/lp$seed-$j.log
      python3 a7/global_report.py $d/p$seed-$j $f.snap $d/lp$seed-$j.log
    done; done

Sampling took 0.4–1.9 s per run and produced 61–197 snapshots. Every
snapshot has five or six open x planes, and no sampled path survives
past depth 3. All snapshots were evaluated; none was censored. The LP
pilot took about 15 s per seed.

**Sampling only.** Each entry gives the weighted fraction of child work
cut by M1 / M123, then the share of branch time saved by M123. Seed 89
was the tuning seed; 97 and 101 were held out.

| Seed | J=0 | J=1 |
|---|---|---|
| 89 | 0.62 / 0.74, time 0.75 | 0.21 / 0.28, time 0.25 |
| 97 | 0.61 / 0.63, time 0.81 | 0.16 / 0.26, time 0.31 |
| 101 | 0.51 / 0.66, time 0.65 | 0.06 / 0.11, time 0.07 |

* **No depth-1 node was cut** (0 of 30–49 per run). There the LP only
  restates the plane caps (optimum R + slack). All cuts are at depth 2,
  on nodes whose children all die at depth 3.
* **Line caps alone (M1) give most of the cut.** Distributions added
  nearly nothing. Only 4 cuts over all runs needed both cliques and
  distributions.
* **Truncation is not the cause.** Most early lists exceed 512 boards.
  On the 8 costliest uncut J=1 nodes of each held-out seed, raising the
  limit to 4096 newly cut 1 of 16.
* **The LP costs far more than it saves.** Python/GLOP LP time was 19–243×
  the whole weighted branch time.

**Gate: fails.** J=1 carries 10–70× the time of J=0 and stays below 50%
on both held-out seeds (0.26 and 0.11). No integer certificate was
attempted, and no fast version was built. Not pursued.

### Where the LP bound comes from (dual study, sampling only)

[global_dual.py](global_dual.py) re-solves M2 at every snapshot of all
six runs above. It splits the dual objective by constraint family and
measures the bound with each family of plane caps removed. Values are
the LP optimum minus R; negative means a cut.

| Depth | Nodes | Full | No x caps | Lines and cliques only | Fractional cells |
|---|---:|---:|---:|---:|---:|
| 1 | 236 | +2 (0..6) | +6 (2.4..6) | +9.3 (3.2..13.1) | 165 of about 220 |
| 2 | 526 | −1.9 (−6.1..3.1) | −1.4 | −1.1 (−6.1..4.6) | 116 |

* At depth 1, 87–98% of the dual weight is on x plane caps, and the bound
  equals R + slack.
* At depth 2 the weight spreads out: axis lines 25%, x caps 19%, face
  lines 18%, cliques 12%, the rest spread over other line families.
* Line weights alone close about 10 units of gap per fixed plane.

**A fixed weighting fails.** [global_static.py](global_static.py) takes
three optimal duals of each depth-1 parent: lines only, without x caps,
and everything. It applies each unchanged to the parent's depth-2 children.
Charging each new point its coverage keeps the dual valid, so a child is
cut when the bound falls below its R. Result: 0 of 526 children cut by
any of the three, against 456 cut by re-solving. The shortage at depth 2
comes from the new secants deleting free cells. That effect is quadratic
in the chosen points. No linear potential computed at the parent captures
it, which answers one form of open question 7.1 negatively.

### Cheap direction counts (negative) and the value of a central bound

**Direction counts (sampling only).** [global_direction.py](global_direction.py).
For each of the primitive directions with steps up to 3, the lines of
that direction partition the cube. Summing min(residual cap, free cells)
over those lines bounds the new points. On the 526 depth-2 snapshots:
* the best single direction leaves a median gap of +14, against −1.9
  for the LP;
* the best average of two directions cuts nothing either;
* the best direction is almost always an axis (474 of 526 use z).

The LP needs nearly every line direction at once. No counting shortcut
reproduces its cuts.

**What a sharper central bound would buy (hypothetical caps, sampling
only).** `CENTRAL=k` in pp::test caps the three central planes together
at k. Only k=38 is proven. Runs used b7 75 12 J 32 seed, seeds 97 and
101, with TIES=3 PRUNE=1 SPLIT=8, via `python3 -m a7.budget_report`.
Logs are in build/a7/global/central.

| k | J=0 nodes | J=0 time | J=1 nodes | J=1 time |
|---|---:|---:|---:|---:|
| off | 1.31e16 | 4.02e10 | 9.95e16 | 5.16e11 |
| 38 | 1.31e16 | 3.90e10 | 9.95e16 | 5.13e11 |
| 30 | 1.31e16 | 3.87e10 | 9.98e16 | 5.98e11 |
| 26 | 1.23e16 | 3.94e10 | 9.80e16 | 5.22e11 |
| 22 | 9.29e15 | 2.55e10 | 8.37e16 | 4.66e11 |

Even k=22 removes about 30% of nodes at J=0 and 16% at J=1. Time
differences at k ≥ 26 are sampling noise. Proving a sharper central
bound (open question 7.2) would not make the M=12 search affordable.
**Lesson:** a structural theorem pays only if it constrains a node
with two or three planes fixed. Global sums bind only near the leaves.

### What plane-size structure would buy at M=12 (hypothetical caps, sampling only)

budget.cpp reads unproven caps from the environment, used only for
value-of-information pilots: HX caps the x planes other than B, HY the
y planes other than F, and HZ the z planes. With these unset, the
controls are unchanged, with node counts identical to ties3/control3.
Runs used b7 75 12 J 32 seed, seeds 97 and 101, TIES=3 PRUNE=1 SPLIT=8.
Logs are in build/a7/global/hyp.

| Hypothesis | J=0 nodes | J=0 time | J=1 nodes | J=1 time |
|---|---:|---:|---:|---:|
| none | 1.31e16 | 3.74e10 | 9.95e16 | 5.12e11 |
| HX=11 (B is the only 12 among x planes) | 5.73e15 | 2.67e10 | 5.24e16 | 2.53e11 |
| HY=11 (F is the only 12 among y planes) | 1.31e16 | 3.77e10 | 9.85e16 | 5.60e11 |
| HZ=11 (no 12 among z planes) | 1.28e16 | 3.61e10 | 9.81e16 | 5.14e11 |
| all three | 5.73e15 | 2.87e10 | 5.24e16 | 2.42e11 |

HX=10 or HY=10 excludes every start by arithmetic alone (12 + 6×10 < 75).

Even the strongest of these unproven caps saves about 2×. The M=12
estimate is about 5e11 CPU-seconds at J=1, roughly 16,000 CPU-years,
so the gap is about four orders of magnitude. No theorem about how
many planes reach 12 can close it. The saved 74 has two or three 12s
per direction, so these caps are not even plausible for large sets.

## Sibling nogoods at depth 1 (negative pilot, sampling only)

Question: do the many sibling boards of an expensive depth-1 node die
for shared small reasons, so that one learned explanation kills many?

[nogood.cpp](nogood.cpp) reads depth-1 SNAP lines. budget.cpp now has a
`BUDGET_LIBRARY` guard around main, so it can be included; nothing else
changed. For each parent the tool:
* rebuilds the node, and checks that the recomputed free cells, caps and
  fanout equal the snapshot;
* regenerates the children with the unchanged adaptive branch;
* tests each child with a copy of pp::test that records the failing
  plane and the shortage (cross-checked against pp::test, 0 mismatches).

Families are the bands of Choices: one plane h, one size v, one
pre-selection node.

Oracle for a subset C of a board's new points: take the band's node, add
C to plane h, leave h open with cap v (closed only if it then holds v
points), and rerun test. test is monotone in the fixed points, so a
rejection holds for every sibling containing C. Explanations are
minimized greedily in three deletion orders (cell index, random, and
ascending blocking count). Online learning processes each family in the
original order, skipping boards whose bitset-index kill mask is set.
`LOOKAHEAD=k` adds a one-level oracle: test fails, or every child of the
complete adaptive branch of the rebuilt node fails test.

The frozen sample is the 10 largest-fanout depth-1 parents from each of
build/a7/global/s89-1, s97-1, s101-1 and s89-0, in
build/a7/nogood/parents-*.snap.

    d=build/a7/nogood; export PRUNE=1 TIES=3
    clang++ -O3 -std=c++17 -mcpu=native -pthread -DREUSE a7/nogood.cpp -o $d/ng7
    CHECK=1 $d/ng7 12 500 1 < $d/parents-s89-1.snap > $d/phase1-s89-1.log
    LOOKAHEAD=20 PASSBRANCH=0 $d/ng7 12 20 1 < $d/parents-s89-1.snap > $d/look-s89-1.log

Each run of 10 parents took about 1–2 minutes.

**Sampling only, M=12.** Totals per run of 10 parents. "Skipped" is
online learning from immediate failures. Explanation sizes are the best
of three orders over 500 failures per parent.

| Run | Children | Pass test | Skipped | Explanation ≤5 / ≤6 | Child tests | Passing children's branches |
|---|---:|---:|---:|---:|---:|---:|
| 89, J=1 | 2,104,916 | 95.6% | 3.3% | about 23% / 50% | 10.1 s | about 404 s |
| 97, J=1 | 2,004,524 | 94.4% | 4.1% | about 20% / 47% | 9.7 s | about 450 s |
| 101, J=1 | 2,197,416 | 96.3% | 2.5% | about 17% / 42% | 11.3 s | about 494 s |
| 89, J=0 | 1,177,788 | 86.7% | 10.0% | about 35% / 61% | 5.0 s | about 67 s |

* Boards have 10–11 points, of which about 8.6 are new. Minimized
  explanations peak at 6–7 points. The three orders give the same mean.
* Each explanation takes about 27 oracle calls and about 0.1 ms.
* All immediate failures are explained, since the oracle on the full
  board equals test.
* The online pass spends more capacity calls than it avoids, because
  extraction costs more than the tests it skips.
* The optimistic union of 500 sampled explanations covers 26–63% of the
  *failures*, which are only 4–13% of the children.

**One level of lookahead (small sample, 200 passing children per seed
on seeds 89 and 101).** 75–90% die at the next level. Every minimized
explanation is the whole new part of the board (8–11 points) and kills
only itself. This is structural. With one point removed, plane h is one
short, the original board reappears among the rebuilt node's children,
and it passes test. A one-level oracle therefore can never reject a
proper subset. Shrinking explanations would need two or more levels,
at roughly 100× the cost per level.

**Validation (exact).**
* The n=3,4,5 controls of the rebuilt budget build are identical to
  ties3/control3, and the 74 trace has one match at each step.
* On 512 traced n=5 prefixes with known completions and the 6 prefixes
  of the 74, CHECK=1 found 0 mismatches with pp::test and 0 killed
  boards that pass test. So no learned explanation killed a completable
  sibling.

**Gate: fails** (below 30% candidate coverage at M=12, J=1). Siblings
mostly survive test and die one level later. Their deaths do not
decompose into small shared subsets under the existing bounds, so there
are no families to eliminate together. Phases 2–3 were not pursued
beyond the measurements above, and no online version was built.

## Which ceiling-11 exclusion to prove next (cover payoff, exact counting model)

[cover_payoff.py](cover_payoff.py) with build/a7/rank/cover (a fresh
build of cover.cpp). T(X) denotes a hypothetical theorem: no ceiling-11
75 has all its qualifying placements, over all three axis pairs, inside
X. Only T({p}) is proven, for the six sole placements (0,0,1), (2,0,2),
(2,0,4), (2,1,2), (2,1,4) and (2,2,4).

Given T(X), an omitted set O is sound when every trimmed table whose
hit mask lies inside O also lies inside X. The argument is the one in
"A 40-placement cover": a real union outside X gives a trimmed table
containing it. Optimize over the 5,371 short witness masks, then check
the optimum on all 107,577,600 tables; "verified" means that check passed.

**Omitting two sole-excluded placements together is not justified.** A
75 could have e1 as its only placement on one axis pair and e2 on
another, so neither would be sole across all axes. The 40-cover omits
just (2,2,4), which is sound.

**Dropping one placement from the 40-cover** (each run took 0.4 s).
Every one of the 40 has blocking tables: hit masks that the cover meets
only at p but that also contain omitted placements. Counts range from
129 (for (0,1,2), (0,1,4), (1,0,2), (1,0,4)) to 10,022 (for (2,2,3)).
No placement can leave the cover via a sole exclusion alone.
Logs are in build/a7/rank/drop*.

**Cost of the best cover, as a fraction of all 48 placements' raw cost.**

| Hypothesis | Kept | Cost | Verified |
|---|---:|---:|---|
| none | 41 | 0.7660 | yes |
| T({(2,2,4)}), proven | 40 | 0.7179 | yes |
| T({p}) for each of the other five, proven | 41 | 0.7660 | yes |
| T(E), all mixtures of the six (unproven) | 40 | 0.7179 | yes |
| T(E ∪ {q}) for any further q (unproven) | 40 | 0.7179 | yes |
| T(every placement with single height 2) | 36 | 0.6647 | yes |
| T(every placement with single height 3) | 36 | 0.6055 | yes |
| T(every placement with a fixed pair), each pair | 40–41 | ≥0.7179 | yes |
| T(single height 0 or 1, or E plus all height 0) | 34–37 | – | no |

Short-mask optima that fail the full check are optimistic, so their
costs are omitted.

**Conclusion.** Sole and small-set exclusions have plateaued. Even all
mixtures of the six proven placements, or any single extra placement,
leave the cover at 40 and 71.8% of the raw cost. The cover is now
bound by tables with two or three placements among the other
placements. The best structured hypothesis tried, a whole height class
(12 placements), would save another 15% of a catalogue of about 1e18
raw board triples. This counting route cannot bring ceiling 11 within
exhaustive reach; it would need conditions that also cut those triples.

## Large-neighbourhood search around the saved 74 and 73 (sampling, constructive)

[lns.py](lns.py) runs CP-SAT from the project .venv. Each step frees a
structured region of about 60–130 cells and keeps the rest of the set
fixed. Region types:
* two adjacent planes;
* three planes in any directions;
* a sub-box;
* a cube of radius 2 around a point;
* two parity classes;
* a plane plus the cells near 12 random points.

The solver finds the most points the region can take, with no three
collinear together with the fixed points. Each region is limited to 20 s
on one core. Count dominates the random tie-breaking weights, which
exceed 99 × the region size. Equal moves walk the plateau. `DOWN=p`
drops a random point with probability p and forbids its cell for 10
steps. Every accepted set is rechecked with verify.check. `CATALOG=file`
saves each new class of size ≥ 73 visited, up to cube symmetry.

Controls from greedy starts, 120 s, 4 walks each:
* n=5 reached the optimum 40 in 2 of 4 walks;
* n=6 reached only 51–54, against 64, with or without kicks.

So the walk is weak from scratch on larger cubes. At n=7 it is used only
near known large sets.

    d=build/a7/lns
    DOWN=0.2 PYTHONPATH=. .venv/bin/python a7/lns.py 7 SEEDFILE 75 900 RNG $d/found7.txt
    CATALOG=$d/classes-$i.txt DOWN=0.2 PYTHONPATH=. .venv/bin/python a7/lns.py 7 SEEDFILE 75 900 RNG $d/found7.txt

Seeds were results/n7.txt, build/hollow_n7_74.txt, build/cheat_n7_74.txt
and build/cheat_n7_73.txt. All three 74 seeds are the same class.

* **Pilot without kicks.** From the 74, the exact optimum of 33 of 33
  regions was the 74 itself. No equal alternative existed, so the 74 is
  locally rigid at this scale.
* **Run 1.** Six walks on the 74 seeds, 15 minutes each. Two further walks
  died at start because zsh arrays are 1-indexed. 2,576 region solves,
  90% proven optimal; best 74.
* **Run 2.** Eight walks, two per seed, 15 minutes each, 3,469 solves.
  The 74 walks topped out at 74 and the 73 walks at 73.
* **No set of 75 was found.**

**Catalogue (run 2).** One 74 class (the saved one) and 56 classes of 73.
Of the 73s:
* 42 are the 74 minus a point.
* 7 differ from the 74 in three cells (two removed, one added). Two of
  these have largest plane 12, a 73 without a 13-plane.
* 7 come from the 73 seed and differ from every image of the 74 in
  87–95 cells. All have largest plane 13.

None contains the centre. The 14 nontrivial classes are in
build/a7/lns/new73.txt. They have not been compared with the 47 earlier
classes, whose file was not located.

## Cost by target and largest plane (sampling only)

Knuth estimates with the unchanged adaptive search, for every target
from 84 down to 75. Build and run from the root (about 40 minutes):

    mkdir -p build/a7/frontier
    clang++ -O3 -std=c++17 -mcpu=native -pthread -DREUSE -DN=7 a7/budget.cpp -o build/a7/frontier/b7
    export TIES=3 PRUNE=1 SPLIT=8
    build/a7/frontier/b7 GOAL M J 32 SEED > build/a7/frontier/p-GOAL-M-J-SEED
    python3 a7/frontier_report.py build/a7/frontier

All M from ⌈goal/7⌉ to 14, J = 0–3, seeds 89 and 97. Each cell gives
budget-mode branch time summed over J, in CPU-years (seed 89 / seed 97).
LNS walks shared the machine during part of the 75–78 runs.

| Target | M=11 | M=12 | M=13 | M=14 | Total |
|---|---:|---:|---:|---:|---:|
| 84 | – | 0.0034 / 0.0027 | 0.0016 | 0.00004 | 0.005 |
| 82 | – | 0.15 / 0.08 | 0.02–0.03 | 0.0004 | 0.11–0.17 |
| 80 | – | 4.8 / 8.3 | 0.6–0.7 | 0.006 | 5.4–8.9 |
| 78 | – | 397 / 202 | 20–22 | 0.2 | 222–420 |
| 77 | 26 | 900 | 87 | 0.5–0.8 | 1,010 |
| 76 | 524 / 284 | 3,260 / 4,800 | 366–411 | 3–4 | 4,200–5,450 |
| 75 | 3,530 / 2,310 | 20,700 / 23,600 | 2,250–2,380 | 13 | 26,500–28,300 |

The largest single probe supplied up to 62–66% of a cell (84 and 78 at
M=12). Each cell may be off by a few times.

* **Upper bounds are cheap down to about 82.** Excluding 84 is about
  40 CPU-hours, 82 a few days on this machine, 80 about 7 CPU-years.
  Every two points cost 30–50× more.
* **At 75, M=12 is 80% of the total.** M=14 (13 CPU-years) and M=13
  (about 2,300) are far below the earlier perpplane estimates (400 and
  70,000), so adaptive branching helps much more there than the M=14
  pilots showed.
* **Ceiling 11 is not cheap with this search.** M=11 at 75 is about
  3,000 CPU-years, only about 7× below M=12. The "30 CPU-years" for the
  earlier central-triple tools in WRITEUP section 6 has no measurement
  behind it in this notebook.

## Ideas tested and dropped (19 Dec)

* **Forced cells.** Intersecting all boards that still meet the slack
  forces nothing while the slack is at least 1: a top board above the
  floor stays admissible after deleting any optional cell. JOINT=32,
  a stronger lookahead, saved 0.2% of nodes (above).
* **Splitting M=12 by the number of 12-planes.** With k twelves in a
  direction the other planes are short of all-11 by exactly 2+k. But
  allowing one 12 per direction saves only 2× (hypothetical caps above),
  and M=11 itself costs 3,000 CPU-years here, so rigidity does not make
  pieces cheap. Viable only if the central-triple tools beat budget.cpp
  by about 100× on rigid cases, which is unmeasured.
* **Oblique-plane capacities.** Covered by the region-bound obstruction:
  a planar section of m cells holds about 2m/7 > 0.219m points, so the
  uniform fractional 75 satisfies every such inequality.
* **Meet in the middle over half cubes.** Cross-half compatibility is two
  forbidden masks, but the half catalogue is about 10²¹ (parallel planes
  barely interact) and the join is orthogonal vectors.
* **Secant coverage moments.** On the real 74 (exact): 2,701 pairs cover
  all 269 empty cells with Σm = 1,635 and Σm² = 11,009. Cauchy–Schwarz
  gives only 243 covered cells against the true 269.
* **Blocking obligations from maximality.** Sound (a maximum set of size
  75–84 would be inclusion-maximal), but slack. Fixing the first 2, 3,
  4 x planes of the 74 leaves 8, 4, 0 unblocked empty cells in them
  against 54, 44, 31 points to come. Every empty cell of the 74 is
  blocked by at least two pairs.
* **Literature.** No exact a(7) anywhere. Heule–Scheucher's empty
  hexagon (h(6)=30, about 17,300 CPU-hours of SAT) owes its success to
  the encoding. Kudriashov's SAT for n ≤ 6 is about 3,000–10,000× slower
  than rectangles.cpp at n=5 even when split (PRIOR.md). Looney et al.
  (arXiv 2608.06432) split Chvátal's conjecture on set inclusion with
  isomorph banning: about 38× over plain SCIP, but it relies on 8!
  relabelings, while the cube has 48 symmetries and budget.cpp already
  branches on whole boards.

## LNS from the other 73s (sampling, constructive)

Same lns.py, 15 minutes per walk, DOWN=0.2, logs and catalogues in
build/a7/lns12. Seeds are classes 3 and 6 (largest plane 12) and
7, 8, 10, 11 (the far family) of build/a7/lns/new73.txt.

* **From the two 73s without a 13-plane:** four walks, about 1,700
  region solves. All reached 74, always the saved class. Those seeds are
  three cells from the 74. All 47 classes of 73 visited were already in
  the catalogue.
* **From the far family:** four walks, 1,089 solves, 913 proven optimal.
  Best 73 in every walk; 14 classes of 73 visited, 7 of them new.
* **No 75 and no second 74.** The catalogue now holds one 74 and 63
  classes of 73, in two groups: the 74's neighbourhood and a far family
  of at least 14 classes that never reached 74.

## Switching the branching axis after F and B (negative pilot)

**Local measurement.** axis_pilot.cpp replays positive-fanout SNAP
records from the global experiment. It rotates the fixed cells and
free masks, recalculates transverse capacities and counts all branches
on each axis separately using partialS at depth 1. Every x count
matched the snapshot. The summed minima use perfect hindsight for
immediate fanout only. Unweighted samples, no subtree inference.

    J depth prefixes        x          y         z       minimum
    1   1       144    13831061   16552102   2104881    2013838
    1   2       421      113117     138437     59813      22871
    0   1        92     3902073    7183261   1146232     971731
    0   2       105        6401      38842     18505       3286

**Method.** -DAXES compares the original adaptive x mode in the first
probe column to a fresh choice of axis at each node in the second.
Exact runs use the new mode. The default build keeps its previous
behavior. Keep fixed points in x coordinates. Closed y and z planes
permanently forbid all their remaining cells. Carry the three axes'
upper bounds through each move, including earlier misses in a band.
On each axis the existing branch rule exhausts its slack by either
attaining a cap or lowering it by one. Any completion must belong to
a band before slack is exhausted. The axis choice affects ordering
only. If any axis closes, all cells are determined. Check all caps
and verify the final set. Use this build separately from other
experimental modes such as SEEDS, SNAP, JOINT and AFFINE.

Raw scores sum the old size estimates across bands. PER_POINT
divides log(1+score) by the predicted mean number of new points
(floored at one). PARALLEL_ONLY permits axes with an existing closed
plane, which here means x or y. All environment switches use presence.

    d=build/a7/switch
    mkdir -p $d
    clang++ -O3 -std=c++17 -mcpu=native -DREUSE a7/axis_pilot.cpp -o $d/pilot
    for j in 1 0; do for s in 89 97 101; do
        $d/pilot <build/a7/global/s$s-$j.snap >$d/a$s-$j
    done; done
    for n in 3 4 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -DREUSE -DAXES -DN=$n a7/budget.cpp -o $d/b$n
    done
    export PRUNE=1 TIES=3 SPLIT=8
    for m in raw norm parallel both; do
        unset PER_POINT PARALLEL_ONLY
        case $m in norm|both) export PER_POINT=1;; esac
        case $m in parallel|both) export PARALLEL_ONLY=1;; esac
        sed "s|build/a7/budget|$d|g; /        graph(n,sets)/d" a7/test_budget.py | python3 - >$d/control-$m 2>$d/check-$m.log
        for s in 89 97 101; do
            f=$d/$m-$s-1
            $d/b7 75 12 1 64 $s >$f 2>$f.err
        done
    done
    python3 -m a7.axis_report >$d/report

**Exact controls.** Each variant found 2,14,4898 sets with side-five
reference equality, no 17,29,41 and exactly one matching child at
each step of the 74 trace. Raw and norm needed 17 decisions on the
74, parallel and both 11, original x only 6. Disregard preliminary
all-* and control logs from before the final transverse closure
x-cap guard. The original build also compiled and reproduced 255354
nodes at 41, M=9, J=0.

**Knuth estimates only.** M=12 J=1, 1344 paired starts per variant.
Exact side-five node counts then estimated side-seven tree nodes
and branch seconds. Same x baseline node estimate 1.069e17.

    mode       nodes40   nodes41    nodes75   x seconds   switch seconds
    raw        6415813    779764    4.851e17   5.743e11     3.382e12
    norm       6171181    770245    2.753e17   5.418e11     2.055e12
    parallel   8384128   1082990    2.198e17   6.459e11     1.165e12
    both       8216090   1068894    1.462e17   6.226e11     8.940e11

Largest single probe shares 3.4–13.3%. No variant clears a 3x
improvement gate. Smaller immediate fanout can mean deciding fewer
fresh cells and requiring more steps. Keep x adaptive as default.

## Erasing projection counts (fixed inputs, 19 Dec)

Counts xy, xz, yz are the numbers on the corresponding axis lines.
partial_view.cpp fixes xy and xz, using two_views.cpp for the x
domains and a mask of known yz totals. For each yz cell count
supporting remaining planes. Fewer than the outstanding demand kills
the prefix. Equality forces the cell on every supporting plane.
Mode 0 checks coordinate planes only and 2 includes all slopes.

    d=build/a7/partial
    mkdir -p $d
    for n in 3 4 5 7; do
        clang++ -std=c++17 -O3 -mcpu=native -DN=$n a7/partial_view.cpp -o $d/v$n
        clang++ -std=c++17 -O3 -mcpu=native -DN=$n a7/row_lift.cpp -o $d/l$n
    done
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/base.log 2>&1
    python3 -u -m a7.test_partial >$d/control 2>&1
    TIES=3 PRUNE=1 python3 -u -m a7.test_partial_lift >$d/control-lift 2>&1
    python3 -m a7.projection_witness >$d/erasures
    python3 -m a7.test_partial_lift 16 1500 2 3 4 5 >$d/medium
    python3 -m a7.test_partial_lift retry
    python3 -m a7.projection_trades >$d/trades

Requires the existing reference binaries and build/a7/views/v7
from the two-view section. Exact baseline and seed checks gave
2,14,4898 with reference equality, no 17,29,41, saved 74 trace.
Both reconstruction engines match all known optimal sets grouped
by their revealed counts. These are conditional reconstruction
checks, not new upper bounds. At side five partial_view with
0,8,25 third counts took 3261205,647406,292561 nodes and
7.337,6.371,6.219 s. row_lift with a 2 by 2 hole took 5019 nodes
in 0.931 s. Both recovered the 74. Early capped trials in first
and quick were exploratory only (steps 128, limits 10000 and 250).

**Exact for results/n7.txt.** Any two projections determine this
74 even ignoring oblique lines. For stack axis x,y,z the coordinate
plane checks took 5048669,830452,830746 nodes in 6.768,0.652,0.748 s.
With all slopes 243579,129922,129922 nodes in 0.685,0.159,0.239 s.
Each returned the original and no other set.

Stronger erasure with all slopes: keep yz and the xy counts except
y in {1,2,6} crossed with x in {0,1,6}. Keep x plane sizes. Forget
xz entirely. The y totals follow from yz, so there are exactly 25
ways to fill the missing square respecting both margins and line
caps. The square was selected for high ambiguity. two_views uses
only these counts, so its synthetic input need not itself be legal.
All 25 searches completed, 12018259 nodes, 9.777 s, exactly the 74.

**Fixed sample, no generalization.** row_lift.cpp partial mode
enumerates every missing margin entry in 0..2, respecting the plane
size from the opposite margin. It then runs the original shared-line
mask propagation. On 51 plane-only witnesses indexed 0,16,...,800
plus the saved 74 erase one square of yz per input. Row and column
sets are seeded by index and not nested between sizes. Count
coordinate-plane solutions before the final oblique check.

    side   nodes (52 jobs)   seconds   unique   multiple   cut
    2             2880        1.042      52        0         0
    3             3645        1.736      51        1         0
    4             4408        3.901      52        0         0
    5            12125       13.390      48        1         3

Retries 560,640,784 finished in 2478,4202,2013 nodes in 0.797,
1.679,0.943 s. Thus 49 of the 51 plane witnesses and the 74 were
unique with the 5 by 5 hole. The 51 holes had median 6950 possible
matrix fillings from margins alone. Indices 112 and 640 each had
two lifts. Independent partial_view mode 0 confirmed both (548538
and 223301 nodes, 0.506 and 0.416 s). Each alternative changes four
cells. No legal 75 in these searches.

**Exact counterexamples to two-view uniqueness for plane-only sets.**
Switching opposite occupied corners of a rectangle in one plane
preserves both projections involving that plane's axis. Test every
such switch for new in-plane triples, across all 816 witnesses.
179 accepted switches in 0.804 s. 154 inputs admit a switch on one
axis and 8 on two. The other 654 lack this move, which does not
prove uniqueness. Geometry often resolves large margin ambiguity,
but two fixed matrices still cost billions of choices apiece per
labelled size profile. No estimate of a practical global proof yet.

## Joint overlap of all 48 images (sharp for arbitrary 75s)

**Exact.** Write A(g)=|S ∩ gS|. For any 75 cells of the 7-cube,
max A(g) over nonidentity maps is at least 16, and over the 19
order-two maps it is at least 12. Both lower bounds are attained
separately by asymmetric sets if collinearity is ignored. For a
legal 75 the symmetry theorem ensures every nonidentity image is
distinct. Pair overlaps among its 48 images are exactly A(g) with
multiplicities, since |gS ∩ hS| = A(g⁻¹h).

**All maps.** In a cell orbit of size m with s selected points,
the sum over the group including identity receives 48s²/m by
orbit-stabilizer. The 75 smallest increments 48(2i+1)/m over all
orbits and 0≤i<m sum to 797. Removing the identity gives 722 across
47 maps, hence at least 16 for one.

**Involutions.** Let C be the sum of A(g) over all 19 involutions.
Costs add across cell orbits. Minimize C−5s locally, including the
contribution of fixed points. For size at most 24 orbit_cost.cpp
visits every subset, adding the fixed count and twice the number
of maps to earlier selected points when a point enters. The latter
factor is exact because each map is self-inverse. Identical cost
matrices are evaluated once. The complete table is

    size        1    6    8   12    24   48
    copies      1    3    3    3     9    1
    min C−5s    0    0   −2   −2   −12  −41

For the size-48 orbit, absolute coordinates relative to the centre
are a permutation of 1,2,3. Six blocks of eight signs result.
Within each block the seven pure sign changes give s(s−1), hence
s(s−6) after subtracting 5s. The remaining twelve maps transpose
two positions and have equal sign multipliers on those positions.
Two blocks interact only across opposite permutation parities.
A pair contributes twice precisely when the products of signs in
the swapped positions agree. orbit_sum.py checks every multiplicity
directly on all 48² ordered cell pairs. A block's four antipodal
pairs have counts 0,1,2. These 81 states suffice since global sign
reversal preserves every sign product. orbit_generic.cpp tries
81³ choices on the even blocks and minimizes each odd block
independently over 81 states. This yields −41. Consequently
C ≥ 5×75−161 = 214 > 19×11. The exact computation took 0.233 s
including the generic orbit. The preliminary 201 bound in the same
log discards edges between the six sign blocks. The earlier sign
subgroup bound was 10.

**Sharpness and scope.** overlap_examples.txt contains four explicit
sets. Each has 48 distinct images and violates collinearity. The
independent Python checker tests all 1128 image pairs and the
involution overlaps. The first and third examples attain 16 and 12,
respectively. The second and fourth obey all axis-line caps and
achieve 17 and 13 respectively, giving upper bounds on what the
axis-cap relaxation could guarantee. No claim of optimality for that
relaxation. The search for examples was heuristic, existence is
checked by direct calculation. The walks used seed 89 except seed 8
for the involution example at 12. See final-walk for steps and times.

**Diagnostic only.** The smaller subgroup fixing one coordinate
direction has cell orbits of at most 16. orbit48.py tabulates local
line-legal subsets and tries a weighted combination of five types
of involution, rounding suggested LP weights and reevaluating the
inequality with integers. Side seven gave 9.8571 before taking the
ceiling, in 0.989 s. A coordinate sweep on the preliminary full
group bound also gave no improvement (weights log). Neither LP nor
weight tuning is used for the sharp bounds.

    d=build/a7/orbit48
    mkdir -p $d
    for pair in orbit_cost:cost orbit_generic:generic overlap_walk:walk; do
        clang++ -std=c++17 -O3 -mcpu=native a7/${pair%:*}.cpp -o $d/${pair#*:}
    done
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/base.log 2>&1
    .venv/bin/python -m a7.orbit48 >$d/lp
    .venv/bin/python -m a7.orbit_sum >$d/joint
    .venv/bin/python -m a7.test_overlap_walk >$d/final-walk
    TIES=3 PRUNE=1 .venv/bin/python -u -m a7.test_orbit48 >$d/final-check 2>&1

**Controls.** Repeated exact counts 2,14,4898 and no 17,29,41,
side-five reference equality and the 74 trace. Checked the orbit
identities and bounds on all small optima, the 74 and all 816
plane-only witnesses. Per dataset the minimum of the maximum overlap
(all nonidentity maps, involutions) was (16,16), (28,28), (25,25),
(74,74), (25,23) respectively. Times 0.011,0.326,3.347,1.224,2.153 s
including the local bound computations. The saved 74 has a reflection
so its maximum includes a stabilizer. The plane-only examples already
obey every coordinate-plane rule. One has maximum involution overlap
23, well below the roughly 50 needed by the earlier fold pilot.

## Forced nine-point box via a Fano plane

**Exact.** Any 75 cells with at most two per axis line have the
following property in each direction. Choose ANY seven triples of
levels covering every pair once (a Fano plane). Some triple holds
at least 31 points and contains at least nine points on a product
of three levels in each coordinate. Levels need not be consecutive.
Thus the normal heights can be chosen from a fixed short list, e.g.

    014 025 036 123 156 246 345

Also at least five different triples work in each direction: by
permutation symmetry each of the 35 triples belongs to the same
fraction 7/35 of labelled Fano systems. Every system is hit.

**Local lemma.** Collapse three parallel planes into a 7×7 matrix.
Entries are 0,1,2, row and column totals at most six. Let T be its
sum and q the number of twos. If no 3×3 submatrix has sum ≥9 then

    T          34 or more      33      32      31
    max q      impossible       0       2       3

Larger T reduces to 34 by deleting units. slab_box.cpp sorts rows
by decreasing total, breaking ties by decreasing lexicographic
order, and columns lexicographically. Among row-total-sorted
representatives take the lexicographically greatest row-major
matrix. It satisfies both orders. For each three rows their seven
column totals have top three summing to at most eight. Thus the
third largest is ≤2 and the total ≤16. Enumerate all ternary rows
of each allowed sum, enforcing column capacity and the top-three
test for each completed triple. LATIN must be unset.

Independent box_check.cpp instead generates entries within columns,
orders columns by total, and breaks row ties by identical prefixes.
It stores the two largest earlier column sums on each of the 35 row
triples. No top-16 or row-total-profile assumption. It searches
directly for counterexamples to all four bounds. Assertions enabled.

    T   first DFS nodes at depth 7    max q    seconds    second accepted prefixes   seconds
    34             0                   -       .0014       1292                      .0058
    33             3                   0       .0021       1297                      .0060
    32           730                   2       .0053       3033                      .0132
    31         19332                   3       .0186      28302                      .0880

**Global step.** Each level appears in three triples, so the seven
T sum to 225. Each double line parallel to the normal contributes
to q exactly once because the two heights determine a unique triple.
There are at least 75−49=26 double lines. If no triple works, all
T≤33, and deficits 33−T total six. The deficits on the three triples
through any level sum to 99−(75+2 times the level size), an even
number. Hence at most one deficit is ≥3: two would both be three,
and a level on just one would violate parity. If all deficits are
≤2, sum q ≤ twice the deficit sum =12. With one larger deficit its
q≤15 and the others together contribute ≤6. Both contradict 26.

**Additional observation.** With free choice of the three normal
heights one may demand T≥33. If the three largest sum to at most
33, the third largest must be at least 11 since 33+4×10<75. Hence
all three equal 11 and there are at least five 11s. Their 55 points
cannot project disjointly onto 49 cells. Take two overlapping planes
and a third 11. Now T=33 and q>0.

**Embedding cost, exact.** Mark an x triple in the displayed list
and arbitrary y and z triples. Counting nine-point subsets legal by
themselves gives 14,895,420,196 marked seeds before further tests
or symmetry reduction (21,897,472 recursion nodes across eight
representatives, 0.11535 s solver time). A seed in multiple boxes
can repeat. A collinear triple varies on each nonconstant axis
through all three levels with the same ratio of successive gaps,
possibly reversed. Reflect levels to put the shorter gap first,
then only equality of ratios and whether the gaps coincide matter.
test_box_embeddings.py groups triples accordingly and checks one
returned seed per group. This count does not test extension to 31
points in the slab or 75 globally. Direct enumeration is still large.

    d=build/a7/boxes
    mkdir -p $d
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/controls.log 2>&1
    clang++ -O3 -std=c++17 -mcpu=native a7/slab_box.cpp -o $d/slab
    clang++ -O3 -std=c++17 -mcpu=native a7/box_check.cpp -o $d/verify
    clang++ -O3 -std=c++17 -mcpu=native a7/box_embeddings.cpp -o $d/embeddings
    python3 -m a7.test_slab_box >$d/check
    $d/verify >$d/verify.log
    python3 -m a7.test_box_embeddings >$d/embed

**Controls and samples.** Exact seed suite 2,14,4898 and no 17,29,41,
side-five reference equality and 74 trace. The slab lemma is specific
to seven and cross-checked independently above. The saved 74's
best qualifying boxes by axis were 11,12,11. On 816 plane-only
examples, taking the weakest of the three maxima gave 10 (10),
11 (499), 12 (253), 13 (50), 14 (4). This suggests testing ten
but proves nothing beyond nine. Python check including census 1.414 s.

**Exploration only.** box_patterns.cpp and box_lp.py with box_planes.py
tested induced-box histograms, not used for the proof. Build the
former as $d/patterns and run $d/patterns 10 >$d/list then
.venv/bin/python -m a7.box_lp. For cap eight, 2107 types and 142
strip profiles gave no positive separation at size 75. The LATIN=1
variant of slab 33 allowed sum nine when the 3×3 submatrix is all
ones. It retained 1274995 leaves, max q=4, in 0.5132 s. This test
does not force a repeated projected pair inside the nine-point box.

### Can axis caps alone force ten in a 3×3×3 box?

**Exact witness.** box_ten_example.txt stores 75 cells as 49x+7y+z.
Every axis line holds at most two, exactly 15 of the 42,875 boxes
hold ten, and none holds more. Thus the largest box guaranteed by
axis caps at 75 is either nine or ten. The example has 114 collinear
triples, so it gives no lower bound for the original problem.

**Heuristics.** box_walk.cpp minimizes the sum of positive excesses
above nine, with axis caps hard in ordinary mode. Starting with the
first plane-only pattern, seed 1 reached 23 at proposal 484851
(1357 accepts, 500000 proposals, 1.60 CPU seconds). Restricting to
25 cyclic coordinate-permutation orbits of size three, with penalty
ten per excess axis point, reached 15 at proposal 834450 (zero-based,
one million proposals, 14.04 CPU seconds). No exclusion from either.

**Exact restricted search.** Assume a core consisting of nine or ten
complete simultaneous shift orbits modulo seven. Each has the form
(x,x+a,x+b) over all x. This is a condition on the relaxed problem
only. Independent permutations of levels preserve axis and box caps,
so this includes conjugates under relabeling. Two orbits share a,
and translating y,z and rescaling all axes by the same nonzero field
element normalizes them to (0,0),(0,1). The three axis caps are
multiplicity limits of two on a,b,b−a. box_shift.cpp adds orbits in
increasing index order after normalization, testing one box per
simultaneous translation class (6125 representatives). Counts include
possible duplicates up to further isomorphism.

    orbits   DFS nodes by depth including root                     CPU s
    10       1 1 1 35 580 5714 37218 151559 289062 132014 2256      .29
     9       1 1 1 36 611 6300 42778 182100 363451 144436           .37

box_extend.cpp checks cores pointwise against all boxes, takes all
initially addable points (one test per shift orbit by invariance),
then enumerates arbitrary increasing subsets, testing each cell
individually. No invariance required after the core. No 10-orbit
core allows even one extra cell (2256 roots, zero children, .47 s,
target 75, each nonempty candidate list would have ≥7 points).
Nine orbits with target 75 took 42.89 CPU seconds, nodes by depth
144436 66536 351439 883370 885524 411621 104004 17078 0.
Target 71 took 51.98 CPU seconds with nodes by depth
144436 98392 554231 1395604 1428037 630034 171435 34205 0.
Thus 70 is sharp with a nine-orbit core. No evidence that an
arbitrary 75 must contain such a core.

    d=build/a7/boxes
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/ten-controls.log 2>&1
    for f in shift extend walk; do
        clang++ -O3 -std=c++17 -mcpu=native a7/box_$f.cpp -o $d/$f
    done
    $d/shift 9 >$d/o9
    $d/shift 10 >$d/o10
    $d/extend 10 75 <$d/o10
    $d/extend 9 75 <$d/o9
    $d/extend 9 71 <$d/o9
    python3 -m a7.test_box_shift
    $d/walk 1 500000 <$d/start >$d/w1
    CYCLIC=1 $d/walk 1 1000000 >$d/c1
    python3 -m a7.test_box_shift

The extension binary was named ext in the original run. Regression
controls 2/14/4898, zero above each optimum, saved 74 trace passed.
These fixed-seven tools solve a different relaxation. The independent
Python test checks the saved 74 (maximum 12), the new 75 example,
deletion consistency from ten orbits to nine and a positive extension
from 63 to 70. The first test invocation creates the walk input.

### Local repair of the 15 overfull boxes

**Exact, specific to box_ten_example.txt.** Keep the axis caps, ignore
oblique lines and minimize the sum over boxes of max(0, occupancy−9).
The 75-point example scores 15. A swap removes an original point and
adds a previously empty cell. Up to four simultaneous swaps cannot
improve the score. Up to seven cannot attain zero. These statements
give no exclusion outside this neighborhood.

Direct bitmask unions of the 15 affected box indices show that 1 to
5 deletions can hit at most 4,8,12,14,15 of them respectively, attained
in each case. For larger exchanges, box_repair.cpp fixes one outside
cell p and enumerates k-deletions allowing p. Each box or axis line
requires deleting at least its original occupancy plus the indicator
of containing p minus its cap. Branch on the first deleted member
of an unsatisfied constraint, forbidding earlier choices. Disjoint
remaining choice sets give an additive lower bound. Once all needs
are met enumerate arbitrary remaining deletions. Group by deletion
set, then test k-subsets of its individually addable cells for joint
legality. Every feasible repair occurs because deleting any subset
of the new points preserves legality. No capped runs used below.

    k   DFS nodes   (deletion set,p)   distinct sets   max addable   groups >=k   joint nodes   seconds
    5       84600                108              84              2            0             0     .0153
    6      935601              20921           15027              7           19            48     .0631
    7    13048425            1991106         1228740             14         1917          5692    1.0133

box_trade.cpp independently loops over deletion sets. Marginal
insertion cost counts boxes already at or above nine. This can only
increase during additions and axis conflicts persist. Sort candidates
by initial marginal and lower-bound each remaining cost by the current
candidate's initial marginal, recomputing its own cost exactly until
the budget is exceeded. Only strict improvements matter.

    k   deletion sets   addition DFS nodes    marginal calls   seconds
    1              75                   66             17688     .0010
    2            2775                 2754            734076     .0331
    3           67525                71052          18079132     .7571
    4         1215450              1514950         326119966   16.8385

    d=build/a7/boxes
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/repair-controls.log 2>&1
    for f in repair trade; do
        clang++ -O3 -std=c++17 -mcpu=native a7/box_$f.cpp -o $d/$f
    done
    for k in 5 6 7; do $d/repair $k 30000000 <a7/box_ten_example.txt; done | tee $d/repair.log
    $d/trade 4 <a7/box_ten_example.txt | tee $d/trade4.log
    $d/shift 10 >$d/o10
    python3 -m a7.test_box_repair

Regression counts 2,14,4898 and zero above each optimum, saved 74
trace passed. The fixed-seven checks include a positive repair of
the first 70-point shift example perturbed by exchanging cell 0 for
5 (score 10 to zero), Python rescoring of returned improvements and
a one-swap test on the saved 74 (340 to 267 under axis caps alone).

### Counting overlapping dense boxes

**Exact.** Every axis-legal 75 has at least 118 different Cartesian
3×3×3 boxes of occupancy ≥9. If the maximum is nine, at least 177
have occupancy nine. This only counts boxes, with unrestricted
overlap. It does not force a ten. In the second case some occupied
point belongs to at least ceil(177 × 9 / 75) = 22 such boxes.

**Slab certificate.** Pick three x levels, project onto yz, count
multiplicity. Entries are 0,1,2 and each row/column totals at most
six. For each row, h is its total and q counts twos. For a matrix
M write N(M) for the number of choices of three rows and three
columns summing to at least nine. For weights in test_box_many.py
the maximum of sum w(h,q) − scale N(M) is at most

    unrestricted:  −2 at scale 1
    all 3×3 sums ≤9: 4 at scale 1000.

The weights were found experimentally by iterating a floating point
LP over plane graphs and inequalities from violating slabs. The
proof uses only fixed integers and does not require the optimization
to be valid or optimal.

**Why the search covers every matrix.** For each completed matrix
order its rows greedily. Choose a row of largest current gain, its
weight less scale times the number of dense squares it completes
with any two earlier rows. These gains sum to the objective. The
gain of a remaining row never increases as the prefix grows, since
only new triples incur charges. Thus the selected gains are
nonincreasing, even when negative. The current gain times the number
of rows still to select (including this one) bounds the possible
increase from here. Partial evaluation of penalties also gives a
safe upper bound. The search only has to include this order, not
recognize it uniquely.

Column permutations preserve all gains, so sort columns decreasing
lexicographically, enforced inside equal prefixes. For the first
program choose the lexicographically greatest row-major matrix over
all column permutations and greedy tie choices. If two consecutive
gains tie, the second row was already an eligible maximizer before
the first was chosen. A lexicographically greater second row would
contradict this choice. The second program omits this tie rule and
uses explicit column totals, with base-seven lookups for triples
instead of packed octal rows. The programs share the marginal bound.

**Global certificate.** Each dense box contributes once to sum N
over all 35 x triples. Fix y and sum row weights for this y over
the same triples. Each xz graph of maximum degree two is a disjoint
union of paths, even cycles and unused vertices. Its components are
covered by box_planes.graphs(7). For each x triple count selected
edges h, with q equal to h minus the number of distinct z endpoints.
Find minimum total weight per plane size. Independently enumerate
binary boards with row and column sums at most two, ordering rows
by degree then lexicographically and columns lexicographically
(as above take the greatest row-major representative with degrees
ordered). Both enumerations give identical minima at every size.
Seven plane sizes totaling 75 give minima 48 and 176601 respectively.
Hence sum N ≥ 48 + 2×35 or ≥ ceil((176601 − 4×35)/1000).

    d=build/a7/boxes
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/many-controls.log 2>&1
    clang++ -O3 -std=c++17 -mcpu=native a7/box_many.cpp -o $d/many
    clang++ -O3 -std=c++17 -mcpu=native a7/check_box_many.cpp -o $d/check_many
    python3 -u -m a7.test_box_many >$d/many.log

    cap    program      nodes by depth 0..7                    DFS seconds
    none   many          1 7 231 18162 76774 1732 18 0              .2454
    none   check_many    1 7 303 31457 228294 29949 337 0          1.0031
    nine   many          1 8 253 4970 56928 64300 1610 0            .3478
    nine   check_many    1 8 337 8367 114064 234709 13425 0        1.2707

The million-node per-depth stop was never hit. The full certificate
test took 3.77 s and also checked deliberately false bounds with
both programs. Small-cube regression counts 2,14,4898 with zero
above each optimum, and saved-74 trace passed. The new inequalities
are for side seven only. Direct counts on the relaxed example and
the saved 74 were 885 and 1662 respectively. These examples give
no upper bound on the number of dense boxes in a legal 75.

### Correction to the fast multiplicity verifier

In 6c3a26d the packed column comparison in box_many.cpp was
reversed relative to its row tie rule. The high octal digit reads
first, so reject a larger LOW digit when column prefixes tie. This
invalidates the old fast verifier's node counts above. The independent
check_many used ordinary arrays with no row tie rule and was unaffected.
Both bounds passed the corrected fast check with the commands above.

    none   many   1 7 300 29235 164345 7743 138 0     .5311 s
    nine   many   1 8 336 8076 102531 175536 7094 0   .7915 s

The bug surfaced when testing a new, stronger claim about six shared
points. The trial weights were refuted by a matrix of score 33 with
no dense squares, rows 2220000 2002200 0000022 0000020 0000020
0000002 0000002. The claim is withdrawn. This issue does not affect
the independent proof of 118 and 177.

### Forced overlap of four occupied points under the nine ceiling

**Exact.** Suppose an axis-legal 75 has no box of size ten or more.
Pick any normal axis. There are two distinct nine-point boxes having
the same triple on that axis and sharing at least four occupied points.
The pair may depend on the axis.

Use the slab and plane argument from “Counting overlapping dense boxes”
with the 16 integer weights in test_box_neighbors.py. If no such pair
occurs in a slab, the sum of its seven row weights is at most one.
Indeed, enumerate rows by decreasing weight, lexicographic within ties,
and sort columns lexicographically. Take the lex greatest matrix among
those with rows ordered by weight to see that both orders are possible.
The remaining score is at most the remaining row count times the next
weight. For each 3×3 square of sum nine compare its common entries with
each earlier dense square, summing the multiplicities. Both use the same
normal levels, so this counts common occupied points exactly. A second
check uses no lex ordering of equal-weight rows and labels each unit
of multiplicity with a distinct bit. The plane minima from path/cycle
and binary board enumerations agree and give at least 121525 over seven
planes (smallest profile 10,10,11,11,11,11,11), contradicting 35×1.

    d=build/a7/boxes
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/cluster-controls.log 2>&1
    clang++ -O3 -std=c++17 -mcpu=native a7/box_neighbors.cpp -o $d/nb
    clang++ -O3 -std=c++17 -mcpu=native a7/check_box_many.cpp -o $d/check_many
    python3 -u -m a7.test_box_neighbors >$d/nb.log
    python3 -m a7.test_box_many >$d/many-fixed2.log

    program      nodes by depth                            seconds
    nb -4        1 7 333 3673 14711 6500 221 1              .1294
    check_many   1 7 334 9339 139521 717090 786192 22522   2.9668

nb maximizes from zero and found score one. check_many (cap 9,
scale 0) excluded scores above one and found a counterexample to
zero. A leaf-only check hit its one-million node cutoff, so the final
version checks prefixes. Small-cube counts 2/14/4898, none one higher,
74 trace and 118/177 checks passed. The test includes the packed-order
regression above. Exploratory row-weight LPs with nb -5 (five common
points) and nb 3 (single-level swaps) reached objective zero. Neither
proves anything about feasibility.

### Recurrence of four-point overlaps under box ceiling nine

**Exact.** In an axis-legal 75 with every 3×3×3 box holding at most
nine, call a triple of x levels good if two distinct nine-point boxes
using it share at least four occupied points. The same statements
apply separately to y and z.

* Every Fano system on the seven levels contains a good triple.
* At least five triples are good. If exactly five, they are either
  all triples through a fixed pair of levels, or the four triples
  of a four-set together with its complementary triple.
* Every level of size at most ten can be avoided by a good triple.
  In the common-pair case both levels of the pair must have size ≥11.
* Across the axes there are at least eight distinct unordered pairs of
  boxes witnessing these overlaps. Each pair contributes to at most two
  of the 15 required axis/triple incidences, since equality on all
  three axes would make the two boxes identical.

**Certificate.** Using test_box_recurrence.py's new integer row weights
both slab checkers from the preceding section exclude a positive sum
in a slab with no qualifying pair. For a fixed Fano system sum this
inequality over its seven triples. In each perpendicular plane take
the minimum over all 30 relabelings of the system for each graph type.
Even allowing different relabelings on each plane gives ≥17778 at 75.
Hence some slab in the system is good. Each triple hits six of the 30
systems. Checking all five-triple covers gives 21 pair families and
35 complementary splits. This classifies possible covers only.

For deletion, retain 65 points after removing the light plane, discarding
extras arbitrarily. Use all 20 triples on the remaining six levels.
Each 6×7 plane is a 7×7 graph with one unused x level placed last.
The weight sum is ≥43862. The resulting overlap persists on restoring
discarded points, since each box already has nine points. Two different
graph enumerations agree on all plane minima for both certificates.

    d=build/a7/boxes
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/recur-controls.log 2>&1
    # build nb and check_many as in the preceding section
    python3 -m a7.test_box_recurrence | tee $d/rec.log

    nb          1 8 329 3695 14050 5719 76 0             .0575 s
    check_many  1 8 329 9322 134492 683945 756016 14540  2.8508 s

Total 3.05 s. Regression 2/14/4898 and no 17/29/41, 74 trace passed.
Exploratory weight LPs for six levels totaling 64 reached zero. A
further trial restricting slab sizes to 31–33 hit its 200000 node
cutoff. No exclusion at 64.

### Coupling the two five-triple families through D (Attack 2)

**Exact for the proposed relaxation only.** All AA, AB and BB pass
the two-axis aggregate test. D[x,y] counts occupied z's. For x-family
tests evaluate each column as an xz graph degree sequence. For y use
the rows. For each degree vector minimize the sum of row weights less
the slab bound over its graph realizations, independently for each
certificate (recurrence and neighbors) and separately for each of the
two bad-triple orbits as well as their union. Require nonpositive sums
over seven planes for all twelve tests. Require A's two special levels
to have at least 11. The following rows give witnesses.

    AA and AB  1222221 2221211 1211112 1112122 2212121 2122122 2211112
    BB         2112222 2210112 1222212 1122122 1222211 2221120 2221111

The walk took 0,0,438 proposals (seed 1). Full signed residuals are
printed by test_coupled_boxes. Both table constructions agree on all
2187 vectors for each family. Witnesses need not lift to 3D.

**Stronger necessary tests, sampling only.** For each bad triple,
minimize its two costs separately over possible shared-endpoint
counts at each plane. Then seek a nonnegative combination of all 60
inequalities with strictly positive minimum. For each plane one
multigraph must simultaneously supply all its costs. Enumerate the
multigraphs using box_families.multigraphs (CC's uncommitted helper).
Minimize the weighted residual over these choices and sum the seven
minima. The first 40 updates use positive cumulative violations.
Next try a GLOP cutting-plane search (100 rounds). Only reject on
strict positivity rechecked with integer multipliers. A survivor
can be a failure to find weights. No common z labeling is required
across the planes. Neither a feasible cube nor a family exclusion follows.

Each row below samples 5000 shuffles of e zeros, 23−2e ones and
26+e twos, conditioned on the A size rule. Columns give survivors.

    pair e   both aggregate  +orbits  +individual  +40 updates  +LP
    AA   0       4838           4838       259         139        29
    AA   2       4142           4142        47          12         0
    AA   4       3050           3048         7           0         0
    AB   0       2177           1946       110           1         0
    AB   2        941            548         7           0         0
    AB   4        317             57         0           0         0
    BB   0        930            805        45           0         0
    BB   2        130             63         2           0         0
    BB   4         20              1         1           0         0

Biased control: 100 positive matrices per case, all row and column
totals 10 or 11, randomized via rectangle switches. Final survivors
AA 82, AB 0, BB 0. Random results are not a search cost estimate.
Next test B alone using the 60 individual inequalities, or prove
a reusable B obstruction for all balanced degree vectors.

    d=build/a7/coupled
    mkdir -p $d
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/controls.log 2>&1
    .venv/bin/python -u -m a7.test_coupled_boxes >$d/final
    .venv/bin/python -u -m a7.coupled_balanced >$d/balanced
    clang++ -std=c++17 -O3 -mcpu=native a7/coupled_walk.cpp -o $d/w
    python3 -c 'from a7.coupled_boxes import *; [print(b,*v.values()) for v,b in certs]' >$d/weights
    for f in AA AB BB; do $d/w $f 1 1000000 0 <$d/weights >$d/$f; done

Times 12.69 s random suite, 7.86 s balanced suite including
saved-74 plane membership checks. Standard controls 2/14/4898
and zero above each plus 74 trace passed. Exploratory 3D annealing
(one million proposals each, 0.63–0.66 CPU s per case) found no
zero-penalty sample. This heuristic gives no exclusion.

### Family B excluded and A needs seven shared sites (exact)

Assume an axis-legal 75 with every box holding at most nine. Fix any
normal axis. Use the two integer bad-slab inequalities checked in
test_box_neighbors and test_box_recurrence. Enumerate all multisets of
seven row types (h,q) passing both inequalities. The maximum sum of q
for a given total T in this relaxation is

    T = 0..24   floor(T/2)
    T = 25..27  36-T
    T = 28..33  35-T
    T = 34      0

No larger T passes. Write Q(T) for these caps. Draw an edge ij for
each site in the projection occupied at heights i and j. Multiplicities
are allowed. The axis cap gives at least 75−49=26 edges, degree at
most the plane size, and exactly q internal edges in any height triple
whose projected matrix contains q twos. Hence each bad triple t has
at most Q(sum of sizes in t) internal edges.

**B.** Sort sizes inside blocks of four and three. There are 42
profiles totaling 75 with all mixed triples of size at most 34.
Weight triples meeting the first block twice by 4 and the others
by 3. Each internal edge gets weight 12 and each crossing edge 18.
Thus 312+6c ≤ weighted sum of Q, where c counts crossing edges.
Enumerate the surviving crossing multisets (94 total). Each internal
edge is bounded by every mixed triple containing it after subtracting
the specified crossing edges therein. Also bound internal totals by
half the remaining degree sum per block. In every case the total is
less than 26. B is impossible even on one axis.

**A.** The two special planes have size ≥11 by the light-plane
deletion lemma. Suppose their shared edge has multiplicity ≤6. Let c
count crossing edges and r edges inside the other five. Need c+r≥20.
Summing the mixed bad triples bounds 4c+2r, and summing the remaining
bad triples bounds 3r. For 30 profiles, enumerate 8790 crossing
multisets within these bounds. Start all ten internal edges at their
individual maxima from mixed triples. Whenever an internal triple or
vertex violates its bound, branch by decrementing one of its edges.
Stop if c+r<20 or any entry goes negative. No feasible branch exists.
Thus the special planes share at least seven projected sites.

    d=build/a7/coupled
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/b-controls.log 2>&1
    python3 -m a7.test_box_neighbors >$d/recheck-neighbors
    python3 -m a7.test_box_recurrence >$d/recheck-recur
    python3 -m a7.box_pair_budget >$d/budget.log
    .venv/bin/python -m a7.test_box_pair_budget >$d/budget-test.log

The direct proof took 0.34 s. Independent DP for Q and CP-SAT
maximization over 21 edge counts gave at most 25 in both cases
(A with special multiplicity ≤6, 1099 branches, B 890 branches,
0.42 s total). Saved 74 projection identities passed on all axes.
The small-cube regression returned 2/14/4898 and zero above each,
and both slab certificates passed again. No conclusion about boxes
of size ten or larger or the existence of a 75.

### Family A excluded: at least six qualifying triples per axis (exact)

Assume an axis-legal 75 with every 3×3×3 box holding at most nine. Then
**no axis has exactly five qualifying triples**, so every axis has at
least six. This uses the axis/box relaxation only (arbitrary relabeling
of each axis), so no oblique-line facts from WRITEUP are used. It does
not prove a(7)=74.

**Edge model per profile.** For each of the 30 A profiles and
m = |F∩G| = e01, maximise the total number E of doubled x-lines under
the degree bounds and the 30 bad-triple caps Q. Since E = 75 − (occupied
yz sites), E ≥ 26 and the number of empty sites is exactly E − 26.
special_edge.py does this twice (CP-SAT and a solver-free DFS over
crossing vectors). The two agree on every entry. 19 profiles reach 26 for
no m. The 11 survivors have |F|,|G| ∈ {12,13,14}. Allowed (|F|,|G|,m) with
m ≤ 11 are 33 ordered triples, with empty-site slack 0–4. At m=7 the
slack is 0, i.e. all 49 sites are occupied. At (12,12,7) only profile
(12,12,10,10,10,10,11) is possible and the crossing counts are forced:
(c0,c1,r) = (3,3,13).

**H types.** H has row/column sums ≤2 and every 3×3 sum ≤4 (else U ≥ 10).
Among box_planes.graphs(7) this gives 94 types up to independent row
and column permutations with |H| ≥ 7, sizes 7..11 = 25,32,23,13,1. So
|H| ≤ 11, which removes the edge-model rows with m ≥ 12.

**Pairs.** special_pairs.cpp takes F' = F−H least under Stab(H), then all
G' = G−H least under Stab(H,F'). It requires U = F+G windows ≤ 9 and sizes
in the table. Filter: in window R the other five planes hold at most
Vmax(R) points. Here Vmax is the maximum of b1+…+b5 with each
b ≤ min(6, 9−U[R]), each pair ≤ 9−max(F[R],G[R]) (boxes {0,i,j}, {1,i,j}),
each triple ≤ 9, and at most 18−U[R] in total. Hence at least
zeros(R)−Vmax(R) U-empty sites of R stay empty. A hitting-set DFS checks
that the empty sites can stay within the slack.

    key (|F|,|G|,m)   pairs     pass        key            pairs    pass
    12,12,7        6862674    60330         13,13,7       1008526    205
    12,12,8         809317      646         13,13,8..11    161851      0
    12,12,9          55236        4         13,14 / 14,13   29978      0
    12,12,10..11      1898        0         14,14,7..10      9724      0
    12,13 / 13,12  6199624     8638  (m=7: 4279+4279, m=8: 40+40)
    total         15138920    69823

Survivors lie in 26 of the 94 H types: 69,093 at m=7, 726 at m=8,
4 at m=9 (H85). The largest counts come from H1/H2 (five isolated cells
plus a 2-edge path, a transposed pair; 14,218 each), H9 (12,268) and
H8/H12 (four isolated cells plus a 3-edge path; 7,593 each). The
diagonal H0 leaves 520. Every type with |H| ≥ 10 and most with
|H| = 8,9 die in the filter.

check_special_pairs.cpp is independent. Plane 0 runs over the 56 F types
of size 12..14 (test_box_many.boards() deduplicated by an exact S7×S7
canonical form; 41/11/4). Plane 1 runs over all labelled G, least under
Stab(F). There is no H list, no F' step, m is allowed up to 14, and the
filter is reimplemented by subset enumeration. Its per-key counts are
identical on all 30 keys, and it finds nothing with m ≥ 12.

**Attack 2 (aggregate V = B2+…+B6).** Constraints: 0 ≤ V ≤ 2−U, sum V =
75−|F|−|G|, rows/cols ≤ 10, and V[R] ≤ 5(9−U[R]) (spec). Solver-only
rejection (CP-SAT on the 69,823): spec rejects 69,647. All 176 that
pass are (12,12,7) from H1, H2, H8, H12 (76, 76, 12, 12). Adding the
Vmax window caps ("strong") rejects 112 more. The last 64 die once the
(12,12,7) coupling is added: every U-empty site is occupied, and
exactly three cells each of F' and G' meet V. All three are linear
constraints on V.

**Exact certificates.** special_cert.py proposes multipliers with GLOP
from a phase-1 LP. It then checks in Fractions a vector y ≥ 0 with
min over the box of (yA)x > y·b. Where the LP point is fractional it
branches on a cell, and every leaf is certified the same way.

    survivors from      spec      strong   strong+coupled   unrefuted   B&B nodes        wall
    special_pairs       69647       112          64             0       70947/794/64    196 s
    check_special_pairs 69647       112          64             0       70999/1080/64   203 s

(spec here includes branching: 68,829 die at the root LP, 88 more need
integrality.)

**Controls.** test_special_pair.py builds the nine-orbit 70 with every
box ≤ 9 (box_extend). On all 126 ordered plane pairs over three axes it
checks that V ≤ 2−U, row/col ≤ 10, every spec and strong window cap,
U windows ≤ 9 and H windows ≤ 4 hold. No pair is refuted with
need = 70−|F|−|G|. It also asserts that the two enumerators agree.
Standard regression: 2/14/4898, none at k+1, 41 excluded at n=5, and
the saved-74 trace passed (11.4 s).

    d=build/a7/special
    mkdir -p $d
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/controls.log 2>&1
    .venv/bin/python -m a7.special_edge $d >$d/edge.log          # 38.8 s, writes table.in, table2.in
    .venv/bin/python -m a7.special_types $d >$d/types.log        # 3 s, writes H.txt, F.txt
    for f in special_pairs check_special_pairs; do
        clang++ -O3 -std=c++17 -mcpu=native a7/$f.cpp -o $d/$f
    done
    bash $d/run.sh        # special_pairs (225 s alone) plus 11 shards of check_special_pairs; 264 s wall
    .venv/bin/python -m a7.test_special_pair $d >$d/test.log     # 5.8 s
    .venv/bin/python -m a7.special_cert $d/surv1.txt >$d/cert1.log
    .venv/bin/python -m a7.special_cert $d/surv2.txt >$d/cert2.log
    .venv/bin/python -m a7.special_cert $d/surv1.txt cpsat >$d/cpsat.log   # solver-only rates

run.sh runs `$d/special_pairs $d/table.in $d/surv1.txt <$d/H.txt >$d/pairs.log`.
It splits F.txt into 11 shards (`F.$k`) and runs
`$d/check_special_pairs $d/table2.in $d/F.$k $d/surv2.$k >$d/check.$k.log`,
then concatenates surv2.*. The certificate runs use 12 processes (about
2000 CPU s each).

Attack 2b (exact single-plane capacity profiles) and Attack 3 (overlap
feedback per remaining plane) were not needed. Scope: this result needs
the nine-point ceiling. With a ten-point box allowed it says nothing.
Next targets are exactly six qualifying triples per axis, or coupling
the axes.

### Exactly six qualifying triples excluded: at least seven per axis (exact)

Same assumptions (axis-legal 75, every box ≤ 9). By the preceding section
each axis has ≥ 6 qualifying triples. If exactly six, the good set meets
all 30 labelled Fano systems. special_six.py finds 1,890 such labelled
6-sets in 6 orbits under S7:

    family                                   profiles   E>=26   result
    A+{0,2,3}  (A plus a triple on one special level)   154      42   special pair, m >= 7
    A+{2,3,4}  (A plus a triple avoiding the pair)      127      38   special pair, m >= 6
    all six triples through 0 inside a 5-set             50       0   dead (edge model)
    B + triple with 2 points in the 4-set               184       0   dead
    {0,1}×{2,3,4} ∪ {5,6}×{2,3,4}  (two pairs, common triple) 44  0   dead
    B + triple with 2 points in the complement          157       0   dead

Profiles are labelled size vectors up to the family stabilizer. Levels
lying in all six good triples need size ≥ 11. The model: degrees, Q caps on
the 29 bad triples, E ≥ 26 (CP-SAT, 8–9 s per family). In both
survivors every live profile has |F|,|G| ∈ {12,13,14}. Their tables
(table_023.in, table_234.in) differ from A's in a few slacks. A+{2,3,4}
also allows m = 6 at (13,13), slack 0.

A+{0,2,3}: special_pairs.cpp with table_023.in gives exactly A's numbers
(15,138,920 pairs, 69,823 survivors) and a byte-identical survivor file.
Its (12,12,7) key has slack 0 and only (c0,c1) = (3,3), so A's
certificate run applies verbatim.

A+{2,3,4}: H types now include |H| = 6 (114 types with windows ≤ 4).
19,256,420 pairs and 86,254 filter survivors, 536 s on one core
(16,431 at (13,13,6)). Exact certificates: 16,419 spec at m=6, plus
A's 69,823 pattern (spec 69,647, strong 112, coupled at (12,12,7) 64).
The last 12, all at (13,13,6), fall to the coupling with (c0,c1) = (2,2)
(slack 0 there). Unrefuted 0. Wall 237 s + 10 s.

Hence **every axis has at least seven qualifying triples** under the
nine-point ceiling.

**Independent checks (check_special_six.py, 252 s, no solver).**
- Burnside over the 15 cycle types reproduces 1,890 labelled hitting
  6-sets and 6 orbits.
- A generic exact edge DFS gives maxima 22, 25, 21 and 25 over every
  labelled profile of the four dead families.
- For both A+1 families it recomputes the full tables. They equal the
  CP-SAT tables for m ≤ 11 and also hold the m = 12..14 rows
  (table2_*.in). All keys have |F|,|G| in 12..14.
- It finds exactly the coupling sets (3,3), (3,3) and (2,2) by
  enumerating crossing vectors.
- check_special_pairs, with its minimum m now read from the table, was
  run on each family with its own table2 (12 shards each).
- A+{2,3,4}: per-key counts agree with special_pairs on all 31 keys
  (19,256,420 / 86,254), nothing with m ≥ 12. 715 s wall.
- A+{0,2,3}: agree on 30 keys (15,138,920 / 69,823), 285 s wall.
- Exact certificates on the independent survivor sets:

      A+{0,2,3}  spec 69,647  strong 112  coupled(12,12,7) 64           unrefuted 0   214 s
      A+{2,3,4}  spec 86,066  strong 112  coupled 64 + 12 at (13,13,6)  unrefuted 0   272 s

  The standard controls (2/14/4898, saved-74 trace) and
  test_special_pair (70-set control) passed again.

special_cert.py now takes the couplings on the command line. Its default
is family A's '12,12,7:3,3'. With 'none', the 64 hard A pairs stay
unrefuted, a control that the coupling is necessary.

    d=build/a7/special6; b=build/a7/special
    mkdir -p $d
    .venv/bin/python -m a7.special_six $d >$d/six.log          # 207 s; tables + crossings
    .venv/bin/python -c "from a7.box_planes import graphs; from a7.special_types import window_max, dump; dump('$d/H6.txt', [E for E in graphs(7) if len(E)>=6 and window_max(E)<=4])"
    $b/special_pairs $d/table_023.in $d/surv_a.txt <$b/H.txt  >$d/pairs_a.log
    $b/special_pairs $d/table_234.in $d/surv_b.txt <$d/H6.txt >$d/pairs_b.log
    .venv/bin/python -m a7.special_cert $d/surv_b.txt >$d/cert_b.log
    grep UNREFUTED $d/cert_b.log | cut -d' ' -f2- >$d/left_b.txt
    .venv/bin/python -m a7.special_cert $d/left_b.txt '12,12,7:3,3;13,13,6:2,2'
    .venv/bin/python -m a7.check_special_six $d >$d/check_six.log    # writes table2_023.in, table2_234.in
    bash a7/special_six_run.sh      # 12 shards per family -> surv2_{234,023}.txt, check_*.log
    .venv/bin/python -m a7.special_six_compare 234 pairs_b.log
    .venv/bin/python -m a7.special_six_compare 023 pairs_a.log
    .venv/bin/python -m a7.special_cert $d/surv2_023.txt '12,12,7:3,3'
    .venv/bin/python -m a7.special_cert $d/surv2_234.txt '12,12,7:3,3;13,13,6:2,2'

special_six_run.sh shards F.txt as run.sh does. special_six_compare
compares per-key counts using test_special_pair.counts.

## Standing agenda (autonomous /loop run, set 20 Dec 2026)

Work through these in order. Before each loop iteration, read this
section and the "Progress log" below it, and continue from the first
unfinished item.

Rules for the run:
- Local commits on attack-a7 after each verified result. No pushes.
- Leave a7/box_family_lp.py and the paused 84 search untouched.
- Runs up to about 60 min are fine. Split longer jobs or skip them, and
  note this in the log.
- Keep proof and sampling separate. Exact claims need an independent
  check plus the standard controls (2/14/4898, saved-74 trace).
- WRITEUP.md gets each result only once it is verified, never pilot
  claims. HANDOFF gets commands, counts and timings.
- Ask the user only for decisions that are genuinely theirs.

Agenda:
1. Independent checks for "Exactly six qualifying triples":
   - a solver-free recomputation of table_023/table_234 and of the slack-0
     crossing sets;
   - check_special_pairs on A+{2,3,4} with m=6 allowed;
   - a second count of the 6-orbits.
   Then update WRITEUP and commit.
2. Seven qualifying triples: classify the Fano-hitting 7-sets up to S7
   and run the edge model on each. Push survivors through the
   special-pair pipeline with the right couplings. Verify, update
   WRITEUP and commit.
3. Continue to eight and beyond while it stays cheap. Record the first
   time a family without a five-fold pair survives the edge model.
4. If climbing stalls, attempt a uniform exclusion of the nine-point
   ceiling (all triples at once, box ceiling plus forced empties),
   aiming to force a ten-point box in every 75.
5. (added 20 Dec, after the k=8 stall) Scope the ten-point-box case.
   Step 1: count legal patterns of 10+ points in a Cartesian 3×3×3 box
   at real level positions (all-slope collinearity), up to cube
   symmetry. Step 2: estimate the cost of extending them to 75 with
   layer-profile and plane-triple pruning. Then stop and report.
6. (added 20 Dec) Ceiling-10 slab approach to the ten-point case.
   Step 1: slab catalogues at real levels. For each actual x-level
   triple (35, up to the reflection i→6−i), enumerate or bound 3×7×7
   slabs with no three collinear at any slope inside the slab, every
   Cartesian 3×3×3 box ≤ 10, and axis caps. Record the row and column
   types the existing certificates use.
   Step 2: slab-score certificates with ceiling 10 plus slab legality,
   with exact integer verification and two enumerators. Find what is
   forced (an 11-point box, overlapping ten-boxes, or a contradiction).
   Step 3: box_ten_example must fail; run the standard controls.
   Real-level geometry breaks relabelling symmetry. Then stop and
   report.
7. (added 20 Dec) Coupled certificates for the ten-point case. Mark a
   level triple if its slab contains a box ≥ 10 or the qualifying
   overlap; unmarked slabs keep the bad-slab catalogues.
   Step 1: a weave-style coupled formulation in HANDOFF (design only).
   Step 2: pilot on box_ten_example's marking pattern and 2–3 small
   patterns (sampling only).
   Step 3: exact verification if a pilot separates. Then stop and
   report.
8. (added 20 Dec) Paired-slab pruning for 75. Single-slab legality kills
   nothing, but slabs 012/123 at real levels fail jointly.
   Step 1: a row-by-row enumerator of joint states on planes 0–3, pruned
   after each row by all-slope collinearity, axis caps, the box ceiling
   (10, or 9) and line-load lookahead, tested against check_join.py.
   Step 2: frontier size per row with and without lookahead for no
   sizes, P* and 2–3 hard profiles, and ceiling 9.
   Step 3: if the frontier stays under ~1e8, design a paired-slab
   catalogue and estimate its cost. Sampling only. No 84 work. Then stop
   and report.
9. (added 20 Dec, open-ended run) Lazy realisability cuts on window 0123:
   a CP-SAT model over the projections (D,E). check_join.search is the
   oracle; infeasible pairs become core cuts, closed under y/z translation
   and the window symmetries. Run P* first, then 11,11,11,11. Measure the
   number of cuts, convergence or cycling, and time per cut. Time-box 2 h.
10. Corner counting: ≤60 per 6×6×6 corner, weighted sum over the 8
   corners plus the axis caps, central planes ≤38 and other proven facts,
   in an exact integer model. If it is close, estimate tightening the
   corner bound to 59 or 58.
11. Exchange distance: push exchange.cpp and distance.cpp past k=11
   while each step stays under 60 min.
12. A design note ranking the remaining 75 ideas.
13. (self-chosen, 20 Dec) Parity-class pair bounds. Rationale: legality
   is exactly pairwise over the 8 parity classes (WRITEUP §2), so exact
   maxima b_ij on two-class unions give a valid LP bound on |S|, with
   plane sizes optionally added. It is untested (idea seed 4), cheap
   (CP-SAT on ≤ 196-cell unions), and settles a listed open question
   either way.
After that: self-chosen items, each with a rationale paragraph first
(open-ended run: never stop; a 2 h stall rule applies; no 84 work).

### Progress log
- 20 Dec: agenda set. Five-triple case closed (commit 4e061b1). Six-triple
  pilot done (all 6 families refuted); item 1 pending.
- 20 Dec, iteration 1: item 1 done. All three independent checks passed,
  so the six-triple exclusion is exact (≥7 per axis). WRITEUP updated.
  Next: item 2 (seven triples).
- 20 Dec, iteration 1 (cont.): item 2 measured (see "Seven qualifying
  triples (measurement)"). 38 families, 11 live, one without a
  five-fold pair. Bulk refutable in sample with couplings. Open: slack-s
  coupling (a), full run (b), six spread profiles (c). Next iteration:
  (a), then (b), then (c).
- 20 Dec, iteration 2: (a) done (slack couplings, exact). (b) blocked by
  certificate throughput. (c) P* refuted for m >= 4, but m=3 is open
  (15,278 pairs). k=7 is stalled; see "k=7 iteration 2". Next: try idea 1
  for P* m=3 briefly; if that fails, pivot to agenda item 4.

### Seven qualifying triples (measurement, in progress)

special_k.py (general k) reproduces k=6 exactly: 1,890/6 families,
2 live, union table = max of table_023/table_234.

For k=7 there are 34,650 labelled hitting 7-sets in 38 orbits
(Burnside agrees). The edge model leaves 11 live families, 81 s:
- 10 are A plus two triples (five-fold pair);
- 1 has **no five-fold pair**:
  {015,016,056,123,124,134,234} = B ∪ {015,016}, with a single live
  profile (10,12,11,11,11,10,10).

Per-family tables now allow sizes 11 and m down to 3. The union slack
rises (e.g. (12,12,7) from 0 to 2, (14,14,7) from 0 to 4), so A's
(12,12,7) coupling is lost.

**Heaviest-pair tables.** The aggregate test holds for any two planes,
so the special pair can be the heaviest edge of each solution.
`special_k 7 OUT heavy` writes table_heavy7.in (pair sizes 10..14,
m ≥ 6) and the crossing sets at slack-0 keys. These include
(12,11,7) → (2,4), (11,12,7) → (4,2), (11,11,8) → (3,3), (12,13,6) and
others; 394 s. Minimum over solutions of the heaviest multiplicity is
≥ 6 for every live profile except six "spread" profiles, listed with
their profile and heaviest multiplicity:
- A+{023,123}: (12,12,12,12,9,9,9) 5, (13,13,10,10,9,10,10) 5,
  (13,13,11,11,9,9,9) 5, (13,14,10,11,9,9,9) 5,
  (14,14,10,10,9,9,9) 3;
- the non-five-fold family: (10,12,11,11,11,10,10) 4.

Each has a solution with E = 26 (all sites occupied) and many pairs
with multiplicity 2–3.

special_pairs.cpp now reads the plane-size range from the table
(regression on table.in identical). Sample with table_heavy7 (m ≥ 6):
- H1 alone gives 81,188 survivors (14,218 at k=6). The first four H
  types took 54 s.
- Of 2,400 random H1 survivors, spec/strong certify 1,907. Couplings
  '12,11,7:2,4;11,12,7:4,2' certify 491 of the remaining 493.
- The last 2 sit at (12,12,7), slack 2, where no exact coupling
  exists yet.

Needed next:
(a) A slack-s coupling: binary site indicators o_c ≤ V_c ≤ 2o_c, at
    most s empty sites, and (c0,c1,E) from the edge model at each
    E ∈ [26, 26+s], branched per triple. This means generalising
    special_cert.certify to extra variables.
(b) A full heaviest-pair run with certificates (est. 20 CPU-min to
    enumerate, about 1 h to certify).
(c) The six spread profiles. Idea: take the two LARGEST planes as the
    pair whatever m is. At (14,14) both are 2-regular (3,110,940
    labelled boards), so check_special_pairs-style enumeration is
    cheap. (13,13) and (12,12) need a size estimate first.

#### k=7 iteration 2: slack couplings, tie-break, P*, and the stall

- **Slack-s coupling (exact).** special_cert.system_slack adds site
  indicators o ≤ V ≤ 2o on U-empty cells, exactly E−26 empty sites,
  and exact c0, c1. certify/refute now take any variable set. A JSON
  argument maps 'p0,p1,m' to all attainable [c0,c1,E], and every
  triple must be refuted. Regression: A's 132 hardest pairs still give
  28/40/64, and [3,3,26] via JSON reproduces the 64. On the 493 hard
  k=7 samples (including the two at slack 2), all are refuted with
  cross_heavy7.json.
- **Complete coupling data.** `special_k K OUT heavy` now records every
  (c_i,c_j,E) at every key, up to 158 per key, 8 min.
- **Tie-break.** Among heaviest pairs, any pair with a larger size sum
  must be strictly lighter.
- **Bulk enumeration.** The first bulk run with the old table gave
  11,175,693 survivors (598 s, 12 shards). 8.59M sat at (10,10,6),
  slack 3, and 36% of a sample there was unrefutable. All (10,10,6)
  came from one profile P* = (14,14,10,10,9,9,9) of A+{023,123}.
- **P* handled by its two 14-planes (LARGEST rule).** Its table
  (table_largest7.in) covers m = 3..14, and P* is excluded from the
  heavy table. In the new heavy table (build/a7/special7/tb), (10,10,6)
  is gone and (14,14,6) has slack 0.
- **check_special_pairs prune.** It now prunes when |G| cannot reach
  the table's minimum (regression: shard 0 of family A identical). The
  P* run (4 F types × all 2-regular G) gives 252,629 pairs and 27,203
  survivors in 50 s.
- **P* certificates.** m = 4..6 are all refuted. **m = 3: 15,278 of
  18,887 unrefuted** (15 min on 12 cores). This is the spread
  solution: two full planes sharing 3 sites, e23=3, e45=e46=e56=3,
  E=26.
- **Partition bound (dropped).** Four disjoint windows plus a cross
  rejected 0 pairs. The LP duals use overlapping windows with
  U[R]=8 at weights 1, 1/2, 1/4. Reverted.

**Status of k=7.** Blocked by P* at m=3, and by the cost of certifying
the bulk (old run: 2.6M non-(10,10,6) survivors; at ~44 pairs/s that
is ~16 h). The other five spread profiles have not been run yet: m=5
keys for four of them, (11,12,2) for the non-five-fold profile.

Ideas for the next iteration:
1. P* at m=3: both 14-planes are 2-regular, and 15k explicit pairs
   remain. Try a three-plane aggregate (add plane 2 or 3 of size 10,
   whose edges to 0 and 1 are tiny), or the bad-triple slab caps
   applied geometrically to {0,i,j}.
2. Throughput: warm-started GLOP re-solves, or C++ exact dual checks
   using the U[R]=8 window structure.
3. Agenda item 4 (uniform exclusion of the nine-point ceiling) may now
   be the better investment than finishing k=7.

#### k=7 iteration 3: uniform caps fail; P* at m=3 is refutable but costly

- **Uniform cap (agenda item 4, naive form): negative.** The maximum
  number of doubled sites in a slab with all 3×3 sums ≤ 9 and row/col
  sums ≤ 6, from CP-SAT:
  - proven optimal for T = 18..25: 9,9,10,10,11,11,12,12;
  - for T = 26..35: incumbents 12,12,12,10,10,9,8,7,7,7, with proven
    upper bounds 13..16.

  With such caps on all 35 triples, Σ over triples of q = 5E allows
  E ≫ 26. Item 4 therefore needs caps for good slabs that use their
  structure, not the box ceiling alone.
- **P* at m=3 is rigid.** It has exactly 8 edge solutions, all with
  e45=e46=e56=3 (at the cap Q(27)=9), e0k=e1k=0 for k=4,5,6 and E=26.
  So B4,B5,B6 avoid F∪G entirely. Under the aggregate they reduce to 4
  signatures (e02+e03, e12+e13, e23, Σe_ik) =
  (1,1,3,9), (2,2,4,6), (3,3,5,3), (4,4,6,0).
- **Split aggregate (scratch: split.py).** W = B4+B5+B6 and X = B2+B3.
  Per-cell indicators: W+X = 1+d (all sites occupied), w2/x2 for
  doubles. Counts: #w2 = 9, #x2 = e23, #d = 9+e23+Σe_ik, and the
  crossings of X on F', G'. Window cuts (from box ceilings):
  - W ≤ min(3·min(6,9−u), ⌊3(9−h)/2⌋, 9);
  - X ≤ min(2·min(6,9−u), 9−h);
  - 3X+W ≤ 27, 3X+4W ≤ 54, 3X+2W ≤ 6(9−h);

  with h = max(F[R],G[R]), plus rows W ≤ 6, X ≤ 4. **All 120 sampled
  m=3 pairs were refuted exactly.** Cost is ~12 CPU s per pair (some
  need ~100–200 B&B nodes on (1,1,3,9)), so all 15,278 would take
  ~4 h on 12 cores. Neither most-fractional branching
  (special_cert.refute(mostfrac=True), now optional) nor the slab
  {4,5,6} certificates on W's row types reduced the node counts.
- **Cost summary for an exact k=7.** P* m=3 ≈ 4 h; bulk ≈ 2.6M pairs
  ≈ 16 h at the present certificate rate. Spread profiles at m=5 and
  the non-five-fold profile at (12,11,2) still need measuring. **An
  exact k=7 needs a faster certifier** (C++ LP, or warm-started GLOP)
  before it is worth running.
- **Spread profiles at m=5: the catalogue explodes.** Command:
  `bash a7/special_pairs_sharded.sh build/a7/special7/spread/table5.in build/a7/special7/spread/H5.txt build/a7/special7/spread/sh 11`
  (table5.in has keys (12,12,5), (13,13,5), (13,14,5), (14,13,5), all
  slack 0; 11 H types with 5 edges). I stopped it after ~4 min wall,
  with 7 of 11 shards finished. Those 7 shards alone gave 16.7M pairs
  and 1.53M filter survivors; in total there were already 5.70M
  survivor lines. Two H types (`00 11 21 32 42` and `00 11 22 12 23`)
  pass only 53 of 412,301 pairs each. The paths with a degree-2 row
  pass about 15%. At m=5 the forced-empty filter is weak, because a
  common part of only five sites leaves U far from the window caps.
  The full run would be well over 10M survivors, which is days of
  certification at present rates. **Not brute-forceable.** A spread
  family needs a bound that does not go through one special pair.

- 20 Dec, iteration 3: P* m=3 is refutable exactly in a sample (split
  aggregate, a7/special_split.py, 120/120), but costs ~4 h. The spread
  profiles at m=5 explode (>5.7M survivors, run stopped). Uniform box
  caps are useless (Q up to 12–16). **Climbing stalls at k=7** without
  a faster certifier and a non-pair bound. Next: agenda item 4 with
  good-slab structure, i.e. caps on doubled sites for slabs whose
  triple is good, derived from the ≤9 ceiling plus the slab's own
  axis-legal structure.

#### Agenda item 4, per-slab form: negative

- I took test_box_recurrence's Fano row weights and maximised the slab
  score under the nine-point ceiling with the overlap restriction
  removed, so good slabs are allowed. This used check_box_many.cpp with
  `overlap` switched by an env var (scratch copy only; repo source
  unchanged). Control with overlap on: excluded at bound 0, as in the
  repo. Bisection gives an **unrestricted maximum of exactly 44194**:
  bound 44193 has a counterexample and 44194 is excluded, each run
  under 1 s.
- At 75 a Fano system's seven triples need a total of ≥ 17778, i.e.
  ≈ 2540 per triple. One good slab can supply 44194, so a single good
  triple per system pays for the whole system, and the inequality
  says nothing beyond "some triple is good". The same thing happened
  with the doubled-site caps (Q up to 12–16 against an average demand
  of 130/35 ≈ 3.7).
- **Conclusion.** Any bound of the form "each slab ≤ B, summed over
  triples" is off by a factor of about 17 in this certificate family.
  A uniform exclusion of the nine-point ceiling must couple slabs (the
  same plane appears in 15 triples) rather than bound them one at a
  time. That is what the special-pair pipeline does, but only for two
  planes.

- 20 Dec, iteration 3 (cont.): item 4 per-slab form is negative (max
  score 44194 vs. need ≈ 2540/triple). All four agenda items are now
  stalled or exhausted in their cheap forms. The one concrete lever
  left is engineering: a C++ certifier at ~1 ms/pair, with float LP
  for the duals plus exact integer verification of the Farkas vector.
  At that rate the whole k=7 catalogue (≈ 2.6M bulk + 15k P* + ≳ 15M
  spread) would take a few hours. Next iteration: build it, validate
  it against the Python certificates on family A (69,823 survivors,
  0 unrefuted), and time it.

#### k=7 iteration 4: a fast certifier (a7/special_fastcert.py)

- **Where the time went.** Profiling special_cert on 299 family-A pairs
  gave 84 ms per pair. About 95% of that was pywraplp model building
  in Python (≈1250 `s.Add(sum(...))` rows per LP), not the solve.
- **Fix.** Each process keeps one GLOP model as a template.
  - The 1241 rows every system starts with (1225 windows, 14 row and
    column sums, two `need` rows) are built once. Per LP, only
    right-hand sides and variable bounds change.
  - Coupling and site-indicator rows go into reusable slots, whose
    coefficients are rewritten for each LP.
  - Systems of another shape (special_split) get a model built once
    per system with the low-level API and reused across that system's
    B&B nodes.
  - If GLOP's warm re-solve is not OPTIMAL (special_split hit
    MPSOLVER_ABNORMAL), the LP is re-solved on a fresh model. If that
    also fails, the node yields no certificate.
- **Soundness.** The exact Fraction Farkas check is unchanged. It uses
  the canonical (A, b, lo, hi) from special_cert.system / system_slack
  and only takes the LP's multipliers by row index, so a template
  error could only lose certificates, never create one.
  `special_fastcert.install()` swaps special_cert.certify, so job() and
  refute() are otherwise identical.
- **Regression on family A** (12 workers), each run against the stage
  counts of cert1.log/cert2.log:
  - surv2.txt: spec 68917+726+4, strong 112, strong+coupled 64,
    unrefuted 0. Identical stage counts, in 18.4 s (was 196 s).
  - surv1.txt: identical, in 19.5 s (was 203 s).
  - With 'none': 64 unrefuted, as before.

      .venv/bin/python -m a7.special_fastcert build/a7/special/surv2.txt
      .venv/bin/python -m a7.special_fastcert build/a7/special/surv1.txt
      .venv/bin/python -m a7.special_fastcert build/a7/special/surv2.txt none

- **special_split** now uses the fast certifier, with SLABCERT=False.
  On 6 sampled P* m=3 pairs, all are refuted either way. It takes
  3.4 s/pair without the slab rows and 8.0 s with them. The time is now
  in GLOP itself (≈80 ms per solve, ≈60 B&B nodes per pair). 15,278
  pairs at 3.4 s on 12 cores is ≈ 72 min, so it is run in two halves.
- **Bulk re-enumeration with the tie-break table** (P* excluded):

      bash a7/special_pairs_sharded.sh build/a7/special7/tb/table_heavy7.in build/a7/special6/H6.txt build/a7/special7/bulk2 12

  Wall time 470 s. 2,583,645 filter survivors. (The script's
  pairs/pass awk line prints "pass 0"; the field parsing is wrong, but
  the survivor count is right.)
- **Bulk certification: aggregate-feasible pairs at (12,12,6).**
  - I started the full run
    (`special_fastcert bulk2/surv.txt tb/cross_heavy7.json`) and
    stopped it after 30 min, by which point it had 13,842 unrefuted
    pairs: 13,790 at (12,12,6) and 26 each at (13,12,6)/(12,13,6).
  - A sample of 10 of them is also unrefuted by the original
    special_cert, and quickly. So the strong+slack aggregate has an
    integral point; these are not certifier artefacts.
  - A systematic sample of 2,003 bulk pairs (every 1,290th) gives spec
    1607, strong 71, strong+slack-coupled 306, unrefuted 19 (all at
    (12,12,6), i.e. 1.5% of that key's 1,286), at 9.4 ms/pair on one
    core.
  - Extrapolated: ≈ 24k bulk pairs at (12,12,6) need a stronger
    test, and the rest of the bulk would take ≈ 35 min on 12 cores.
  - (12,12,6) has slack 1 and 10 attainable (c0,c1,E) triples, from
    (2,3,26) to (5,5,27).
- **GLOP noise.** An ABNORMAL solve logs one line per value read
  (≈1,300 per failure). That filled a 450 MB log from only about 0.6%
  of pairs needing a retry. Values are no longer read after a failed
  solve. The family-A regression is still identical (20.8 s).
- **Next.** Generalise special_split, the per-edge-solution W/X split,
  to the (12,12,6) profiles: find which families and profiles feed
  that key, enumerate their edge solutions with e01=6, and split the
  five planes by their edges to 0 and 1.

- 20 Dec, iteration 4: fast certifier built and regression-tested on
  family A (identical stage counts, ~10× wall). Bulk re-enumerated
  (2,583,645). About 1.5% of (12,12,6) is aggregate-feasible (real, not
  an artefact). P* split now 3.4 s/pair. k=7 still open: (12,12,6)
  needs a split aggregate, plus P* m=3 (≈72 min), the spread profiles
  (m=5, ≳10M pairs) and (12,11,2).
- **(12,12,6) probe, sampling only (CP-SAT, not a proof).**
  - Model: the five remaining planes as separate 0/1 matrices.
    - Each plane has row/column sums ≤ 2, and each site has
      Σ_k B_k ≤ 2−U.
    - All box ceilings hold per window: B_k ≤ 9−u,
      B_a+B_b ≤ 9−max(F,G), B_a+B_b+B_c ≤ 9.
    - Total 75−24, exactly E−26 empty sites, crossings c0, c1, and
      planes sorted by size.
  - All 8 aggregate-feasible (12,12,6) pairs tried are INFEASIBLE for
    every one of the 10 (c0,c1,E) triples, at 20–90 s per pair with 8
    workers. The first run wrongly capped plane sizes at 12; without
    the cap, 2 pairs were re-run and are still infeasible.
  - So the gap is the decomposition of V into five boards, which the
    aggregate (and its LP) cannot see. Every window cut in the per-plane
    model is already implied for V by the Vmax caps.
  - An exact version needs per-plane branching. The cost is the
    question: about 24k pairs × 10 triples.
  - The probe script is kept at
    /private/tmp/claude-501/s/613512511665/scratchpad/planes5.py (copied to a7/special_planes5_probe.py) and
    is the copy to use.

#### k=7 iteration 5: P* m=3 first half, and a split for (12,12,6)

- **P* m=3, first half (exact).** `special_split pstar3.part00`
  (7,639 pairs, fast certifier, SLABCERT off, cap 3000 nodes):
  7,617 refuted, 22 hit the node cap on signature 0 = (1,1,3,9).
  Wall 2251 s. 0 GLOP failures. Remaining pairs are in
  build/a7/special7/tb/pstar3.left00.
- **Who feeds (12,12,6).** Scanned every live family and profile
  (P* excluded) and every pair with sizes (12,12) at m=6, E ≥ 26,
  under the tie-break model (`python3 a7/special_feed_scan.py`, 8 min,
  4 workers). There are exactly two feeds, both in the family
  A+{023,123} with pair (0,1):
  - (12,12,10,10,9,11,11): 3 edge solutions;
  - (12,12,12,12,9,9,9): 55 edge solutions.
- **a7/special_split_gen.py.** This is the split aggregate generalised
  to any slack.
  - Groups: X = B2+B3, W = B4+B5+B6.
  - Indicators: o, d, w2, x2 on empty cells; X+W ≤ 2−U on every cell.
  - Every crossing count is split by group.
  - Window cuts come only from box ceilings over the 2+3 grouping.
  - Both orientations of the pair are included.

  The two feeds give 23 signatures. Their (c0,c1,E) set equals
  cross_heavy7.json's list for (12,12,6) exactly, which cross-checks
  the scan against special_k. On the open (12,12,6) pairs from the
  2,003 sample, the first 5 are refuted at ≈2.8 s/pair (contended
  CPU). ≈24k open pairs would take ≈1.6 h on 12 cores, so they run in
  chunks.
- **P* m=3, second half (exact).** `special_split pstar3.part01`:
  7,621 refuted, 18 capped on signature 0. Wall 1944 s.
- **The 40 capped pairs.** `python3 a7/special_split_retry.py
  build/a7/special7/tb/pstar3.left 0` (node cap 60000) refuted all
  40, using up to ≈7,000 nodes on signature (1,1,3,9). Wall 1094 s.
  **All 15,278 P* pairs at m=3 are refuted by exact certificates.**
  Together with m=4..6 from iteration 2, the P* profile is closed for
  its pair catalogue, which is the 252,629 pairs from
  check_special_pairs, LARGEST rule. An independent second
  enumeration of the P* catalogue is still to be done.
- **Bulk certification (exact, complete run).**

      .venv/bin/python -m a7.special_fastcert build/a7/special7/bulk2/surv.txt build/a7/special7/tb/cross_heavy7.json

  All 2,583,645 pairs, 3026 s on 12 cores. Results:
  - m=6: spec 1,629,802, strong 84,593, strong+slack-coupled 324,720,
    **open 21,602**;
  - m=7: 439,081 / 22,158 / 42,130 / 0;
  - m=8: 19,193 / 218 / 124 / 0;
  - m=9: 24 spec.

  The open pairs (bulk2/open.txt) are 21,550 at (12,12,6) and 26 each
  at (12,13,6) and (13,12,6).
- special_split_gen now asserts that its input key is (12,12,6). Its
  signatures assume that key's sizes. On another key the size
  equations would make every system infeasible and "refute" pairs
  unsoundly. The (12,13,6) pairs need their own feed scan.
- The (12,12,6) open pairs are being run in 4 chunks of ≈5.4k
  (bulk2/o1226.00..03, logs sg00..03).
- **(12,12,6) chunk 00 (exact):** `special_split_gen bulk2/o1226.00`
  refuted all 5,388 pairs against all 23 signatures. Wall 1206 s.
- **Feeds of (12,13,6)** (`python3 a7/special_feed_scan.py 12,13 6`):
  four feeds in two families, all with pair (0,1):
  - A+{023,024}: (12,13,10,10,10,10,10) and (13,12,10,10,10,10,10),
    1 solution each;
  - A+{023,123}: (12,13,11,12,9,9,9), 2 solutions, and
    (12,13,10,10,10,10,10), 24 solutions.
- special_split_gen now takes the key from the environment
  (`SPLIT_KEY=a,b,m`, default 12,12,6) and keeps a feed list per key.
  Each feed carries its own family, and only orientations with
  (|F|,|G|) = (a,b) are kept. The crossing sets match
  cross_heavy7.json exactly for all three keys:
  - (12,12,6): 23 signatures;
  - (12,13,6): 10;
  - (13,12,6): 10.
- **(12,13,6) and (13,12,6) (exact):** all 26+26 open pairs are
  refuted.
- **(12,12,6) chunk 01 (exact):** all 5,388 refuted. Wall 1252 s.
- **The spread profiles are rigid** (`python3 a7/special_spread_sols.py`,
  CP-SAT). Every solution has E = 26.
  - (12,12,12,12,9,9,9): 3 solutions;
  - (13,13,10,10,9,10,10): 4;
  - (13,13,11,11,9,9,9): 46;
  - (13,14,10,11,9,9,9): 3;
  - in all four, e01 = 5 is forced;
  - the non-five-fold (10,12,11,11,11,10,10): exactly 1 solution,
    with e05 = e06 = 4, e23 = e24 = e34 = e56 = 3 and e12 = e13 = e14 = 2.
- **Spread m=5 certification rate (sampling).** I took 536 survivors
  from the stopped m=5 run (every 11,000th) and ran special_fastcert
  with cross_spread7.json.
  - (12,12,5): spec 131, strong 29, strong+slack-coupled 335, open 27
    (5%);
  - (13,13,5): 13 spec; (13,14,5): 1 spec.
  - 30 ms/pair on a contended core.

  For ≳ 10M survivors that is ≈ 7 h on 12 cores, plus a split
  aggregate for the 5% left open. **Not affordable as is.** The m=5
  catalogue needs a stronger C++ filter, for example the slack-0
  coupling (every site occupied, crossing counts fixed by the 3–46
  rigid solutions) pushed into special_pairs, before certification.
- **(12,12,6) chunks 02 and 03 (exact):** all 5,388 + 5,386 refuted.
  Walls 1200 s and 1202 s. **All 21,602 open bulk pairs are now
  refuted**, so all 2,583,645 bulk pairs (tie-break heavy table, P*
  excluded) have exact certificates.

**Status of k=7 after iteration 5.** Exact so far, with one enumerator
each:
- the bulk heavy-pair catalogue;
- P* (all m).

Still open:
1. the four A-family spread profiles at m=5 (≳10M pairs; a stronger
   C++ filter is needed first);
2. the non-five-fold profile (10,12,11,11,11,10,10), which has one
   rigid solution with e05 = e06 = 4;
3. independent checks: check_special_pairs on the bulk and on P*, a
   second feed scan, and the standard controls.

- 20 Dec, iteration 5: P* m=3 closed (15,278 pairs, all exact; 40
  needed a 60k-node cap). Bulk certified in full: 2,562,043 by the
  aggregate and 21,602 by the per-key split aggregate. Feeds of
  (12,12,6) and (12,13,6) were scanned. Spread profiles were shown to
  be rigid but are still unaffordable at m=5. Next: a C++ slack-0
  coupling filter for spread m=5, the non-five-fold profile, then the
  independent checks.

#### k=7 iteration 6: independent checks begin

- **A free-cell filter for spread m=5 does not help.** At slack 0
  every empty site is occupied, and the crossings c0, c1 and the extra
  doubles D = E−m−c0−c1 are fixed. All of them must sit on cells
  outside every tight window (zeros = cap). On the 536-pair sample this
  cut 0 of 536. Cheap local filters do not touch the spread volume.
- **Second enumerator on the bulk.**
  - Plane-0 types for sizes 11..14 are taken from box_planes.graphs(7):
    54/41/11/4 types, 110 in all. The 12..14 counts equal F.txt's
    exact canonical-form list (41/11/4), so the two type derivations
    agree.
  - Bulk survivors have |F| ∈ {11,12,13,14}
    (219,126 / 2,146,150 / 217,992 / 377), so sizes 11..14 suffice.
  - Run: `bash build/a7/special7/check/run.sh`
    (check_special_pairs with tb/table_heavy7.in, 12 shards).
  - Both enumerators count orbits of ordered pairs (F,G) under S7×S7,
    so their survivor counts per key must agree.
- **check_special_pairs had |G| ≥ 12 hard-coded** (`n>=12`), which was
  enough for family A. The first run therefore missed (11,11,8) and
  every (12,11,·) key; all other keys matched. It now uses the table's
  minimum |G| (`n>=gmin`), which is identical for all earlier tables
  (minimum 12 or more).
- **Re-run (exact count check):** wall 1518 s; 2,583,645 survivors.
  **Survivor counts per (|F|,|G|,m) key equal special_pairs' bulk2
  counts on every key** (`diff keys1.txt keys2.txt` is empty). The
  second set (check/surv.txt) is now being certified as well, since the
  two enumerators' representatives differ.
- **Second set certified like the first.**
  `special_fastcert check/surv.txt tb/cross_heavy7.json` gives the same
  stage counts as bulk2 on every m. 21,602 pairs are open (21,550 at
  (12,12,6), 26+26 at (12,13,6)/(13,12,6)); 3052 s.
  - The 52 (12,13,6)/(13,12,6) pairs: refuted by special_split_gen.
  - (12,12,6) half 00: all 10,775 refuted, 2407 s.
  - (12,12,6) half 01: running.
- **Feed scan, independent check (solver-free).**
  `python3 -m a7.check_feed_scan 12,12 6` and `... 12,13 6`:
  - families come from special_k.families (count checked by
    Burnside);
  - profiles come from check_special_six.reps, a separate
    implementation;
  - feasibility is an exact DFS with the tie-break caps.

  The feeds found are exactly those in special_split_gen.FEEDS_BY_KEY:
  2 for (12,12,6) and 4 for (12,13,6), 1m46s each. An exact DFS
  enumeration of every feed's edge solutions also equals the CP-SAT
  list used by special_split_gen: 3, 55, 1, 1, 2, 24 solutions,
  identical as sets.
- **(12,12,6) half 01 of the second set (exact):** all 10,775 refuted,
  2500 s. **The second enumerator's 2,583,645 survivors are all
  refuted too**, by the same stages. The k=7 bulk is verified
  end to end with two enumerators.
- **P* second enumeration** (special_pairs with H types m=3..11 from
  graphs(7) with windows ≤ 4, 139 types, tb/table_largest7.in):

      bash a7/special_pairs_sharded.sh build/a7/special7/tb/table_largest7.in build/a7/special7/pstar2/H.txt build/a7/special7/pstar2/sh 12

  Running. To compare with check_special_pairs' 252,629 pairs /
  27,203 survivors per key.
- **P* second enumeration (exact count check):** special_pairs, wall
  113 s. 252,629 pairs and 27,203 survivors; **per-key survivor counts
  equal check_special_pairs'**: (14,14,3..6) =
  18,887 / 7,290 / 975 / 51. With tb/cross_largest7.json the aggregate
  gives identical stage counts to the first set: m=3 spec 1235,
  strong 238, slack 2136, open 15,278; m=4..6 all spec. 123 s. The
  15,278 open m=3 pairs are now going through special_split in two
  halves (pstar2/split00, split01).

#### k=7 completion: matching row and column histograms (exact)

**Result.** The four outstanding spread profiles of A+{023,123} and
the exceptional non-five-fold family are excluded. Together with the
bulk and P* results of iterations 5–6 this excludes exactly seven
qualifying triples. Under the nine-point box ceiling there must be
**at least eight qualifying triples per axis**. No change to 74–84.
The new proof replaces the proposed m=5 pair catalogue run. Do not
run that catalogue to finish these profiles.

**Coverage.** weave_cover.cpp independently checks the low-multiplicity
branch of the earlier special_k scan. The family list is from special_k,
34,650 labelled seven-triple Fano covers in 38 orbits, with Burnside
check. Give each level a size from 0 to 14, total 75. Each of the 28
nonqualifying triples must have total ≤34. Keep the least profile
under the family stabilizer. The edge DFS subtracts assigned counts
from the two degrees and all applicable triple caps Q. The sum of
individual remaining edge maxima bounds what can still be placed.
With every edge ≤5, 8,306 profiles and 19,276,937 DFS nodes leave six
profiles (0.67 CPU s). This matches the earlier spread scan. The five
below and P* exhaust them. The previous heaviest-pair bulk covered
maximum multiplicity ≥6 outside P*. The prior largest-pair proof covers
P* at all multiplicities, including 3. The first P* proof was complete
in iteration 5. The separate P* rerun mentioned at the end of iteration
6 is not claimed complete here and is not used by this new check.

**Local condition.** A bad slab has three x levels. Its projected
matrix M on yz has entries 0..2, row and column totals ≤6, every
3×3 sum ≤9 and no two 3×3 squares of sum nine sharing ≥4 units.
A shared cell contributes its full multiplicity. For each of the
following (T,q) = (sum, number of twos) we enumerate such matrices.
For each matrix store ONE histogram of 14 items, combining its seven
rows and seven columns. An item is (h,q') = (line sum, number of twos
in that line), encoded as 10h+q'. Taking the two orientations from
unrelated matrices would lose the essential constraint.

    T  q   first leaves   seconds    second column calls  leaves    seconds
    33 2       12          .0025                 252566       83      .0209
    32 3       21          .0139                3253585      720      .3039
    31 4       83          .0728               22342607     3582     3.0501
    30 5      219          .1871              101844543    12797    15.2270
    29 6       68          .2345              161143724     2640    24.7070
    28 7      127          .2404              193217077     3780    32.4848
    27 9        2          .0441                4655095       12      .3883

The first generator orders rows by (sum,twos) decreasing, then takes
the lex greatest row-major representative with that order over all
column permutations and row ties. It reuses box_neighbors.cpp with
the main function guarded. The independent generator instead orders
columns by sum, orders rows by equal prefixes, and assigns distinct
bits to the units in each column. Counts are leaves, not isomorphism
classes. The sets of combined histograms agree exactly.

**Global certificate.** For a given edge vector, each yz site bears
a subset of at most two x labels. Its inventory consists of e_ij
copies of {i,j}, p_i−degree(i) copies of {i} and E−26 empty sites.
All 57 vectors below have E=26. A perpendicular plane (fixed y or
fixed z) takes seven sites from this inventory, using each x label
at most twice. For each bad triple with a catalogued key, restrict
its row type to those seen in that catalogue. Ignore other triples.

Assign integer prices to site types and, separately for each tracked
triple, to its row types. Give each perpendicular plane the sum of
its seven site prices plus one row price per tracked triple. If L is
the minimum over possible planes, all fourteen planes cost at least
14L. On the other hand each site occurs twice, and for each tracked
triple the fourteen row prices must come from a single combined
histogram. An upper bound U is twice the inventory cost plus the sum
over triples of their maximum histogram cost. Every case gives
14L > U. This argument couples all tracked slabs at once.

    family/profile          edges  CP branches  DFS nodes  planes checked  min 14L−U
    A 12 12 12 12 9 9 9       3       218         25623        1040         36596980
    A 13 13 10 10 9 10 10     4       395         32418        6179         26656190
    A 13 13 11 11 9 9 9      46      2553         30554       37045          6666624
    A 13 14 10 11 9 9 9       3        56           582         437         34724979
    NF 10 12 11 11 11 10 10   1        19          5979         314         44148126

A here means 012,013,014,015,016,023,123. NF means
015,016,056,123,124,134,234. Both use the full edge cap five, even
for NF. GLOP proposes the prices and CP-SAT lists edge vectors in
weave.py (6.08 s total). check_weave.py uses no optimizer. It repeats
the edges by exact DFS, compares both slab catalogues, enumerates
planes by site multiplicities rather than ordered site choices and
checks all prices with Python integers (8.75 s). The generated JSONL
certificates can be regenerated with the commands below. Standard
controls returned 2/14/4898, zero one above, and the saved-74 trace.

    d=build/a7/weave
    mkdir -p $d
    python3 -u -c 'from a7.test_seeds import controls; controls()' >$d/controls.log 2>&1
    clang++ -std=c++17 -O3 -mcpu=native a7/weave_slabs.cpp -o $d/slabs
    clang++ -std=c++17 -O3 -mcpu=native a7/check_weave_slabs.cpp -o $d/check
    clang++ -std=c++17 -O3 -mcpu=native a7/weave_cover.cpp -o $d/cover
    for t in 33 32 31 30 29 28 27; do $d/slabs $t $((35-t+(t==27))) >$d/m$t; done 2>$d/counts
    for t in 33 32 31 30 29 28 27; do $d/check $t $((35-t+(t==27))) >$d/c$t; done 2>$d/check-counts
    .venv/bin/python -c 'from a7.special_k import families,triples,stab,burnside
    n,fs=families(7)
    assert n==34650 and len(fs)==burnside(7)==38
    for s in fs:
        g=triples(s)
        print(len(stab(g)),*[i for t in g for i in t],*[i for p in stab(g) for i in p])' >$d/fams
    $d/cover <$d/fams >$d/live
    .venv/bin/python -u -m a7.weave >$d/proof.log
    python3 -u -m a7.check_weave >$d/verify.log

**Consequence without the global ceiling.** Mark an x triple if it
contains a box of size ≥10 OR two distinct nine-point boxes sharing
at least four points. All unmarked triples obey the bad-slab conditions.
The Fano recurrence proof still forces a mark in every Fano system:
otherwise its seven slabs alone obey the certified inequalities.
If at most seven triples are marked, pad to seven arbitrarily. The
low-multiplicity scan and histogram certificates only constrain the
28 triples outside that cover. Thus if no two parallel planes share
more than five projected sites, the only possible profile with at
most seven marks is P* up to relabeling. This does not apply the
earlier global-ceiling P* or bulk refutations to unrestricted sets.

**Exploration only.** On P* with maximum multiplicity five or less,
685 edge vectors survived. A pilot pricing every 50th vector found
candidate separators on 13/14, with index 650 open. The two extra
first-enumerator catalogues (27,8) and (27,7) had 71 and 11,396
leaves and were not part of the proof. No further run is pending
from this session. The larger research question is how to constrain
marked slabs themselves, especially those containing ten or more.

- 20 Dec, loop resumed after the k=7 completion above (commit babbd45,
  another session: weave histogram certificates close the spread
  profiles and NF, giving ≥ 8 qualifying triples per axis under the
  ceiling). My runs from iteration 6 are an extra cross-check only:
  - P* second-set split: half 00 all 7,639 refuted (2363 s), half 01
    running.
  - WRITEUP: added a note on Wessel's reported a(7) ≤ 82 (8af446e).

  Next: agenda item 3 at k=8. Classify the Fano-hitting 8-sets up to
  S7 and run the edge model per family; if any survive, try the weave
  histogram certificate before any pair catalogue.

#### k=8 measurement (loop, after the k=7 completion)

- **Classification.** `.venv/bin/python -m a7.special_k 8 build/a7/special8`
  (770 s):
  - 430,045 labelled Fano-hitting 8-sets in 204 orbits; Burnside gives
    204 too;
  - **53 families survive the edge model**, with 5,096 live profiles
    out of 21,319;
  - 43 families have a five-fold pair. 10 do not, and each of those
    has exactly 1 live profile;
  - special-pair union table: 92 keys, min m 2.

  For comparison, k=7 had 38 / 11 / ≈770 / 1.
- **Weave histogram certificates, pilot (GLOP separators only, no
  integer check yet; a7/weave_k8_pilot.py).** This reuses weave.py's
  (T,q) slab catalogue m27..m33 and its certify(), with the family's
  bad triples. Edge vectors are enumerated with cap 14.
  - **The 10 no-five-fold profiles:** 9 are separated. Each has 1 edge
    vector, tracking 21–25 triples. The tenth,
    (12,10,11,11,11,10,10) in {015,016,023,024,034,056,156,234}, has
    33 edge vectors and 12 are open.
  - **Five-fold families (sample: 6 families, 12 profiles, ≤60 edge
    vectors each):** the edge-vector counts are 2 to 80,590 per
    profile, and 10–100% of the tested vectors are open. The weave
    catalogue only holds tight (T,q) keys and was built for edge caps
    ≤ 5. It does not replace the heavy-pair pipeline here.
- **Assessment.** k=8 would need the k=7 pipeline (heaviest-pair
  catalogues per key, split aggregates, weave for the spread residue)
  over 43 families, with several times the k=7 volume. **The climb is
  no longer cheap.** Per agenda item 3 this is the stopping point. The
  better next investment is the ten-point-box case (see the discussion
  in the session), which this relaxation cannot exclude in principle
  (box_ten_example.txt).

- 20 Dec, k=8 measured: 53/204 families live, 5,096 live profiles;
  weave kills 9/10 no-five-fold profiles but not the five-fold bulk.
  Climb stopped here (no longer cheap). Next is a decision for the
  user: scope the ten-point-box case, or invest in a k=8 pipeline.

#### Agenda item 5: scoping the ten-point-box case

**Step 1 (exact count).**

    c++ -O3 -std=c++17 -mcpu=native -o build/a7/tenbox/tenbox a7/tenbox.cpp
    build/a7/tenbox/tenbox 10 > build/a7/tenbox/count10.txt     # 2m08s

- Boxes are taken up to the 48 cube symmetries: 42,875 placements,
  **1,330 classes**.
- For each class the program lists the collinear triples among its 27
  real points (exact cross products) and counts legal subsets of each
  size by DFS.
- Control: {0,1,2}³ has 49 collinear triples, maximum 16, and exactly
  2 sixteen-point sets, matching the n=3 control.
- Labelled patterns summed over all placements:
  - 10: 8.53e10, 11: 7.12e10, 12: 4.27e10, 13: 1.78e10;
  - 14: 5.01e9, 15: 9.11e8, 16: 1.03e8;
  - 17: 7,072,320, 18: 331,040.

  That is ≈2.3e11 patterns of size ≥10, ≈5e9 up to symmetry. Spread-out
  boxes reach 18, the axis-line cap (nine axis lines × 2).

**Step 2 (sampling only, a7/tenbox_seedprune.py).** Sample: 300
random legal 10-point patterns from random boxes.
- Lines through two pattern points forbid only 45 / 68 / 124 of the
  other 333 sites (min / median / max).
- The best axis-line upper bound on the total stays at 95 / 98 / 98,
  against the 75 needed.

A ten-point seed barely constrains the rest of the cube. Each
extension is essentially the full 75 problem, and there are ≈5e9 seed
classes.

**Conclusion.** Exhaustive "fix the 10-box, extend to 75" is
infeasible. Nothing comparable to Wessel's ≤82 search, with its 1e9
joins at the much tighter target of 83, can be scaled to it. The
ten-point case needs structure, not seeds. Candidate directions,
untested:
- (a) Re-run the slab and box-count machinery with ceiling 10 instead
  of 9, adding real collinearity inside each 3-plane slab at its
  actual levels. Slab legality is intrinsic, so it can go into the slab
  catalogues, and box_ten_example (114 collinear triples) would
  then fail.
- (b) Count how many ten-point boxes a 75 must have. box_ten_example
  has 15. Forcing many overlapping ten-boxes may make them mutually
  incompatible geometrically.
- (c) Layer-profile arguments in Wessel's style, aimed at 75, which
  would need much stronger bounds than his four-layer 48.

- 20 Dec, agenda item 5: step 1 exact count, 1,330 box classes and
  ≈5e9 legal ten-plus patterns up to symmetry. Step 2 sampling: a
  10-point seed forbids ~68 sites and leaves the axis bound at ~98.
  Direct extension is infeasible. Stopped and reported as instructed.
  Next is the user's choice among (a)–(c) above.

#### Agenda item 6: ceiling-10 slabs with real collinearity (probe, negative)

`.venv/bin/python -m a7.slab10_probe` (CP-SAT, 120 s per run, 8
workers; SAMPLING ONLY, incumbents not proven optima). It maximises the
Fano slab score (test_box_recurrence weights) of one 3×7×7 slab at real
x-levels:
- axis caps on all three directions;
- every 3×3×3 box ≤ CEIL;
- optionally, every lattice line in the slab holds ≤ 2 points (all
  slopes).

| levels | ceil | constraints | incumbent | bound |
|---|---|---|---|---|
| 0,1,2 | 9 | axis only | 44194 | 104981 |
| 0,1,2 | 9 | legal | 20762 | 105000 |
| 0,1,2 | 10 | axis only | 68220 | 105000 |
| 0,1,2 | 10 | legal | 42217 | 105000 |
| 0,2,4 | 9 | axis only | 44194 | 104962 |

The axis-only ceiling-9 incumbent equals the exact maximum 44194 from
agenda item 4, which serves as a control. The log stopped after these
lines because the tee pipe died when the job was backgrounded.

**Conclusion.**
- Slab legality roughly halves the attainable score.
- A legal ceiling-10 slab still scores ≥ 42217, against the ≈ 2540 per
  triple a 75 must average in a Fano system (17778 / 7).
- Per-slab caps stay off by a factor of ≈ 16 even with real geometry.
  Step 1's catalogues would not change this, so they were not built.

The ceiling-10 idea can only work through coupling. It would need
either constraints on marked slabs, meaning those containing a 10-box,
that are strong enough to make every Fano system pay, or a joint
certificate over many slabs that share planes. weave did this for one
rigid profile at a time. Neither is a short step.

- 20 Dec, agenda item 6: probe only. Legality halves slab scores, but a
  legal ceiling-10 slab still scores ≥ 42217 (the need is ≈ 2540 per
  triple), so per-slab ceiling-10 certificates cannot work. Stopped and
  reported. The open direction is coupled certificates over marked
  slabs.

#### Agenda item 7: coupled certificates for the ten-point case (design + pilot, negative)

**Formulation (step 1).** This extends weave.py from rigid profiles to
arbitrary marking patterns.
- Fix an axis, its plane sizes p and doubled-line counts e. That fixes
  the site inventory: e_ij sites bearing {i,j}, p_i − deg(i) sites
  bearing {i}, and E−26 empty sites.
- Each of the 14 perpendicular planes takes 7 sites from the
  inventory. For every tracked triple t it then has one row type
  (h,q) of t's projected slab matrix.
- Tracked triple t gets a catalogue C_t of combined 14-line histograms
  (7 rows and 7 columns of one matrix):
  - unmarked t: the bad-slab catalogue (box ≤ 9, no qualifying
    overlap);
  - marked t: the relaxed catalogue (box ≤ 10, overlap allowed), plus
    no three collinear inside the slab at t's actual levels.
- Prices on site types and row types, as in weave, give
  14·min(plane) ≤ 2·inventory + Σ_t max over C_t.
- Separating every (p, e) of every marking pattern would prove that a
  75 with that marking does not exist. Covering all patterns (with
  forced marks in every Fano system) would exclude 75 in the
  relaxation strengthened by slab-internal collinearity.

**Pilot findings (step 2, sampling only).**
1. **Marking saturates.** `python3 -m a7.marks a7/box_ten_example.txt`
   (a7/marks.py): **all 35 triples on every axis are marked**, 14 by a
   ten-point box and 21 by the qualifying overlap. In the
   configurations this relaxation produces, unmarked catalogues
   contribute nothing, so a coupled certificate must work with every
   slab relaxed.
2. **Slab-internal collinearity does not shrink the histogram
   catalogues at all.** `python3 -m a7.coupled_pilot T q 012 024 036
   013` (a7/coupled_pilot.py) uses CP-SAT feasibility per histogram,
   with axis caps, box ≤ 9 and no three collinear at any slope inside
   the slab at real levels. The overlap condition was not imposed, so
   the kills are conservative. Over all seven weave keys,
   (33,2), (32,3), (31,4), (30,5), (29,6), (28,7) and (27,9):
   **0 of 69 histograms are killed at any of the four level triples**.
   Every histogram is realised by a fully legal slab. The relaxed
   (marked) catalogues are supersets, so legality would remove even
   less there.

**Conclusion.**
- The weave-style coupling cannot gain from real geometry confined to
  slabs. The row/column histograms, which are the only slab data the
  coupling sees, are insensitive to slab-internal lines.
- box_ten_example's 114 collinear triples must therefore lie mainly
  on lines through more than one slab of every axis, i.e. lines not
  contained in any three parallel planes. Per-slab catalogues cannot
  see those.
- A certificate for the ten-point case has to encode cross-slab
  oblique lines. That means plane-pair or plane-triple data at real
  levels (as in Wessel's crosses), not histograms.
- Step 3 was not reached: no separator exists to verify, because the
  catalogues are unchanged.

- 20 Dec, agenda item 7: design written. Pilot: marking saturates in
  box_ten_example (35/35 per axis), and slab-internal collinearity
  kills 0/69 weave histograms at 4 level triples. Coupled slab
  certificates cannot use real geometry. Stopped and reported. The
  remaining idea needs cross-slab lines at real levels.

## 20 Dec — Attack A, projected slabs and their common ordering

Correction to item 7. Among the 114 collinear point triples in
box_ten_example, 81 have a constant coordinate and 33 have none
(direct cross products). A histogram having a legal representative
says nothing about the legality of a particular representative.

Reproduce from the repository root with the existing build/a7/weave/m27..m33.

    .venv/bin/python -m a7.projected_lift
    .venv/bin/python -m a7.lift_probe
    .venv/bin/python -m a7.test_slab_join

Fixed coordinates, CP-SAT pilot. The example is cyclically invariant,
so one direction suffices. Keeping projection, real heights and plane
sizes, 23/35 fail. Keeping each board's row and column margins too,
35/35 fail. For weave representatives at heights 012 and plane sizes
as balanced as possible, only 68/532 pass in catalogue order. This
ordering is arbitrary and cannot be used for exclusion.

Allowing independent row and column permutations per slab, all 35
and all 532 have positive witnesses. lift_probe searches randomly
with a short time limit per order. Each success is checked directly
by cross products, projection and size. A miss would be inconclusive.
Local logs build/a7/lift/{fixed,orders}.log. These tests impose no
specified per-pair overlap counts.

The useful result is the exact two-projection obstruction in WRITEUP.
The two slabs 024 and 124 each lift separately (explicit orders in
test_slab_join), but cannot lift together at shared total 20. A second
enumeration with the ratio bitsets of relabel.cpp agreed on the nine
outer order pairs. The saved 74 passes the test with outer levels 2,3
and shared levels 0,1. The obstruction uses only planar lines.

Next test the frequency of the obstruction across independent relaxed
patterns. Keep the relative alignment of D and E. When min(D,E) sums
to more than h, the excess counts shared sites of the two outer boards.
At each such site D=E=1 and H=0 by the axis cap. Enumerate those sites
among entries D=E=1 before applying the same test. A single example
gives no estimate of the resulting search cost.

## 20 Dec — Four-plane joins, overlap and real-level pilots

For two overlapping projections D,E let h be the total size of the
two shared planes. The excess sum(min(D,E))−h counts the sites where
both outer boards are occupied. Those have D=E=1 by the axis cap.
Enumerate that many sites among the (1,1) entries, subtract their
indicator from the minimum to get H, and obtain the outer boards
as D−H,E−H. For each common row/column order surviving their planar
triples and the line bound on H, split H into two boards. For fixed
coordinates one can omit even h and branch directly on the at most
three site assignments per (D,E). check_join uses integer bitsets
of grid lines, independently of the CP-SAT code and line generator.

    .venv/bin/python -m a7.join_pilot
    .venv/bin/python -m a7.check_join
    .venv/bin/python -m a7.join_cores
    .venv/bin/python -m a7.test_join_pilot

**Fixed coordinates, saved 816 plane-only patterns, x levels 0123.**
CP-SAT at the given plane sizes rejects 570 via at least one of 012,
123 alone. Both lift separately for 246, but none lift together.
The independent size-free search rejects all 816. This also happens
on each of 1234,2345,3456. Dependence on spacing is large. At 0156
the size-free search admits 410 of 816. The saved 74 passes all 35
sorted four-level choices. Greedy deletion of paired site entries
leaves cores of 3–20 sites (median 9), 814 distinct as labelled.
These are inclusion-minimal for that deletion order, not minimum-size.
No profile is excluded by testing just its saved representative.

**Reordering pilot.** Rebuild the ordinary walk input using
a7.test_box_shift as in the earlier ten-box section if needed.

    d=build/a7/join
    mkdir -p $d
    clang++ -O3 -std=c++17 -mcpu=native a7/box_walk.cpp -o $d/walk
    for i in {1..20}; do
        $d/walk $i 500000 <build/a7/boxes/start | tail -1 >$d/w$i
    done
    .venv/bin/python -m a7.order_pilot

20 ordinary walks from the same start, seeds 1–20, final best excess
21–37. Use the two largest x planes as outer boards and the next
two as shared, ties by increasing x. Preserve h, allow arbitrary
common y,z permutations and any split of H without individual size
requirements. Outer overlap counts 0,1,2 occur 9,8,3 times.
All 20 pass the line bound on H. Only 17 pass an actual split into
planar boards. Zero pass the split with all slopes at the original
four x heights. This does not rule out other x placements in those
17. Control on the saved 74 passes, including scrambled axes with
overlapping outer planes.

The main gap is generating aligned pairs cheaply. Before attempting
a catalogue, measure how early partial projection entries prune
against the cost of generating them. Test on legal four-plane
prefixes as well as the 816, whose construction ignored oblique lines.

## Partial projection costs (20 Dec)

    .venv/bin/python -m a7.join_prefix
    .venv/bin/python -c 'from a7.join_prefix import volume; volume()'

On the 816 saved patterns, reveal paired entries D,E at levels 012/123
and solve on revealed sites only (unseen sites may be empty). First
infeasible prefix medians are 26 in row order, 28 by increasing squared
distance from centre, 36 by decreasing distance. Row order kills 0,
0, 212, 555, 772, 814, 816 by the ends of rows 1 through 7 respectively.
The saved 74 passes all orders.

Even restricted to six points in a 4×7 row there are 28,360 distinct
pairs of projection rows (independently matched by direct determinant
checks over all six-subsets). Any two rows are compatible, giving
804,289,600 prefixes. Sample one million independent stacks of four
uniformly chosen row codes, using one fixed witness per code. Seed 97
keeps 118,380 through row three and 1,564 through four. This estimates
2.70e12 and 1.01e15 distinct prefixes just with these representatives.
No global extension implied. Pivot away from listing such prefixes
without extra constraints.

## Excluding 84 — full plane completed, two searches running (20 Dec)

Split by M, the largest of all 21 coordinate planes. Necessarily
12 ≤ M ≤ 14. At M=12 every plane has exactly 12. For M=13,14 use
budget.cpp with TIES=3. Choose an innermost maximum and among those
the least board up to square symmetries. Rotate it to y=J and
choose the innermost largest x board, breaking ties by smaller x.
These choices are valid even when the maximum occurs only once.
All input caps from optional experiments must be unset.

    d=build/a7/upper84
    mkdir -p $d/uniform
    unset HX HY HZ CENTRAL FULL3 TLINES SHADOW TRACE_SET
    export TIES=3 PRUNE=1
    for n in 5 7; do
        clang++ -O3 -std=c++17 -mcpu=native -pthread -DREUSE -DN=$n a7/budget.cpp -o $d/b$n
        clang++ -O3 -std=c++17 -mcpu=native -pthread -DN=$n a7/uniform.cpp -o $d/u$n
    done
    for j in 3 2 1 0; do
        $d/b7 84 14 $j >$d/full$j.log 2>$d/full$j.err
    done
    for j in 0 3 2 1; do
        $d/b7 84 13 $j >$d/thirteen$j.log 2>$d/thirteen$j.err
    done
    for i in {0..199}; do
        $d/u7 12 200 $i >$d/uniform/$i.log 2>$d/uniform/$i.err
    done
    clang++ -O3 -std=c++17 -mcpu=native a7/uniform_roots.cpp -o $d/roots
    $d/roots >$d/expected
    .venv/bin/python -m a7.check_upper84
    .venv/bin/python -m a7.test_uniform
    .venv/bin/python -c 'import a7.test_budget as b; from pathlib import Path; b.root=Path("build/a7/upper84"); assert not b.solve(5,41); assert len(b.solve(5,40))==4898'

Use the audit before resuming any runs. An empty output file may
indicate a live process. Completed M=14 logs at J=0,1,2,3 give
30,737,102 / 42,171,306 / 1,714,608 / 1,767,673 nodes and zero hits.
The side-five budget control gave 0 at 41 and 4,898 at 40 after
expanding. This is one search implementation, not a formal proof.

uniform.cpp at M=12 chooses the smallest D4-normalized central plane
F as y=3. B at x=3 agrees on the common row, has normalized mask at
least F, and can be reflected in y to the smaller of its two images
without moving F. For each remaining x plane intersect precomputed
bitsets of legal boards with prescribed central row avoiding the
forbidden cells in each other row. Branch on a smallest list. Discard
a candidate lacking a compatible board in any other open plane after
secants from that candidate to B and the other fixed rows. Recurse
with updated forbidden sets. Check the y and z totals at leaves.

Independent primitive-ray enumeration uniform_roots.cpp finds 59,287
canonical F and 508,462,161 pairs across the 200 shards. The audit
compares the actual root count per shard and checks terminal logs.
The uniform search at n=5, K=8 matches both uniform side-five 40s
from rectangles, unsharded and in three shards. No independence
claim for the full side-seven trees.

## Exact exchange radius around results/n7.txt (20 Dec)

Let W be the saved 74. For every k=1..11 there is no 74 obtained by
deleting k points and adding k outside points. There is also no 75
obtained by deleting 12 and adding 13. Thus a 75 intersects any image
of W in at most 61 points. At k=1..11 discard one addition to reduce
75 to 74. At k=0 discard one original instead. This does not rule out
a 75 further away.

    d=build/a7/upper84
    clang++ -std=c++17 -O3 -mcpu=native a7/exchange.cpp -o $d/exchanges
    clang++ -std=c++17 -O3 -mcpu=native a7/distance.cpp -o $d/distance
    .venv/bin/python -m a7.test_exchange
    for k in {1..11}; do
        .venv/bin/python -m a7.check_exchange $k 0
        $d/distance $k 0 <$d/lines
    done
    .venv/bin/python -m a7.check_exchange 12 1
    $d/distance 12 1 <$d/lines

First enumeration. Each outside point has a matching of pairs in W
collinear with it. Any deletion set enabling that point must meet each
pair. exchange.cpp relaxes all interactions between outside points.
Count all currently unblocked points toward the target and discard
points needing more deletions than remain. Order the others by number
of unbroken pairs. Branch on the first of the still needed points,
deleting one endpoint per unbroken pair and continuing on the suffix.
For any target deletion set, one such choice stays inside the set.
Before enumerating endpoints, optimistically break every pair touching
either endpoint of a pending pair. Any candidate still too costly even
then can be left out of the suffix. When enough points are enabled,
emit this deletion prefix. check_exchange.py extends each output to
every k-deletion superset and tests all actual legal additions, using
the independently generated grid lines. At k=11 there are 17,953
prefix outputs and 17,188 distinct deletions. At k=12 with gain one,
20,452 outputs and 12,329 distinct deletions. Both give zero solutions.

Independent enumeration. distance.cpp gets line lists from model.py,
uses a fixed decreasing order of initial pair counts, and chooses the
actual additions. Each pair of additions forces deletions and forbids
other additions on its line. Branch on deleting the first end of each
still unbroken old pair, or keeping it and deleting the second.
The final deletions can be padded to k. At k=11 there are 89,556,705
nodes, at k=12 with gain one 425,780,485. Both give zero hits.
Side-three controls on sizes 16, 15, 13 matched explicit exchanges
in both implementations. Plain CP-SAT at radius ten, gain zero, was
UNKNOWN at 120 s (distance_sat.py), not used.

## Constructive breakout walk (20 Dec, heuristic only)

    mkdir -p build/a7/breakout
    clang++ -std=c++17 -O3 -mcpu=native a7/breakout.cpp -o build/a7/breakout/w
    .venv/bin/python -m a7.test_breakout

Hold cardinality fixed. Select an overfull line, consider all swaps
dropping a point on it, use weighted line excess and random tie
breaking, and occasionally increase penalties on violated lines at
local minima. Recently dropped cells may be forbidden temporarily.
Seed 97, one million steps, tenure parameters 0/6/24 from the same
random initial set at each side. All three walks at each of n=5,6
hit 40,64 respectively. At target 75 best total excesses were 5/4/6.
test_breakout.py checks the best sets by direct determinants.

#### P* second enumeration: split cross-check complete (exact)

- `special_split` on the second set's 15,278 open m=3 pairs (from
  special_pairs, halves of 7,639). Half 00: all refuted, wall 2363 s.
  Half 01: 7,584 refuted, 55 capped on signature 0, wall 8770 s.
- `python3 a7/special_split_retry.py build/a7/special7/pstar2/left01 0`
  (node cap 60000): **left 0 of 55**, max 8,239 nodes, wall ≈ 20 min.
- So both independent P* enumerations are fully refuted by exact
  certificates. This is a cross-check only, because babbd45 already
  closes seven triples.
- 20 Dec: P* second-set split cross-check done (15,278/15,278 refuted
  after retrying 55 pairs). No open items. The agenda awaits the
  user's choice of direction (cross-slab oblique-line certificates).

## Dense side-six corners in side seven (20 Dec, exhaustive)

An attempt to extend the side-six optimum gave a sharper question.
How large can a legal set be if at least 61 points are inside one
contiguous 6×6×6 corner? The maximum is 65.

    d=build/a7/six
    mkdir -p $d
    clang++ -std=c++17 -O3 -pthread -DN=6 -DREUSE -mcpu=native a7/budget.cpp -o $d/b6
    clang++ -std=c++17 -O3 -mcpu=native a7/check_corner.cpp -o $d/check
    unset HX HY HZ CENTRAL FULL3 TLINES SHADOW TRACE_SET
    for k in 65 64 63 62 61; do
        for m in 11 12; do
            for j in 0 1 2; do
                TIES=3 $d/b6 $k $m $j >$d/s$k-$m-$j 2>$d/s$k-$m-$j.err
            done
        done
        cat $d/s$k-??-? | $d/check $k
    done
    .venv/bin/python -m a7.corner 65 64 63 62 61
    .venv/bin/python verify.py $d/extended61.txt

The enumeration uses budget.cpp on the corner only. At least one
plane holds ≥11 and none can hold more than 12. There is no 65,
so subset closure excludes larger corners. The reported 64,63,62,61
stacks number 1,52,1358,23738 before deduplication. At 61, 36 have
maximum 11, all others 12. The 64 and 63 expand to 2 and 128 sets
respectively. Every 63 is a deletion of a 64.

Check all eight reflections of each stack relative to the three
outside faces. Axis permutations can be absorbed by the outer cube.
In the following histograms e:n means n orientations allow e outside
cells individually before testing combinations.

    64   0:8
    63   0:416
    62   0:10564 1:300
    61   0:174064 1:15340 2:458 3:32 4:2 6:6 9:2

The two independent extension checks agree on all histograms and the
four maxima 64,63,63,65. corner.py uses line incidence in the enclosing
eight-cube, then direct determinants on subsets. check_corner.cpp
walks primitive rays through each pair, checks every supplied stack
and adds outside points incrementally. Both depend on the same corner
enumeration. The positive witness is regenerated by corner.py.

### Uniform 84 completed, M=13 face case completed (20 Dec)

All 200 shards of uniform.cpp returned zero hits. The 508,462,161
starting pairs match uniform_roots.cpp individually per shard.
The 657,542,240 visits split by open x planes (6 down to 0) as
508462161 / 29506468 / 119571251 / 2360 / 0 / 0 / 0.
Sum of logged search times 2148.318 s. Per-shard counts are saved in
counts/uniform84.csv for comparison. This is not a tree certificate.

M=13 J=0 with TIES=3 completed 367,998,206 nodes in 1075.649 s with
zero hits. This excludes the case of all maxima on faces. J=3,2,1
are still needed. The budget controls compiled with the same flags
at n=3,4,5 recover 2,14,4898 at the respective optima, zero one
above. test_budget.witness() follows the 74 through fanouts
18522,158,13,1,1,1 with one matching branch each.

#### Agenda item 8: paired-slab pruning (sampling only, negative)

**Tool.** a7/pair_frontier.cpp
(`clang++ -O3 -march=native -std=c++17 -o build/a7/pairslab/pf a7/pair_frontier.cpp`).
- It enumerates planes x = 0..3 at real levels row by row (a row is a
  fixed y with 28 sites (x,z)), with all-slope collinearity inside the
  4×7×7 box, axis caps, an optional box ceiling on every 3×3×3 box with
  x levels in {0..3}, and optional plane-size targets with lookahead.
- It gives Knuth random-walk estimates of the frontier at each row,
  with 20,000 walks per configuration and about 2 min each for ten
  configurations in parallel.

**Structural fact.** A line through two sites of one row lies in that
row's plane. So a new row interacts with earlier rows only through
cells blocked by pairs of earlier points, and the first two rows never
interact. There are **230,920** legal single-row options (Python count
and C++ agree). The frontier after two rows is therefore 230,920² ≈
5.33e10 in every configuration without sizes, whatever pruning is used.

**Controls.**
- Rows 1 and 2 are reproduced exactly (2.309e5, 5.332e10).
- `REPLAY=witnesses/n7_74_c05_ord2_ls.txt X0=0..3` accepts the saved
  74's four-plane windows at x = 0–3, 1–4, 2–5 and 3–6.
- The same replay rejects all four windows of box_ten_example (via
  in-row collinearity and blocked cells).

**Frontier estimates** (nodes after r rows; "free" = total ≥ 33, which
holds in any 75):

| configuration | r=3 | r=4 | r=5 | r=6 | r=7 |
|---|---|---|---|---|---|
| free, no lookahead | 1.8e15 | 1.8e19 | 4.8e22 | 7.6e25 | 4.8e28 |
| free | 1.8e15 | 1.7e19 | 5.2e22 | 7.7e25 | 5.0e27 |
| free, ceiling 10 | 1.6e15 | 1.4e19 | 4.2e22 | 6.3e25 | 2.5e27 |
| free, ceiling 9 | 1.0e15 | 7.9e18 | 2.2e22 | 2.8e25 | 4.6e26 |
| sizes 14,14,10,10 (P*) | 2.2e13 | 3.0e15 | 1.2e15 | — | — |
| P*, ceiling 9 | 3.0e12 | 1.8e13 | 1.9e8 | — | — |
| sizes 9,14,14,9 (P*) | 1.5e13 | 2.3e15 | 2.2e15 | 3.6e9 | — |
| sizes 11,11,11,11 | 1.4e15 | 4.1e18 | 3.4e20 | 4.5e20 | — |
| 11×4, ceiling 9 | 7.1e14 | 9.1e17 | 6.7e18 | 2.9e15 | — |
| sizes 13,11,11,11 | 6.7e14 | 7.8e17 | 1.4e19 | 2.4e18 | — |

"—" means no walk reached that depth while meeting the size targets.
That is a sampling artefact: exact size targets are rare under uniform
walks, and legal sized windows exist (e.g. the saved 74). It is not
evidence of emptiness.

**Conclusion.**
- In every configuration the frontier peaks at **1e15–1e20**, 7 to 12
  orders above the 1e8 threshold of step 3.
- Lookahead and the ceiling cut it by at most about 100× before row 5.
- Bottom-up construction of paired-slab catalogues is infeasible:
  step 3 is not reached.
- The joint 012/123 failures seen in the saved patterns happen late
  (site ≈ 26 of 49) and are realisability failures of a *given*
  projection pair. That cannot be pushed into early pruning.

**Implication for design.** A paired-slab coupling can only use
realisability *on demand*: the coupled LP proposes projections or row
types, check_join.search tests the specific (D,E), and an infeasible
pair becomes a cut (lazy constraint generation). That replaces
catalogues with an oracle. Whether such cuts converge is untested.
- 20 Dec, agenda item 8: paired-slab frontier measured (pair_frontier.cpp,
  sampling). 230,920 row options, so 5.3e10 after two rows unavoidably,
  and peaks of 1e15–1e20 in all ten configurations. Controls pass
  (saved-74 windows accepted, box_ten_example rejected). Step 3 not
  reached. Stopped and reported. The remaining idea is lazy realisability
  cuts using check_join.search as an oracle.

#### Agenda item 10: corner counting (negative, exact for the model)

`python3 -m a7.corner_count K [1]` (a7/corner_count.py, CP-SAT on 343
binaries). Constraints: 75 points, all axis caps, every 6×6×6 corner ≤ K,
|x=3|+|y=3|+|z=3| ≤ 38, and with `1` also "some axis has every plane ≤ 13".

| K | 60 | 56 | 52 | 44 | 40 | 39 | 38 | 36 |
|---|---|---|---|---|---|---|---|---|
| status | feas | feas | feas | feas | feas | feas (all corners 39) | **infeas** | infeas |

Each solve takes under 0.1 s. Corner counting plus these facts
contradicts 75 only if every corner holds ≤ 38 points. The proven bound
is 60, and the saved 74 already has corners of 43, 43, 43, 45, 45, 45,
46 and 49. So no tightening of the corner bound can get anywhere near
38. **Dead end**; nothing to estimate.
- 20 Dec, item 10: corner counting is a dead end. The axis caps already allow every corner ≤ 39 at 75, and the 74 has corners 43–49. Item 9 runs in background (build/a7/lazy).

#### Agenda item 11: exchange distance, k=13 (exact)

    d=build/a7/upper84; o=build/a7/exch
    $d/distance 13 1 <$d/lines                      # 2,173,739,765 nodes, hit 0, 412 s
    .venv/bin/python -m a7.check_exchange 13 1      # 255,814 leaves, 142,921 deletions, 0 solutions, 330 s
    .venv/bin/python -m a7.test_exchange            # side-three controls: passed

No 75 replaces 13 points of W by 14. With k ≤ 12 this gives: **a 75
shares at most 60 points with any image of the saved 74** (was 61).
Updated in WRITEUP. Growth is ~5.5× per k (k=10: 3 s; 11: ~17 s; 12+1:
~80 s; 13+1: 412 s). k=14+1 is estimated at ~40 min and is running.
k=15 would be ~4 h, beyond the 60-min rule without sharding.
- 20 Dec, item 11: k=13 gain 1 is exact in both implementations, so the overlap bound is now 60 (WRITEUP). k=14 is running.

#### Agenda item 11: exchange distance, k=14 (exact), item closed

    $d/distance 14 1 <$d/lines                      # 11,168,471,403 nodes, hit 0, 2042 s
    .venv/bin/python -m a7.check_exchange 14 1      # 3,244,567 leaves, 1,544,480 deletions, 0 solutions, 2275 s

**A 75 shares at most 59 points with any image of the saved 74.**
Updated in WRITEUP. The growth factor is 5.1× (distance) and 6.9×
(exchange) per k, so k=15 is about 3–4.5 h per implementation. That
exceeds the 60-min rule and would need sharding (e.g. on the first
branching deletion), so the item is closed here. Value: it only
constrains 75s near the 74, which is a local fact.
- 20 Dec, item 11 closed: k=14 is exact in both implementations, so the overlap bound is 59 (WRITEUP). k=15 would take ~4 h per implementation.

#### Agenda item 9: lazy realisability cuts (sampling, negative)

`python3 -m a7.lazy_join s0 s1 s2 s3 C 1000000 3000` (a7/lazy_join.py)
- CP-SAT over admissible (D,E) pairs per site on window 0123, with
  size sums, row and column caps, and an optional 3×3 ceiling on D and E.
- Oracle: check_join.search. Infeasible proposals are trimmed greedily
  to cores, and each cut is added under y/z translation, y/z reflections,
  transposition and x-reversal.
- Control: every cut is asserted not to contain the (D,E) of any of the
  8 oriented four-plane windows of the saved 74. No assertion fired.
- Four runs of 50 min each, 3 workers each, in parallel:

| config | proposals | cut images | s/proposal | mean core (first → last quarter) | max core |
|---|---|---|---|---|---|
| 11,11,11,11 | 1,482 | 183,060 | 2.0 | 4.3 → 7.2 | 14 |
| 11×4, C=9 | 1,353 | 138,954 | 2.2 | 6.9 → 10.8 | 21 |
| P* 14,14,10,10 | 1,739 | 197,524 | 1.7 | 5.3 → 7.8 | 17 |
| P*, C=9 | 867 | 84,080 | 3.5 | 7.5 → 12.6 | 21 |

**Verdict: no convergence in any run.**
- Not one proposal became realisable, even for 11,11,11,11 without a
  ceiling, where legal windows certainly exist.
- So the cut loop cannot even find feasible points, let alone certify
  infeasibility.
- Cores grow steadily, i.e. the obstructions get less local over time.
  The number of distinct local obstructions in projected space is
  effectively unbounded at this granularity.
- **Dead end** as an exclusion engine: realisability of projections is
  not captured by few local cuts.

What would be new: cuts in a richer variable space (the per-site
occupancy choice (a,b,c,d), i.e. the full 4-plane problem) defeat the
purpose of projection. Do not retry without a different abstraction.
- 20 Dec, item 9: lazy cuts don't converge (no realisable proposal in 4×50 min, cores grow from 4–7 to 8–13 sites). Dead end. Next: item 12, the design note.

#### Agenda item 12: ranking the remaining 75 ideas (design note, 20 Dec)

**What today established.** Every relaxation that keeps only axis
lines, boxes, single planes or single slabs admits 75-point
configurations:
- box_ten_example;
- 816 profiles with all 21 planes legal;
- 0 of 69 slab histograms killed by slab legality.

Real geometry bites only across several planes at real levels
(paired-slab failures), but in a way that is neither local nor
precomputable:
- bottom-up frontiers reach 1e15–1e20;
- lazy local cuts don't converge and their cores grow.

The successful exclusions are all exhaustive searches with strong
structural splits: symmetry (3.1), full planes (3.2), central planes
(3.3), ceiling-11 sub-cases (3.4), local exchange (k ≤ 14).

**Ranking** (evidence, then cost):
1. **Exhaustive search, made 1e3× cheaper.**
   - This is the only route with a demonstrated path to a(7)=74. The
     best estimate is 4e2 CPU-years at M=14 and 7e4 at M=13 (perpplane
     PRUNE), with adaptive deficit branching giving another ~3×.
   - Time is lost with 3–4 slices fixed, on slices that leave no legal
     next slice.
   - A lookahead that refutes "some next slice exists" without
     enumerating would target exactly that. Paired-slab realisability
     is that kind of test, but it is too slow per call (check_join.search
     ≈ ms–s) and late-failing.
   - Most promising sub-idea: memoise capacity refutations across
     siblings (the 79–81% reuse already seen), plus GPU or cluster
     compute. That is a user decision about compute.
2. **Parity-class decomposition (idea seed 4, untested).**
   - Legality is exactly pairwise over the 8 parity classes: S is
     legal iff every union of two classes is legal.
   - The cheap test is the LP max Σx_i subject to x_i + x_j ≤ b_ij,
     with b_ij the exact maxima on two-class unions. Unions differing in
     one coordinate are affine product grids (4×4×7, 4×3×7, 3×3×7).
   - Prior: weak, since the axis bounds alone give 98 and the exact
     b_ij may sit close to them. But it costs < 1 h to settle, so it
     goes next as item 13.
3. **Ten-point case via cross-slab geometry.** Four approaches failed
   today (seed extension, per-slab ceiling 10, slab coupling, paired-slab
   catalogues and cuts). No new abstraction is in sight. Parked.
4. **Larger exchange radius (k ≥ 15).** About 4 h per implementation
   per step, and only local value. Parked.
5. **Corner and window counting.** Dead (item 10). Wessel-style
   equally-spaced-window bounds are slack at 75 (window averages
   ≈ 43 against bounds ≈ 48 or more).
- 20 Dec, item 12: design note written (ranking: exhaustive search speedup > parity classes > the rest parked). Item 13 (parity-class pair bounds) added and started.

#### Agenda item 13: parity-class pair bounds (negative)

`python3 -m a7.parity_pairs 60` (a7/parity_pairs.py): CP-SAT maxima of
legal subsets of single classes and two-class unions, canonical under
coordinate permutations, 60 s each with 8 workers.

| union (odd coordinates) | cells | max |
|---|---|---|
| EEE | 64 | 28 = a(4) ✓ |
| EEO | 48 | 24 |
| EOO | 36 | 18 |
| OOO | 27 | 16 = a(3) ✓ |
| EEE+EEO | 112 | 32 |
| EEE+EOO | 100 | 36 found, ≤ 40 |
| EEE+OOO | 91 | 40 |
| EEO+EOE | 96 | 37 |
| EEO+EOO (sharing the odd coordinate) | 84 | 24 |
| EEO+OOE | 84 | 38 |
| EEO+OOO | 75 | 29 |
| EOO+OEO | 72 | 29 |
| EOO+OOO | 63 | 18 |

The LP max of Σx over x_A + x_B ≤ b_AB is **98** with the found values
(and 98 with proven bounds), the same as the plain axis bound 2·49.
The pairwise decomposition is exact for legality, but bounding class
sizes pair by pair loses all the coupling. **Dead end** (idea seed 4 in
this form). Unions of four classes are product windows (e.g. 4×7×7),
which item 10 and the window note already showed to be slack.
- 20 Dec, item 13: parity-class pair LP gives 98 (no better than the axis bound). Dead. Next: choose item 14.

## Full slices at sides 9–11: all-spacing compatibility (20 Dec, exhaustive, not in Lean)

The paper bounds full slices (2n points) using midpoints of equally spaced
triples only. a7/full_heights.cpp drops that restriction. For every set of
K heights it searches for full boards at those heights with no collinear
triple across any three of them, at any spacing. Any legal set restricted
to its full slices is such an assignment. The catalogues are the paper's
build/boards{9,10,11} (368, 1,135 and 1,120 boards, enumeration certified
complete in Lean). Each board is re-checked for legality and fullness on load.

    d=build/a7/gen; mkdir -p $d/dump
    clang++ -std=c++17 -O3 -mcpu=native a7/full_heights.cpp -o $d/fh
    $d/fh 9 build/boards9 5      # 0 of 126 height sets feasible, 4,213,020 nodes
    $d/fh 10 build/boards10 6    # 0 of 210, 23,160 nodes
    $d/fh 10 build/boards10 7    # 0 of 120, 8,786 nodes, 78 s
    $d/fh 11 build/boards11 7    # 0 of 330, 16,980 nodes
    $d/fh 11 build/boards11 8    # 0 of 165, 8,032 nodes

Positive controls (DUMP=$d/dump writes each feasible stack as a point file):
n=9 K=3 68/84, K=4 47/126; n=10 K=3 120/120, K=4 142/210, K=5 at least 4;
n=11 K=3 165/165. All 542 dumped stacks pass verify.py. At n=9 the 16
infeasible triples are exactly the 16 arithmetic progressions in 0..8,
reproducing the paper's lemma.

Consequence (slices that are not full hold at most 2n−1):

| n | max full slices | bound | paper |
|---|---:|---:|---:|
| 9 | 4 | 4·18 + 5·17 = 157 | 158 |
| 10 | 5 | 5·20 + 5·19 = 195 | 198 |
| 11 | 6 | 6·22 + 5·21 = 237 | 239 |

build/ap.cpp (17 Dec, never written up) gave 6 and 7 at n=10, 11. It checks
each extra slice only against one equally spaced triple, so it is weaker.
Status: one C++ program plus controls. Not reproduced independently,
not in Lean. A Lean version needs a certified compatibility search over the
existing catalogues, in the style of chainFree.

## Penalty-tabu walk, side seven (20 Dec, heuristic only)

a7/tabu.cpp: fixed K, best non-tabu swap among cells on overfull lines,
weighted lines with bumps at local minima and halving decay, aspiration,
restarts, threads. Controls: n=5 K=40 in <0.01 s, n=6 K=64 in 3–7 s on one
thread (verify.py OK). n=7 K=73 in 0.7 s on 12 threads. K=74 from random:
none in 120 s on 12 threads (18.7M steps, best excess 1). The older
breakout.cpp also fails at 74 (4 × 10M steps, best excess 1–2), so its 75
runs carry little evidence. No 75 attempted with tabu.cpp yet.

## Three-track research program (21 Dec, a7/research/)

Full records: [research/EXPERIMENTS.md](research/EXPERIMENTS.md),
conclusions: [research/WRITEUP.md](research/WRITEUP.md), layout:
[research/HANDOFF.md](research/HANDOFF.md). Interval unchanged.
- Legal-space ILS (research/ml/ils.cpp) reaches 73 in about 2 s per
  thread and rediscovered the saved 74 from random starts (3 hits in
  about 0.9 thread-days). No new 74 and no 75.
- Shared archive research/shared/archive7.txt: 1 class of 74 and 105
  of 73, all verified and canonical.
- Exact: none of the 98 far-family 73 classes has a 74 (hence a 75)
  within 11 exchanges (distance.cpp). Cross-checked for k ≤ 9 by
  exchange.cpp plus check_exchange.py.
- Near-symmetry (some g with |S ∩ gS| ≥ |S| − 3) holds for 40/85
  elite classes and for no legal set of size ≤ 72. An exact census of
  invariant 74s costs about 8.5 h even for the half turn (case 2).
- Negative: immediate-label move ranking, mod-7 Fourier structure.

## Loop round 1: colouring bound as a search cut (22 Dec, negative)

Idea: prune budget.cpp nodes when the free cells can be covered by few
colour classes, lines and planes (DEPTH.md, Section 8).
* **Hand proof.** No such cover beats the LP with all line, plane and
  maximal clique constraints (DEPTH.md, Proposition 17).
* **Estimate, sampling only, M=12.** Even at zero cost and applied at
  every node, that LP saves at most about 1.8x at 75, 5.4x at 80 and 10x
  at 82. Allowing cuts inside partly built planes, at most about 7x at 75.
  At 75 it cuts 0 of 158 nodes with two planes fixed.
* The default SNAP dump omits nodes without children, which carry most
  of the time at 80 and 82. The samples here logged them too.
* Gate (10x, growing as the target drops): fails. No pruning code was
  added. **Estimate for 75 unchanged: about 26,500 CPU-years.**
* Ideas in a row below 2x: 1.

Reproduce from the root, under bash. The scratch copy only changes which
nodes are logged. Seeds 211 (all) and 223 (75 only); samples 64, 48 and 8
for targets 82, 80 and 75.

    d=build/a7/ceiling; mkdir -p $d; export TIES=3 PRUNE=1 SPLIT=8 PYTHONPATH=.:a7
    sed 's/if(snapOn && c.boards.size()>snapBefore)snapshot/if(snapOn)snapshot/' a7/budget.cpp > $d/all.cpp
    clang++ -O3 -std=c++17 -mcpu=native -pthread -DREUSE -DSNAP -Ia7 -DN=7 $d/all.cpp -o $d/b7
    f=$d/s75-1-211; rm -f $f.snap; SNAP=$f.snap $d/b7 75 12 1 8 211 > $f.p
    build/a7/global/lists < $f.snap > $f.lists
    .venv/bin/python a7/research/depth/cover_ceiling.py $f.p $f.snap $f.lists

## Loop round 2: lower bounds on plane sizes (22 Dec, negative)

Idea: a theorem that every x plane of a 75 has at least LX points would
stop the search from listing small boards. Value of information first,
with LX as an unproven floor (scratch patch: in budget::branch, stop
the size loop when v < LX). Plausibility: the saved 74 has a plane of 8,
and the 120 classes of 73 have smallest planes 6 to 9.

**Sampling only, M=12, target 75**, seeds 211 and 223, 8 samples per
stratum, TIES=3 PRUNE=1 SPLIT=8, adaptive columns of the P lines. Node
estimates are paired (same random streams); time estimates are noisy.

| LX | J=0 nodes | J=0 time | J=1 nodes | J=1 time |
|---|---:|---:|---:|---:|
| none | 1.53e16 | 8.8e10 | 6.30e16 | 3.5e11 |
| 8 | 1.53e16 | 6.3e10 | 6.30e16 | 4.8e11 |
| 9 | 1.41e16 | 7.3e10 | 6.32e16 | 3.4e11 |
| 10 | 2.72e15 | 1.8e10 | 5.56e16 | 3.1e11 |

At J=1, which carries most of the cost, even the implausible floor 10
saves about 1.1x. Small boards are not where the time goes. Together
with HX/HY/HZ and CENTRAL above, no theorem that only bounds plane sizes
from either side gains 2x. **Estimate for 75 unchanged: about 26,500
CPU-years.** Ideas in a row below 2x: 2.
