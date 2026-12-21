# Side seven

The current interval on this branch is **74 ≤ a(7) ≤ 84**. The lower bound
has a [Lean proof](../lean/OtherWitnesses.lean). The upper bound is a
computational result from one exhaustive C++ program. It needs independent
review or a formal certificate. The exact value remains open here.

A [separate experiment with pair probabilities](PAIR.md) explores a way to
use all directions simultaneously. The tested inequalities still admit
fractional solutions at 75 and 80.

The [triple experiment](TRIPLES.md) gives a checked fractional 75 even
after adding products of up to three line capacities and testing squared
linear forms. It identifies which proof attempts this example defeats.
See the [handoff](HANDOFF.md) for the next experiment.

## Excluding 85

Run from the repository root with a C++17 compiler. Allow time for a long
CPU run. The program uses eight threads and stores projections in memory.

    mkdir -p build/a7
    clang++ -std=c++17 -O3 -pthread a7/planes.cpp -o build/a7/planes
    build/a7/planes

Alternatively run the executable once with each argument `fast`, `middle`
and `end`. All three parts are necessary. We ran them separately, with
four threads for `fast` and eight for the other two. The worker count
changes scheduling only. A surviving stack stops the program with a
nonzero exit status and prints seven hexadecimal layer masks.

Any larger configuration contains a legal subset of size 85. Assume there
are exactly 85 points. A coordinate layer contains at most 14 since its
seven rows contain at most two each. Call a layer with 14 points full.

