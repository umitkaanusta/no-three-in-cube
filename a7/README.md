# Side seven

The current interval on this branch is **74 ≤ a(7) ≤ 86**. The lower bound
has a [Lean proof](../lean/OtherWitnesses.lean). The upper bound is a
computational result from one exhaustive C++ program. It needs independent
review or a formal certificate. The exact value remains open here.

## Excluding 87

Run from the repository root with a C++17 compiler. The search uses five
worker threads and took about 39 seconds on the development machine.

    mkdir -p build/a7
    clang++ -std=c++17 -O3 -pthread a7/planes.cpp -o build/a7/planes
    build/a7/planes

Any larger configuration contains a legal subset of size 87. Assume there
are exactly 87 points. A coordinate layer contains at most 14, since its
seven rows contain at most two each. Call a layer with 14 points full.

The two cases below follow the full-plane split used by
[Lee Jaewoo](https://github.com/jaewoolee013/A399138-upper-bounds) for the
upper bound of 88. For 87 the main extra work is covering the profiles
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
the six capacities falls short of 73, discard the branch. Otherwise fill
one layer in every way still large enough to reach the target, recompute
the capacities and recurse. For sizes below 12 the program generates
boards directly around the forced row and column.

There were 18,086 consistent triples, 581 search nodes passing the capacity
test, and no completion.

### Some axis has no full plane

Use that axis for the layer heights. Seven layers of size 13 would give 91,
so there are only four missing points in total. Each layer has size 9–13.

* **Three equally spaced layers have 13 points each.** Enumerate a triple
  of boards at relative heights 0, 1, 2. Every such triple can be translated
  and scaled to any of the nine progressions in the seven heights. Try
  each placement and recursively distribute the four missing points over
  the remaining layers. Independent capacity checks on those layers prune
  branches before recursion.
* **No such progression exists.** Enumerate all seven entries in 9–13
  summing to 87 and remove profiles with such a progression. There are
  29 left up to reversal. Each has a consecutive window containing at least
  one of the three patterns in the table below, entry by entry. The code
  checks coverage and aborts if any profile is missed. The two 13s and
  the specified third layer of size 12 match exactly. The fourth layer
  may be reduced to the indicated size by deleting points. This preserves
  legality, so excluding all these smaller configurations suffices. The
  other three layers keep their original sizes.

| Case | Consecutive sizes tested | Profiles | Triples | Four-layer stacks |
| --- | --- | ---: | ---: | ---: |
| Right | 13, 13, 12, 11 | 24 | 100,133,875 | 145,214 |
| Left | 11, 13, 13, 12 | 1 | 100,133,875 | 64,853 |
| Middle | 13, 12, 13, 12 | 4 | 177,477,738 | 5,250 |

In both cases the first 13-point board is reduced under the eight square
symmetries, applying the same transformation to the whole stack. The other
boards are unrestricted. There were 1,142,808 triples in the progression
case. Neither case yielded a complete stack.

### Cross-checks and limits

The two planar generators agree on the complete lists of 471,860 boards
of size 12, 15,532 of size 13 and 132 of size 14. They share a planar
collinearity table. The code checks every rational secant projection against
a walk in the primitive lattice direction. This includes extrapolation and
unequal spacings. A surviving stack stops the run with an error, even if
a layer was reduced. The checks share the same search implementation.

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
