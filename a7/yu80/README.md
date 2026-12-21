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
all layers ≤ 13. Of 38,289 possible size profiles modulo reversal,
37,179 have equally spaced heights with all three sizes ≥ 10 and sum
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