The two cases below follow the full-plane split used by
[Lee Jaewoo](https://github.com/jaewoolee013/A399138-upper-bounds) for the
upper bound of 88. For 85 the main extra work is covering the profiles
without three equally spaced 13-point layers. The planar counts for 13
and 14 agree with [Kudriashov's catalogue](https://github.com/iwasborninbali/oeis-A399138#upper-bound-for-a7).

### There is a full plane perpendicular to each axis

Choose one per axis. Flips and axis permutations put the three heights
in the order 0 ≤ a ≤ b ≤ c ≤ 3. The program tries all triples of full
boards that agree on their intersections. These force a row and a column
in each of the six remaining x-layers.

For each layer, exclude cells on any line through two forced points in
two other layers. Look for compatible boards of size 14, 13 and 12 in
descending order. If none fits, use 11 as an upper bound. If the sum of
the six capacities falls short of 71, discard the branch. Otherwise fill
one layer in every way still large enough to reach the target, recompute
the capacities and recurse. For sizes below 12 the program generates
boards directly around the forced row and column.

There were 18,086 consistent triples, 4,621 search nodes passing the capacity
test, and no completion.

### Some axis has no full plane

Use that axis for the layer heights. Seven layers of size 13 would give 91,
so there are six missing points in total. Each layer has size 7–13.
There are 924 ordered profiles and 472 up to reversal.

* **Three equally spaced layers have 13 points each.** This covers 232
  profiles up to reversal. Enumerate triples of boards at relative heights
  0, 1, 2. Translating and scaling the heights preserves collinearity.
  Try each of the nine progressions in the seven heights and recursively
  distribute the six missing points over the remaining layers. Independent
  capacity checks on those layers prune branches before recursion.
* **No such progression exists.** For each of the remaining 240 profiles
  the program finds four equally spaced layers that meet or exceed a row
  of the table below, entry by entry, after possibly reversing the profile.
  The program aborts if any profile is missed. The four heights are either
  consecutive or 0, 2, 4, 6. Delete excess points in these four layers
  to obtain the indicated sizes. This preserves legality. Now it suffices
  to exclude every stack with those four sizes and the original sizes
  on the other three layers.

| Run | Four sizes | Profiles | Using step 2 | Triples | Four-layer stacks |
| --- | --- | ---: | ---: | ---: | ---: |
| fast | 13, 13, 12, 10 | 126 | 17 | 100,133,875 | 4,088,053 |
| fast | 10, 13, 13, 12 | 20 | 5 | 100,133,875 | 1,557,803 |
| fast | 13, 12, 13, 10 | 26 | 6 | 177,477,738 | 6,322,633 |
| fast | 13, 13, 11, 11 | 31 | 2 | 2,820,806,339 | 21,435,186 |
| fast | 13, 11, 13, 11 | 6 | 1 | 6,563,362,209 | 35,071,917 |
| end | 13, 12, 12, 11 | 26 | 1 | 13,919,093,632 | 108,407,130 |
| middle | 12, 13, 12, 11 | 5 | 0 | 8,464,876,834 | 30,566,811 |

For each row the program enumerates the two chosen anchor boards, then
all compatible third and fourth boards. It starts with a 13-point board,
reduced to 1,954 representatives under the eight symmetries of the square.
The same symmetry acts on the entire stack. The other boards are unrestricted.
Tables of forbidden cells let the search combine the contributions of two
earlier boards with bitwise union. A four-layer stack only has to be
generated once for all profiles in its row.

A consecutive stack forbids the same cells in the layer immediately to
its left wherever the stack is translated. The same holds on the right.
The program reuses these two masks, and tests height 1 separately for
the step-two case. If the first test passes, it tries to fill the three
other layers recursively at their actual heights. The progression case
had 1,142,808 triples. Neither case yielded a complete stack.

### Cross-checks and limits

The two planar generators agree on the complete lists of 471,860 boards
of size 12, 15,532 of size 13 and 132 of size 14. They share a planar
collinearity table. The code checks every rational secant projection against
a walk in the primitive lattice direction. This includes extrapolation and
unequal spacings. The checks share the same search implementation.

At 84 the profile (12,12,12,12,12,12,12) already escapes the argument
that there must be a 13-point board to start from. Near 75 an entire
axis may consist of five 11s and two 10s. The present program is specific
to the 85-point exclusion.

## How far must a 75-point set move from the saved 74?

Color a point by the three bits of its coordinate parities. A primitive
integer direction has at least one odd component. Consecutive lattice
points on its line therefore alternate between two colors. Every forbidden
triple lies in at most two colors, including triples with unequal gaps.

Each of the eight colors has at most 64 cells. The custom solver stores a
set in eight machine words. When it chooses a point, every line through
that point makes its remaining cells pairwise incompatible. Only two
words per conflict row can change for that line. Grouping remaining cells
into pairwise incompatible sets gives an upper bound of one point per
group. The solver branches on the points in the later groups, since the
first k−1 groups cannot supply k new points.

    python3 verify.py results/n7.txt
    clang++ -std=c++17 -O3 a7/blocks.cpp -o build/a7/blocks
    build/a7/blocks 4 < results/n7.txt

For each choice of four colors, require every witness point of those
colors and allow **all** other cells, including unused cells of the fixed
colors. All 70 searches failed to reach 75 in 15,335,217 nodes total.
Thus a larger set must omit witness points in at least five different
colors. This also applies to every rotated or reflected copy of the
witness. It is a local exclusion and leaves the global 75-point question
open. Passing 0 instead of 4 starts an unrestricted search with a very
weak initial bound.

A separate OR-Tools CP-SAT model checks the same claim. It verifies the
reflection of the saved witness and compares the actual forced point sets
under that reflection. It solves 42 cases and covers the other 28 by
reflection. The replay used OR-Tools 9.15.6755.

    .venv/bin/python -m a7.parity

## Annealing pilot

Eight seeds (710–717) in each of classes 0, 2, 4, 5, 6, 8, 12 and 18,
five seconds per run, gave a maximum of 74. All eight class-5 results
were equivalent to the saved 74 under cube symmetries. The unrestricted
runs reached 73. The schedule depends on wall time. A comparable run is

    python3 run.py 7 --classes 0,2,4,5,6,8,12,18 --secs 5 --seed0 710 --seeds 8 --jobs 5

This is evidence about the search behavior only.
