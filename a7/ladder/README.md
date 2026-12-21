# Extremal ladder on equally spaced triples (cost pilot, negative)

**Verdict: not a route to excluding 75.** The ladder costs about 4.5e5
CPU-years by sampling, roughly 17 times the 26,500 estimated for
[budget.cpp](../budget.cpp) at the same target.

## Idea

Let W be the most points in any three equally spaced parallel layers, over
all three axes. Weighting 012 and 456 twice and 123, 345 and 036 once counts
every layer three times, so 225 <= 7W and W >= 33. Exclude W = 39, 38, ..., 33
in turn. On rung W every other triple, on every axis, holds at most W.

Scope: every coordinate plane holds at most 13 points. Sets with a 14-point
plane need a separate search and are not priced here.

## Method

[ladder.cpp](ladder.cpp) assigns each layer-size profile to one triple of
weight W. It samples the outer two boards uniformly, lists every compatible
middle board, and solves up to 32 of them to exhaustion. Times are CPU
time on 8 threads of an Apple M4 Pro, 60 s per rung.
Wide triples block fewer cells, so the assignment weights spacing 2 and 3
by 5 and 200. These weights are guesses, not optimised.

## Controls (final code)

- Side five, all rungs run in full: no set of 41, and exactly 4,898 sets of
  40, the known number ([control5.sh](control5.sh)).
- The sampler's triple counts there agree with the exact totals.
- The saved 74 is recovered from its heaviest triple in both orientations
  that qualify.

## Result at 75 (sampling only)

| W | profiles | triples | us per triple | CPU-years (+- s.e.) |
|---|---:|---:|---:|---:|
| 39 | 3,453 | 1.0e7 | 1,398 | 0.00044 +- 0.00002 |
| 38 | 7,255 | 4.6e9 | 891 | 0.13 +- 0.01 |
| 37 | 9,266 | 2.1e11 | 2,027 | 14 +- 3 |
| 36 | 8,680 | 1.7e13 | 2,571 | 1,400 +- 170 |
| 35 | 5,944 | 8.2e14 | 947 | 25,000 +- 2,400 |
| 34 | 2,398 | 1.8e16 | 579 | 330,000 +- 20,000 |
| 33 | 293 | 1.8e17 | 17 | 94,000 +- 1,100 |

Costs are heavy-tailed, so the standard errors are probably too small.

- **Rigidity is real but too weak.** A triple at W = 33 is about 150 times
  cheaper than at W = 36, but there are about 10,000 times as many.
- **The caps from higher rungs barely help.** Dropping them on y and z
  (CAPS=0) raises W = 33 from 94,000 to 126,000 CPU-years and makes no
  measurable difference at W = 36.
- **Triple 036 dominates rungs 34 to 39.** Its boards block few cells in
  layers 1, 2, 4 and 5. At W = 33 it is still the largest single group.
- **Assignment matters.** Without the spacing weights W = 33 cost 390,000.
- Rungs 39 and 38 are affordable, but since the caps prune so little,
  finishing them would not make the lower rungs cheaper.

Raw output is in [evidence](evidence/).

## Reproduce

```sh
mkdir -p build/a7/ladder
c++ -std=c++17 -O3 -march=native -pthread a7/ladder/ladder.cpp -o build/a7/ladder/l7
a7/ladder/control5.sh
build/a7/ladder/l7 replay witnesses/n7_74_c05_ord2_ls.txt
build/a7/ladder/l7 sample 33 60 8 2      # rung, seconds, threads, seed
CAPS=0 build/a7/ladder/l7 sample 33 50 8 2
```

## Failing cores (sampling, mixed)

[cores.cpp](cores.cpp), run by [run_cores.sh](run_cores.sh). For each sampled
failing triple, delete points from the three boards in random order while the
search still refutes it. What remains is a core. Every triple of boards
containing a core fails, so one refutation covers them all.

- **Safety check.** At side five no core is contained in any of the 4,898 known
  sets of 40 that belong to the rung (0 violations at W = 24, 25, 26).
- **Root** triples fail the first test. **Deep** triples pass it and die
  later in the search.

| W | deep share of triples | deep share of time | core size, deep | cores per triple, time-weighted |
|---|---:|---:|---:|---:|
| 33 | 6.3% | 79% | 21.8 of 33 | 0.022 |
| 34 | 6.9% | 99% | 23.7 of 34 | 0.009 |
| 35 | 7.3% | 99% | 25.3 of 35 | 0.057 |
| 36 | 3.2% | 99% | 24.3 of 36 | 0.65 |

The last column is the number of distinct cores needed per triple, weighted
by time. It assumes cores are free to find and never overlap, so 20–100× is the
best case for W = 33–35, and there is almost no reuse at W = 36. Thirty deletion
orders per triple instead of three shrink W = 33 cores to about 20 points. Cores keep about two thirds of each board. Failures
have reusable causes, but not small ones.

## Oblique plane bounds (exact control, negative at 75)

`OBL=1|2` adds bounds on 38 plane normals with coefficients up to 2, other
than the coordinate planes. Every such plane meets each layer in a line, and
the planes of one normal partition the cube. The planes of each normal must
hold 75 points between them. `OBL=1` uses row and column caps, `OBL=2` exact
section maxima. [obl.cpp](obl.cpp) solves the same sampled middles with
`OBL=0`, 1 and 2.

- **Controls.** With `OBL=2`, side five still gives no 41 and exactly 4,898 sets
  of 40 ([control5_obl.sh](control5_obl.sh)). The saved 74 is recovered.
- **Side five.** 41% of root survivors are killed at the root.
- **At 75 nothing is cut.** W = 33, 140,319 pairs: 0 root kills, nodes ×1.000,
  time ×1.41 with `OBL=2`. W = 36, 938 pairs: the same, time ×1.003.
- **Why.** At root survivors the oblique bound misses by 0–11 points, with a
  median of about 5, for both W = 33 and W = 36. Only 2 of about 600 sampled
  survivors at W = 36 were cut. Each normal alone is too weak. Adding several
  normals together is the global LP of the handoff, which was already found
  to cost more than it saves.

Raw output: [evidence/cores.txt](evidence/cores.txt), [evidence/obl75.txt](evidence/obl75.txt).
