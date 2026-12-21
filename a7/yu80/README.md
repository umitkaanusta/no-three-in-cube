# Testing 80 and a split for 75

[Byeonghoon Yu, v1.0, 21 Dec 2026](https://doi.org/10.5281/zenodo.25471019)
reports a(7) ≤ 80 by excluding 81. This experiment uses the accompanying
MIT-licensed code at target **80**. We have not repeated the full 81 run.
**The exclusion of 80 is incomplete.**

## What finished

The two preliminary searches returned exhaustion (exit 2, empty stdout).
The first covered three perpendicular 14-point planes, with 18,086
consistent choices and 40,376,801 nodes. Therefore we may orient the
cube with all seven horizontal sizes ≤ 13. The second searched 9,445,047
placements of equally spaced 13-point planes and found no completion.

Of 6,216 profiles up to reversal, 1,214 contain that progression.
For each other profile choose a progression of weight at least 35.
Letters J through M mean 10 through 13 points. Yu's original types
miss 17 profiles. Adding KKM, LJM and LKL covers them. Each is necessary
within this menu. The plan gives MLM priority over MML to fit 16 groups.

| Complete type | Assigned profiles | Input pairs | Compatible triples | DFS starts |
|---|---:|---:|---:|---:|
| MML | 1,086 | 30,349,528 | 100,133,875 | 74 |
| MLM | 978 | 30,349,528 | 177,477,738 | 392 |

These triple totals agree with Yu's Table 1, since the three-board
compatibility test is independent of the target. The separate tails
solver exhausted 55,770 profile checks from all 466 recorded starts.
This check cannot detect a missing start from an erroneous early rejection.
The completed cases imply every equally spaced triple on the chosen
axis has at most 37 points. **2,938 profiles in 16 types remain.**

The CPU test compared 345,312 triples against the reference path across
all 18 types. Benchmarks of 128 pairs per type are very small samples.
Scaling their generation and pruning times linearly gives roughly 468
days on the sampled CPU setup. This is an order-of-magnitude warning.
LLK and KKM account for most of that estimate. No CUDA run was made here.

## Reproduce from the repository root

Use Python 3.10+ with assertions enabled and Yu's v1.0 verification ZIP.
The extraction script pins its SHA-256 and writes only to the build tree.
It uses run 3 and adjusts the two run 1 preliminary programs for target
80 and a larger visit quota.

```sh
python3 a7/yu80/prepare.py /path/to/verification.zip
python3 a7/yu80/plan.py
(
  cd build/a7/yu80 || exit 1
  for f in full ap host tails; do
    c++ -std=c++17 -O3 -pthread "$f.cpp" -o "$f" || exit 1
  done
  ./full >full.out 2>full.log || test "$?" = 2
  ./ap >ap.out 2>ap.log || test "$?" = 2
)
python3 a7/yu80/run.py audit MML MLM --logs a7/yu80/evidence/results
python3 a7/yu80/windows.py
```

Inspect both preliminary logs for the terminal counts above and check
stdout for witnesses. To repeat the two main searches use a fresh directory.

```sh
python3 a7/yu80/run.py cpu MML MLM --logs build/a7/yu80/repeat
python3 a7/yu80/run.py audit MML MLM --logs build/a7/yu80/repeat
python3 a7/yu80/run.py cpu MMK --limit 2
python3 a7/yu80/run.py audit
```

The default directory is build/a7/yu80/results. Copy the saved completed
logs there to resume on another machine. Use one writer per type.
Each file records one disjoint rectangle. A timeout leaves a .failed
file and stops the run. Inspect it for a witness before retrying with
a larger --seconds value. Only validated .log files count. Audit reports
open types even when all recorded starts pass.

For a compatible NVIDIA machine, Yu's build commands for sm_120 are
below. Adjust the architecture to the device. Run the upstream GPU
cross-checks in REPLAY.md and compare small CPU and GPU rectangles
before relying on new device results.

```sh
(
  cd build/a7/yu80 || exit 1
  g++ -std=c++17 -O3 -pthread -DUSE_GPU -c host.cpp -o host.o &&
  nvcc -arch=sm_120 -O3 -std=c++17 -DUSE_GPU -Xcompiler=-pthread kernel.cu host.o -o hybrid
)
python3 a7/yu80/run.py gpu MMK --threads 40 --limit 2 --logs build/a7/yu80/gpu-test
```

## A smaller menu for 75

By section 3.2 of [the writeup](../WRITEUP.md), choose an axis with
all layers ≤ 13. Of 37,289 possible size profiles modulo reversal,
36,179 have equally spaced heights with all three sizes ≥ 10 and sum
≥ 33. Otherwise choose the three largest layers, allowing arbitrary gaps.

| Largest sizes | Exceptional profiles |
|---|---:|
| 13,13,13 | 471 |
| 13,13,12 | 436 |
| 13,13,11 | 50 |
| 13,12,12 | 134 |
| 13,12,11 | 12 |
| 12,12,12 | 7 |

Thus the fallback has at least 36 points and each layer has at least 11.
The profile (9,9,12,12,9,12,12) shows 36 is sharp for this counting
argument. The script enumerates ordered compositions and independently
checks every ordering of every sorted size partition. Its printed columns
give the least span divided by the gcd of the gaps, from 2 through 6.

A practical next test is to group the 471 cases by the reduced ratio
of their gaps. For each pair of 13-boards precompute the forbidden
cells on the third plane using the actual ratio, then intersect the
surviving board list with the allowed perpendicular line masks.
The midpoint filter alone is invalid for unequal gaps. The 80 host
assumes equal spacing and cannot run this fallback unchanged.
These counts describe profiles only. They give no runtime or existence
guarantee for the underlying configurations.

### CC handoff

Start with the **173 profiles with gap ratio 1 to 2**. The 471 profiles
with three 13-boards split into 173, 132, 68, 39 and 59 for gap ratios
1 to 2, 1 to 3, 1 to 4, 1 to 5 and 2 to 3 respectively. Choose the
least reduced span, then the smaller first gap after reversal.

The [pilot](ratios.cpp) sampled the same 16,384 endpoint pairs per
ratio. Mean compatible middle boards were 21.49, 311.66, 830.64,
1,885.49 and 1,238.43 respectively, versus 0.0384 for equal gaps.
These are samples. Long gaps make naive enumeration expensive.

1. Export the 173 profiles and **all assigned placements** from windows.py.
   Reflect each so the small gap comes first. Check coverage independently.
2. Index 13-boards with the row bitsets in ref/base/slabs.cpp. Block
   middle points at (2X+Y)/3 when integral in both coordinates. Check
   sampled triples by direct cross products. Compare equal gaps against
   the known 1,057,921 raw count with the first endpoint canonical.
3. Before expanding a compatible triple, compute the available cells in
   each remaining layer from all fixed pairs. Reject profiles exceeding
   row or column capacities. Benchmark survivors and exact tail cost
   on a reproducible sample before launching an exhaustive run.
   Check a planted smaller instance and replay tails independently.

```sh
c++ -O3 -std=c++17 -Ibuild/a7/yu80 a7/yu80/ratios.cpp -o build/a7/yu80/ratios
build/a7/yu80/ratios
```

## Ratio 1:2 closed (exhaustive, two implementations)

**No 75 has an axis with all seven layers ≤ 13 whose size profile is
one of the 173 ratio-1:2 exceptional profiles.** These are the profiles
above whose three 13-layers are best placed at heights h, h+u, h+3u.
Code in [r12/](r12/), evidence in [evidence/r12/](evidence/r12/).

**Profiles.** [r12/profiles.py](r12/profiles.py) regenerates the 1,110
ceiling-13 exceptions by two enumerations and checks the ratio split
173/132/68/39/59. It assigns each profile one placement (least reduced
span, then the smaller first gap after reversal). The placements are
(h,u) = (0,1) ×35, (1,1) ×29, (2,1) ×54, (3,1) ×20 and (0,2) ×35.

**Stage 1, [r12.cpp](r12/r12.cpp).**
- **Triples.** X is the 13-board at height h, canonical under the
  square's 8 symmetries (1,954 boards). Z is any 13-board at h+3u. Y at
  h+u must avoid every cell (2x+z)/3 that is integral. This is the
  only collinearity with one point in each board, and it does not
  depend on u. That gives 640,344,911 compatible triples.
- **Open layers.** For each of the 5 placements, mark the cells of the
  four open layers that lie on a line through two fixed points at
  different heights. Every assigned profile must satisfy
  s_h ≤ U(F_h), the row and column capacity of the free cells.
- **Perpendicular sections.** For each x section (and each y section),
  take the exact maximum of a legal 7×7 section. Its three fixed rows
  are prescribed and its four open rows lie inside the free cells. A
  depth-first search computes it once a cheaper row and vertical-line
  bound has passed. The 7 maxima must sum to at least 75 in both
  directions.
- **Exact completion.** Fill the open layers one at a time, each with
  every legal board of its required size inside the free cells, and
  update the free cells of the remaining layers. The next layer is
  the one with the least capacity slack.

| | count |
|---|---:|
| compatible triples | 640,344,911 |
| (triple, profile) tests | 110,779,669,603 |
| pass layer capacities | 1,175,164,483 |
| pass row and vertical section bounds | 849,427,435 |
| pass exact section bounds (starts) | 7,918,642 |
| completion nodes | 153,828,093 |
| **completions** | **0** |

The run took 887 s on 8 threads of an Apple M4 Pro.

**Independent checks, [replay.cpp](r12/replay.cpp).** This program
shares no code with r12.cpp. It builds 3D lines by gcd steps on all
343 cells and generates the 13-boards with cross products.
- It recounted the compatible triples for every one of the 1,954
  representatives. The total is 640,344,911, equal per run.
- It re-solved all 7,918,642 starts with its own include/exclude
  point search. The search uses layer row and column capacities and
  vertical-line capacities. It found 0 completions in 193M nodes.
- Equal-gap control: with RATIO=1:1, r12 finds 1,142,808 triples.
  84,887 of them are endpoint swaps of two canonical boards.
  Subtracting gives 1,057,921, the raw count in Yu's `ap` log.

**Planted controls (covering the early rejections).** For each of the
5 placements, replay.cpp builds a legal set of 59–62 points on a random
compatible triple. Each layer has at most 13 points.

At that set's own size and profile, run both programs over **every
triple of its first-endpoint representative**. replay.cpp uses no
filters there. The counts of completable starts agree exactly:
49,592, 5,031, 85,869, 10,749 and 286,534 (see
[plants.txt](evidence/r12/plants.txt)). The planted triple is among
them.

**Limits.**
- The sound reductions are the square symmetry of X and the
  capacity and section bounds. Each is argued above and exercised by
  the planted controls.
- There is no per-rejection certificate.
- At 75 the controls compare zero with zero. The planted runs are
  what test the filters with nonzero answers.

Survivor list: 7,918,642 lines, sha256 in
[survivors75.sha256](evidence/r12/survivors75.sha256). It is
regenerated by the run below and is not committed.

```sh
B=build/a7/yu80/r12; mkdir -p $B
python3 a7/yu80/r12/profiles.py 1:2 > $B/profiles.txt
c++ -std=c++17 -O3 -march=native -pthread a7/yu80/r12/r12.cpp -o $B/r12
c++ -std=c++17 -O3 -march=native a7/yu80/r12/replay.cpp -o $B/replay
RATIO=1:1 $B/r12 none 0 1954 8                         # control: 1,142,808 - 84,887
EXACT=1 COMPLETE=1 $B/r12 $B/profiles.txt 0 1954 8 $B/survivors75.txt
$B/replay triples 1 2 $(seq 0 1953)                    # per-rep triple counts
for i in 0 1 2 3 4 5 6 7; do $B/replay replay $B/profiles.txt $B/survivors75.txt 8 $i & done; wait
$B/replay plant 1 0 1                                  # planted control, then rerun both at TARGET=61
```

The other ratios use the same programs with `RATIO=a:b` and
`profiles.py a:b`. See the cost table below.

### Stronger cross-plane filters (sound, not yet used for an exclusion)

r12.cpp now has two optional filters that span all three fixed planes.
Both are computed once per (triple, placement).

- **`PROP=1`, forced-minimum section propagation** (after Yu §5.3).
  - Let u_c be the exact section maxima in one direction. Each section
    must then hold at least m_c = u_c − (Σu − 75) points.
  - Delete every open cell that no legal filling of size ≥ m_c uses.
  - Alternate the x and y directions until nothing changes. A filling
    search that exceeds `ULIMIT` nodes deletes nothing.
- **`VDP=1`, section count vectors.**
  - For each section, list the achievable vectors (points in each open
    row), each entry 0–2.
  - The profile's four open sizes must equal a sum of one achievable
    vector per section, in both directions.

**Effect at 75.**

| Sample | starts, exact sections | + PROP | + VDP | time |
|---|---:|---:|---:|---|
| 1:2, reps 977–984 | 9,777 | 544 | 177 | — |
| 1:3, rep 1370 | 2,365,802 | 665,214 | 250,540 | 40 s → 28 s (PROP) → 124 s (VDP) |

Exact completion averages about 4 nodes per start, so VDP costs more
than it saves at runtime. It only reduces the replay workload.

**Soundness checks.** With PROP=1 VDP=1, the five planted controls
give exactly the same completable-start counts as before:
49,592, 5,031, 85,869, 10,749 and 286,534 ([plants.txt](evidence/r12/plants.txt)).

**Remaining ratios: not run.**
- [run_ratio.sh](r12/run_ratio.sh) runs one ratio in chunks of 16
  representatives. It replays every chunk with replay.cpp and requires
  matching start counts. Chunk files are deleted afterwards.
- Estimated cost on 8 threads: 1:3 about 4 h plus 1.5 h of replay;
  2:3 and 1:4 about 10–15 h each; 1:5 about 20 h.
- Only 1:3 was sampled (8 reps). The others are scaled from the
  pilot's middle-board counts.
- Skipped on 21 Dec by decision. The three-13 corner is therefore
  closed only for ratio 1:2.
