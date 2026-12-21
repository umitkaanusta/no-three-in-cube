# Research program experiments (started 21 Dec 2026)

One entry per experiment: hypothesis, method, seeds, budget, baseline,
results, interpretation, decision. Machine: 12 cores (one core was taken by
an unrelated long-running Python job during all runs), 24 GB. Paths are
relative to the repository root. Binaries are built under
build/a7/research/. All found sets are re-checked with verify.py via
a7/research/shared/sets.py or archive.py.

Build:

    d=build/a7/research/ml; mkdir -p $d
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/research/ml/ts.cpp -o $d/ts
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/research/ml/ils.cpp -o $d/ils

## E1. Penalty-tabu baseline (Track A1)

**Hypothesis.** A weighted-line tabu search with adaptive tenure,
aspiration, breakout bumps, halving decay and elite-archive kicks
([ts.cpp](ml/ts.cpp)) beats the earlier tabu (build/a7/tabu/t, whose
source a7/tabu.cpp was never committed) and breakout.cpp.

**Method.** Fixed cardinality K. Moves swap a point on an overfull line
for any outside cell. Delta evaluation is exact, with a correction for the
one line shared by the two cells.

**Seeds/budget/results.**
- n=5 K=40: seeds 1–3, 1 thread, ≤ 0.01 s each.
- n=6 K=64: seeds 1–3, 1 thread: 1.2, 4.0, 2.3 s.
- n=7 K=73, 8 threads, 60 s cap: seeds 1–3 found at 42.7, 49.1, 4.3 s.
- n=7 K=73, 1 thread, 60 s, 8 seeds per config (sweep.sh): 0–2 of 8
  for TMIN=3, STALL=5000/100000, DECAY=0, BUMP=2.
- Old tabu (build/a7/tabu/t), same budgets: 8 threads 2 of 4 (0.95 s,
  53.6 s), 1 thread 0 of 8. The "0.7 s" in HANDOFF was a lucky seed.
  New: about 35k steps/s/thread against 19k.
- n=7 K=74, 8 threads, seed 11: none in 5.4 min (stopped early, ILS was
  better).

**Interpretation.** About 1 hit per 200–250 thread-seconds at 73.
Infeasible-space penalty search is weak at 74.

**Decision.** Superseded by E2 as the main constructive engine. Keep it for
penalty experiments.

## E2. Legal-space iterated local search (Track A1)

**Hypothesis.** ARW-style ILS for maximum independent sets transfers to
the 3-uniform collinearity hypergraph and beats penalty search.

**Method.** [ils.cpp](ml/ils.cpp). Keep S legal. blk[q] counts lines
through q holding two points of S. Local search adds free cells and makes
(1,2)-swaps: remove p, then add two cells whose only blocking lines pass
through p and that are not collinear with any remaining point. A
perturbation forces in k cells (k=1 usually, preferring cells with
blk ≤ 2 with probability LOW=0.7), deleting one point per blocking line.
The forced cells cannot be removed during that iteration, and deleted
points are tabu for TABU=8 iterations. A few (1,1) plateau swaps follow.
A result worse by d is accepted with probability P^d, otherwise the walk
reverts. RESTART=r restarts from scratch after r iterations without
improving the walk best.

**Results.**
- n=5 K=40: ≤ 0.02 s. n=6 K=64: 0.28, 0.29, 0.33 s (1 thread), 10× faster
  than ts.
- n=7 K=73, 1 thread, 30–60 s, seeds 1–3:
  - P=0.25: best 71 in all three. P=0.6: 70.
  - P=0.05: 73, 72, 72. P=0: 71, 72, 72.
  - **P=0.01: 0.83, 1.75, 9.8 s** (all found). P=0.01 PLATEAU=10:
    0.78, 1.70, 9.4 s. P=0.02 PLATEAU=0: 1.4, 4.6, 7.9 s.
- n=7 K=74, P=0.01, 10 seeds × 180 s, 1 thread each: best 73 in all.

**Interpretation.** Legal-space ILS reaches 73 about 50–100× faster than
penalty tabu. Acceptance must be strict but nonzero. 74 remains out of
reach from random starts in 30 thread-minutes.

**Decision.** Main engine for Track A. Next: 74 rediscovery rate (E3),
basin census (E4).

## E3. Basin census of 73s (Track A2 → B1)

**Method.** P=0.01 ALL=1 RESTART=300000, K=73, seeds 1–10, 300 s, 1 thread
each. Every distinct legal 73 is logged and classified up to the 48 cube
symmetries ([canon.py](shared/canon.py)), then put in the shared archive
[archive7.txt](shared/archive7.txt) ([archive.py](shared/archive.py)).

**Results.**
- 2,377 distinct sets in 77 classes. 70 are new compared with the 14
  nontrivial LNS classes of build/a7/lns/new73.txt; 7 coincide with the
  LNS far family.
- Overlap with the best cube image of the saved 74: 21–31 points for
  76 classes, 42 for one. The ILS walks essentially never enter the 74's
  neighbourhood (the 7 LNS classes at overlap 72 were not visited).
- [structure.py](compression/structure.py) on the 85 archived classes:
  - largest plane 13 in 66, 12 in 16, 14 in 3;
  - stabilizer order 1 in 59, 2 in 24, 6 in 2;
  - the centre is never used;
  - 51–57 points on the boundary shell.

**Interpretation.** The landscape has a wide far family of 73s and a
narrow 74 basin. Random-start rediscovery of 74 is the right calibration
metric for any improved search.

## E4. Exact exchange neighbourhoods of every archived class (Track C ↔ A)

**Hypothesis.** A 74 or 75 might sit a few exchanges away from some 73 the
heuristics visit, invisible to them.

**Method.** [neigh.py](patterns/neigh.py) runs the exhaustive
[distance.cpp](../distance.cpp) (independent bounded-distance search
used for the saved-74 exchange radius) around each archived class: delete
k, add k+1. A 75 within k of a 73 contains a 74 within k, so gain 1 covers
both. Hits are reconstructed and verified.

**Controls.** An LNS 73 with overlap 72 returns the saved 74 at k=1,
verified. A far-family class: k=1..6 in < 1 s total; nodes grow ×7–8
per step.

**Results (k ≤ 9, all 84 archived 73s).** The 7 LNS classes with overlap
72 reach the saved 74 at k=1 (verified). For the other 77 classes,
there are zero hits for every k ≤ 9. At k=9 each class takes about 2 s
and 1.1–1.3 × 10⁷ nodes. Log: build/a7/research/patterns/neigh-1-k9.log.

**Interpretation.** No far-family 73 has a 74 or 75 within 9 exchanges.
The far family is locally a dead end, which is consistent with the ILS
never climbing from it.

## E2b. Rediscovering the 74 from random starts (Track A1)

**Method.** ils P=0.01 ALL=1 RESTART=300000, K=74, seed 21, 10 threads,
1200 s (200 thread-minutes, 4.2 × 10⁸ ILS iterations).

**Result.** One 74 at t=537 s (about 90 thread-minutes in), verified.
It is the saved class. No other 74.

**Interpretation.** This is the first rediscovery of the 74 from
unrestricted random starts in this repository. Annealing found it only
inside symmetry class 5, and tabu/breakout never found it. The estimated
rate is about 1 per 100–200 thread-minutes (one event, so very uncertain).
This calibrates 75 searches: hours of ILS without a 75 mean little unless
the 75 basin is much wider than the 74's.

## E5. Learned forced-cell ranking, immediate label (Track A2/A3, negative)

**Hypothesis.** A model predicting whether forcing cell q keeps the
size (delta ≥ 0) improves ILS when used to choose forced cells.

**Method.** `DATA=` logs 12 features per sampled k=1 perturbation:
- blk;
- the sizes of the three axis planes through q, sorted;
- odd-coordinate count, Chebyshev distance to the centre, shell count;
- points in the 3×3×3 neighbourhood;
- tabu age and add frequency;
- deficit to the walk best, and |S|.

Data: seeds 101 (train) and 102 (test), K=74, 60 s each, 88k rows each
(DATARATE 0.05). Label delta ≥ 0: base rate 13%. Positive deltas are 0.6%.

**Results (held-out seed).**
- blk alone: AUC 0.805. Age: 0.739. Plane sizes: about 0.56.
- Logistic regression on candidate features: AUC 0.828.
- LightGBM: 0.856 with all features, 0.829 with candidate features only.
- Deployed as softmax(BETA · logit) over all admissible cells, K=73,
  seeds 1–6, 30 s, 1 thread each (bash, equal wall clock):
  - baseline found 6/6, median about 2.2 s;
  - BETA=1: 5/6, median about 10 s;
  - BETA=0.3: 5/6, median about 9 s.

**Interpretation.** The immediate label rewards greedy choices (low blk),
which reduce diversity, and inference over about 270 candidates costs
time. This confirms the warning against myopic labels.

**Decision.** Abandon immediate-label ranking. A downstream label (walk
best after H iterations, or rollouts) is the only version worth
retrying, and only after the perturbation is shown to be the bottleneck.

## E6. Approximate symmetry of elite sets (Track B1)

**Method.** [approx_sym.py](compression/approx_sym.py). For each archived
class, compute max over the 47 nonidentity g of |S ∩ g(S)|. Control: 5
random sets per class preserving the x-plane sizes (points shuffled
within each x plane).

**Results.**
- Archive (85 classes): 26 exactly invariant (73 or 74), 14 at 70–72,
  and the rest 29–54 (median about 42).
- Controls: 23–38, median about 29.
- The best g for the 74 and its near family is the diagonal mirror
  (x,y,z) → (z,y,x).

**Interpretation.** Elite sets are strongly nearly symmetric, far beyond
profile-matched randomness. A 75 must be asymmetric (WRITEUP 3.1), but it
could be "invariant set plus few defects". If |S ∩ gS| = 75 − d for an
involution g, then A = S ∩ gS is g-invariant and legal with |A| = 75 − d.

**Decision.** Two follow-ups:
- census all invariant 74s (and 73s) exactly with the symmetric searches;
- exact or heuristic extension of invariant cores by d defects.

**Results (k ≤ 11, distance.cpp).** For the 77 far classes, zero hits at
every k ≤ 11. A k=11 search takes 85–96 s per class. Log:
build/a7/research/patterns/neigh-1.log.

**Independent check.** [neigh_check.py](patterns/neigh_check.py) reruns
the same question with exchange.cpp plus check_exchange.run (secant
relaxation plus exhaustive residual tests, no shared search code).
Class 1: 0 solutions for k=1..8 (k=8 takes 5.5 s, about ×10 per k).
Control class 20: the 74 at k=1. The full k ≤ 9 cross-check is pending.

**Stronger control (quality-matched).** Legal sets of size 64–72 logged
by ILS (K=66/69/71, LOGMIN=K−2, 3 s each), 80 per size. Median best
self-overlap: 26, 27, 29, 28, 30, 30, 31, 32, 32 for sizes 64–72.
No set is within 3 of invariant (max 44). For 73s: 26 of 84 classes
exactly invariant, 14 more within 1–3. **Near-symmetry appears sharply
at the top of the landscape (73–74) and is absent at 72 and below.**
This supports the decision above.

## E6b. Modular (mod 7) structure (Track B1/B3, negative)

**Hypothesis.** Elite sets have Fourier structure over Z_7^3. A grid
collinear triple is also collinear in AG(3,7), since steps are ≤ 3 and
coordinates are < 7.

**Method.** [fourier.py](compression/fourier.py) and
[modular.py](compression/modular.py). For each of the 57 projective
directions L, compute the variance V(L) of the level counts
N_c = #{p : L(p) ≡ c}.

**Results.**
- Archive: top-6 non-DC energy share 0.196, against 0.151 for x-shuffle
  controls.
- The dominant frequency class is (±1,±2,±3) in some order (55% of top
  slots, 14% expected). The best direction has this kind in 36/85
  classes, against 14% for shuffles.
- Quality-matched control: ILS legal sets of size 64–71 also prefer kind
  (1,2,3) (47–61%). Normalized max variance V/|S| rises only from 2.32
  (64) to 2.44 (73). The saved 74 has 2.75, with levels
  [14,9,8,18,17,4,4] along (1,3,1).

**Interpretation.** The mod-7 imbalance is a property of legal sets in
general, not of elite quality.

**Decision.** No modular generator for now. Possibly revisit as a
feature only.

## E8. Census of invariant large sets (Track C/B)

- Orbit-level ILS [symils.cpp](ml/symils.cpp), cases 1–6, MINSIZE 72,
  one thread each, stopped at about 23 min:
  - case 1: 275 sets of 72;
  - case 2: 105 of 72;
  - case 3: none;
  - case 4: 71 of 72 and 4 of 73;
  - case 5: 482 of 72 and 22 of 73;
  - case 6: 19 of 72 and 5 of 73.
  It never reached the known invariant 74 of case 5. Too weak as a census.
- CP-SAT on the orbit-reduced problem (symcensus.py, 1 worker, 60 s per
  solve, floor 73): no solution in 90 s for case 5. Abandoned.
- Exact census with slices.cpp, case 2, target 74, 6 threads:
  108/7,308 first boards in 450 s, extrapolating to about 8.5 h, against
  3 s at target 75. Cost explodes as the target drops by one, so an exact
  invariant-74 census (needed for an exhaustive "near-symmetric 75"
  theorem: A = S ∩ gS is g-invariant with |A| = 75 − d) is out of budget
  for every case. Stopped.

## E7. Symmetric-pair perturbations in ILS (Track A ← B)

**Hypothesis.** Since the top of the landscape is nearly symmetric,
forcing q together with g(q) (probability PSYM, fixed g per walk) finds
74-level basins faster.

**K=73, seeds 1–6, 30 s, 1 thread each (bash).**
- Baseline: 0.85–8.5 s, 6/6.
- SYMG=5 (diagonal mirror) PSYM=0.5: 0.68–8.4 s, 6/6, on par.
- SYMG=7 PSYM=0.5 / PSYM=1: 4/6 and 0/6. A bug made every walk use the
  central inversion (seed mod 5 was always 0), whose invariant sets top
  out at 72, so this is a negative control. Fixed to cycle cases 2–6.

**K=74 rate, SYMG=5 PSYM=0.5, seed 41, 6 threads × 1200 s.** One 74
(the saved class) at 567 s. That is 1 in 120 thread-minutes, against 1 in
200 for the baseline: indistinguishable with single events.

## E9. Campaigns with symmetric pairing (Track A, 1 h × 3 threads each)

Both runs: K=75, LOGMIN=73, ALL=1, RESTART=300000, KNOWN=archive7.txt.
(a) seed 51, plain; (b) seed 52, SYMG=7 (cases 2–6 by thread), PSYM=0.3.

**Correction.** NOVEL=1 was intended to restart walks that re-enter
known classes. NOVELMIN defaults to K−1 = 74, so it acted only on 74s and
both runs were effectively plain ILS, with (b) adding symmetric pairing.
Future runs must set NOVELMIN=73.

**Results.**
- (a): 2,455 distinct legal 73s and one 74 (saved class, t=290 s);
  5 new 73 classes.
- (b): 2,266 distinct 73s, no 74; 16 new 73 classes.
- Archive now: 1 class of 74 and 105 of 73, all verified.

**Interpretation.** Plain ILS keeps returning to about 90 known 73
classes, so its reachable top level looks nearly saturated. Symmetric
pairing reaches about 3× as many new basins per thread-hour.

## E4 (cont.). Exact sweep of the 21 new classes

`neigh.py 11 1 new i 6`: all 21 new classes give zero hits for k ≤ 11.
In total, **98 far-family 73 classes have no 74 or 75 within 11
exchanges**.

## Constructive evidence so far

ILS time in this session at K ≥ 74 is about 0.9 thread-days in total:
- r74_21: 200 thread-minutes;
- sym5: 120;
- nov a/b: 360;
- r75_31: 900 when finished.

It produced 3 hits of the saved 74 (about one per 150–250
thread-minutes when hunting 74 or 75), no other 74 class and no 75. If a
75 had a basin as wide as the 74's under these dynamics, about 4–6 hits
would be expected. This is weak evidence, since basin widths can differ
by orders of magnitude.

## E4 (complete). Independent cross-check

neigh_check.py k ≤ 9 on all 105 classes of 73 then in the archive, 6
processes, 54 CPU-minutes in total. Solutions occur only for the 7 near
classes (overlap 72), at k=1, each giving the saved 74. **For every far
class both implementations agree: no 74 for k ≤ 9.** k=10, 11 rest on
distance.cpp alone. Logs: build/a7/research/patterns/check-*.log.

Later classes:
- E10 added two far classes (overlap 27, 24): k ≤ 11 clean, 18–32 s
  each at k=11. They are not yet cross-checked.
- A third E10 class has overlap 73 (the saved 74 minus a point).

**Tally: 100 far classes with no 74 or 75 within 11 exchanges.**

## E2c. Long 75 hunt (Track A)

r75_31: K=75, LOGMIN=74, P=0.01, RESTART=300000, seed 31, 5 threads ×
10,800 s (900 thread-minutes, 1.88 × 10⁹ iterations). One 74 at
t=8,575 s (saved class). No 75.

## E10. ILS restarts seeded from invariant sets (Track A ← B)

INITS = the 1,310 invariant 72/73 sets from E8 (symils). NOVEL=1,
NOVELMIN=73, KNOWN=archive, seed 61, 5 threads × 3600 s.
At about 33 min: 539 distinct 73s, one 74 (saved class, t=486 s, about
40 thread-minutes), 3 new 73 classes (two far, one the 74 minus a point).

## E11. ILS restarts seeded from slab-crossover children (Track B5)

[crossover.py](compression/crossover.py): 1,500 children of random
archive pairs under random cube images, joined at a random axis cut, then
greedily repaired. Mean size 59.4, max 70. Run: INITS=children,
NOVEL=1, NOVELMIN=73, seed 71, 5 threads × 3600 s.

**E10 final (3600 s × 5 threads).** One 74 (saved class); 5 new 73
classes (4 far, 1 = the 74 minus a point).

**E11 result: leakage.** In about 11 min, 9 distinct 74 sets, all the
saved class. That is 10–20× the baseline rate, but the parents included
the saved 74 and its near family, so crossover rebuilt it. All 9 new
archive classes from E11 are the 74 minus a point (overlap 73). Stopped.

## E11b. Crossover seeds from far-family parents only (leakage control)

MAXOV=42 (99 parents), 1,500 children (mean 59.4, max 73), seed 72,
5 threads. At 30 min: 1,585 distinct 73s, **no 74**.

**Interpretation.** Far-family material does not recombine into the 74.
The E11 rate was entirely leakage. Crossover is a cheap generator of
many distinct 73s, but there is no evidence it reaches new 74 basins.

## E12. Exact neighbourhoods of invariant seeds (Track C ← B)

The 1,310 invariant sets from E8 form 756 classes:
- 728 classes of 72: case 5: 488, case 1: 97, case 2: 77, case 4: 55,
  case 6: 11;
- 28 classes of 73: case 5: 23, case 4: 3, case 6: 2.

All overlap the saved 74 in fewer than 60 points.
[neigh.py](patterns/neigh.py) with SEEDS=, gain 2 for 72s (any 74, hence
any 75, within k) and gain 1 for 73s:
- **all 728 classes of 72: zero hits for k ≤ 9** (about 4 s each);
- **all 28 classes of 73: zero hits for k ≤ 10**.

Logs: build/a7/research/patterns/neigh-2sym.log, neigh-1sym.log.

**Interpretation.** No 75 (or 74) sits within 9–10 exchanges of any
invariant core found. This is evidence against the simplest
"invariant core plus few defects" form of a 75, though only for the
cores found.

## E13. Seeds from larger-grid witnesses (negative, no campaign)

Restrict the n=8–11 witnesses to every contiguous 7×7×7 sub-cube, which
stays legal. The largest restrictions have 60 (n=8, mean 58), 48 (n=9),
40 (n=10) and 36 (n=11) points: the big witnesses are hollow and their
sub-cubes lose the shell. These are no better than random starts, so no
campaign was run. Pool: build/a7/research/compression/bigseeds.txt.

## E14. Long symmetric-pairing campaign (finished)

long81: SYMG=7 PSYM=0.3, NOVEL=1 NOVELMIN=73, KNOWN=archive, seed 81,
6 threads × 10,800 s. Log: build/a7/research/ml/long81.log.

**E4 k=12 (stopped).** One class finished k=12 (no hit). At about 10 h
for all 120 classes on 5 cores, the value per CPU-hour was too low, so
the run was replaced by E15.

## E15. ILS under plane ceilings (Track A ↔ C)

**Rationale.** The M=12 regime (largest coordinate plane 12) carries
about 80% of the estimated exhaustive cost at 75, and ceiling 11 is the
regime of WRITEUP 3.4. Heuristic maxima under ceilings show how much
slack these cases have. Any 74 with all planes ≤ 12 would be a new class,
since the saved 74 has a 13-plane.

**Method.** `PLANECAP=c` in ils.cpp:
- adds are allowed only if every axis plane through the cell has room;
- (1,2)-swaps account for shared planes;
- forced insertions also delete a random point from each full plane.

Checked: 1,237 sets from a cap-12 test are legal and have every plane
≤ 12.

**Pilots (1 thread).**
- Cap 12: 73 reached within 60 s (1,237 distinct 72/73).
- Cap 11: best 72 in 120 s (3,949 distinct 71/72). No 73.

**Campaigns.**
- cap12: K=74, NOVEL on 73s, 3 threads × 7200 s, seed 91.
- cap11: K=73, LOGMIN=72, 2 threads × 7200 s, seed 92.

Logs: build/a7/research/ml/cap12.log, cap11.log.

**Interim at about 20 min.**
- cap12: 81 distinct 73s (all planes ≤ 12), **0 new classes**, all
  already in the archive. No 74.
- cap11: 118 distinct 72s in 12 classes, no 73.
- long81 (E14): 1,029 distinct 73s, **0 new classes**, no 74.

**Saturation.** Several different dynamics now return only known 73
classes:
- plain;
- symmetric pairing;
- invariant seeds;
- crossover seeds;
- ceiling 12.

The searchable 73 level appears to have about 120 classes up to
symmetry: 102 far, 18 near the 74. Every far class has been swept
exactly to k=11.

**E4 cross-check of the later far classes.** neigh_check.py k ≤ 9 on the
5 far classes added after the first cross-check (from E10 and E11b):
0 solutions. Every far class now has two-implementation agreement for
k ≤ 9.

**Final (E14 + E15).**

| run | budget | iterations | distinct sets | new classes | 74s |
|---|---|---|---|---|---|
| long81 (SYMG=7, K=75) | 6 thr × 10,800 s | 2.25 × 10⁹ | 2,225 × 73 | 0 (7,578 revisits) | 1, the saved class |
| cap12 (K=74) | 3 thr × 7,200 s | 7.2 × 10⁸ | 287 × 73 | 0 (1,128 revisits) | 0 |
| cap11 (K=73) | 2 thr × 7,200 s | 5.0 × 10⁸ | 227 × 72 in 19 classes | n/a | 0, and no 73 |

The archive still holds 121 classes, with exactly one 74 class. The
long81 74 canonicalises to the saved 74.

Decision: the ILS-reachable 73 landscape is saturated. Under a ceiling
of 11 per coordinate plane the reachable maximum is 72; under a
ceiling of 12 it is 73, and every class found there is already known.
More runs of these dynamics will not produce a new basin. Stop
spending CPU on them.

## E16. Plane-section obstruction to Moser-style weighted inequalities (exact LP, negative)

Question: can any system of weighted (e.g. point-type) inequalities, each
supported on one lattice plane section, prove a(7) ≤ 74? For a section R
let t*(R) be the largest t with t·1_R in the convex hull of legal subsets
of R. By duality t*(R) is the best ratio max_S w(S)/w(R) over weights
w ≥ 0. If t*(R) ≥ 75/343 for all R, the uniform point satisfies every such
inequality.

[patterns/section_tstar.py](patterns/section_tstar.py): all planes with ≥ 10
cube points (278 up to symmetry; the list is the same for normal
coefficients ≤ 6 and ≤ 20, max coefficient used is 5). Sections with ≤ 9
points have t* ≥ 2/k > 75/343 from a uniform random pair. Column generation
with HiGHS master and exact CP-SAT pricing; every section converged
(primal = dual). Lower bounds are rechecked in rationals from the primal
mixtures of legal sets.

Result: **min t* = 0.27545**, attained by the 7×7 sections (coordinate
planes and x+y=6). Every other section has t* ≥ 2/7 (x+y+z=9: 2/7).
0 of 278 below 75/343 = 0.21866. So the uniform point at density 0.27545
satisfies every plane-section inequality at once, and the best bound any
such LP can give is ≥ 343 × 0.27545 ≈ 94.5.

Decision: type-weighted or defect-weighted inequalities on single plane
sections, coordinate or oblique, cannot help. Combined with the
plane-legal 75s of WRITEUP §3.4 (which defeat integer arguments on
coordinate planes too), the Moser-style direction needs regions spanning
several planes, where the region obstruction of WRITEUP §5 already
shows density ≥ 0.231 for 6 layers.

Log: build/a7/research/patterns/tstar.log.

**Three-layer pilot.** [patterns/slab_tstar.py](patterns/slab_tstar.py) on
the central slab z ∈ {2,3,4} (147 cells, 949 lines, stabilizer-invariant
weights on 20 orbits), stopped at iteration 41 after 448 s:
0.2524 ≤ t* ≤ 0.2857. The lower bound is a legal mixture, so this slab
cannot support an inequality below 75 either. Not converged; larger slabs
need weighted max on ≥ 5 layers, about as hard as a(7) itself. Not pursued.

## E17. SAT ladder: cell encoding vs explicit projections (negative)

**Question.** Does adding projection variables to a Kudriashov-style SAT
encoding change how solve time grows with deficiency (98 − K), not just the
constant factor?

**Method.** [sat/encode.py](sat/encode.py), [sat/solve.py](sat/solve.py),
[sat/ladder.sh](sat/ladder.sh). Encoding A: cell variables, all 16,427
collinear triples forbidden, a global "at least K" totalizer, and lex-leader
breaking under the 47 cube symmetries. Encoding B: A plus unary counts on each
axis line, an exact per-direction total of K (the deficiency budget), and
equal projected sums for every coordinate plane. Solvers: kissat 33c079a and
CaDiCaL 601d873, built in build/sat. Both encodings reproduce a(3)=16 and
a(4)=28 (both UNSAT one point above), and find a 40 at n=5, with every model
re-checked. Results are in build/sat/ladder/results.txt.

**Results (n=7, all UNSAT, seconds).**

| K | A kissat | B kissat | A cadical | B cadical |
|---|---:|---:|---:|---:|
| 98 | 2.3 | 0.8 | 2.6 | 0.3 |
| 97 | 12.2 | 5.4 | 15.8 | 5.7 |
| 96 | 147 | 28.9 | 126 | 46.4 |
| 95 | 612 | 116 | 1,087 | 220 |
| 94 | stopped | 606 | stopped | 800 |

Mean growth per unit of deficiency: A 6.4× (kissat) and 7.5× (CaDiCaL);
B 5.2× (kissat) and 7.2× (CaDiCaL). The last step was 4.2× for A and 5.2× for B
on kissat. The K=93 and n=5/K=41 runs were stopped by choice.

**Interpretation.** B is a 4–5× constant-factor gain with no clear change in
the growth rate. Extrapolating B from K=94 at about 5× per step to K=75 gives
roughly 10^16 CPU-seconds. Splitting divides that time but does not change
the growth rate.

**Decision.** Reject pure SAT, in either encoding, as a route to a(7). The
only SAT use still untested is as an incremental oracle on heavily fixed
subproblems inside the custom search (depth 3–4 nodes).

## E18. Parallelogram (additive-energy) lower bound (negative)

**Claim checked.** For an N-set with no three collinear, pairs with the same
unsigned displacement v share no endpoint and are not collinear, so
P = ½ Σ_v C(r(v), 2) counts nondegenerate parallelograms. Convexity over the
18 / 216 / 864 displacement classes, with plane-balanced 2A + B ≥ 1095,
gives P ≥ 1305 at N=75. The derivation is correct.

**Measured.** The saved 74 has P = 2,877 (bound 1,201). The 120 archived 73s
have 2,426–2,878 (median 2,635; bound 1,098). 75-point random subsets, not
legal, average 3,250. Capping r(v) by the number of lines with direction v
(each line holds at most one pair) raises the bound only to 1,207 (N=74) and
1,307 (N=75).

**Interpretation.** The bound uses only the pair count and plane balance, so
it holds for every N-subset of the cube and cannot produce a contradiction
by itself. A contradiction would also need an upper bound on P below the
lower bound. The 74 alone shows that any such upper bound would have to be at
least about 2,877, more than twice the lower bound.

## E19. Fewest violations at exactly 75 (negative, discovery)

**Question.** How close do 75-point sets get to legal, counting violated
lines (lines with 3 or more points), and do near-misses lead anywhere
other than the saved 74?

**Observation.** A 75 with exactly one violated line becomes a legal 74
when any one of that line's points is removed. So every one-violation 75
is a legal 74 plus one cell that sits on exactly one line already holding
two points.

**Measured.** [min_viol75.py](patterns/min_viol75.py) on
[archive7.txt](shared/archive7.txt):
- The saved 74 plus its best free cell violates 2 lines. No free cell
  violates only 1.
- Each 73 plus two cells: at least 2 violations in 24 classes, 3 in 55,
  4 in 40 and 5 in 1. The search covers pairs among the 60 least-blocked
  free cells, so these numbers are upper bounds on the true minima.
- Penalty tabu ([ts.cpp](ml/ts.cpp)) at K=75, seeds 1 and 2, 60 s each on
  1 thread (machine loaded): best 5 and 4.

**Interpretation.** Two violations at 75 come free from known sets. One
violation needs a 74 class other than the saved one. So a catalogue of
one-violation 75s is empty unless a new 74 exists, and searching for one
is the 74 search that E2–E15 already exhausted. This is heuristic
evidence for optimality, not a proof.

**Decision.** Skip one-violation catalogues, parallel tempering between
violation levels, and overlap limits against the 74. The far family
already overlaps it in only 21–31 points (E3). The one untried
discovery idea is oversized 76–80 sets scored by the minimum number of
points that must be removed to make them legal. Run it only as a side
bet on spare cores.

## E19. Four-layer slab obstruction to linear certificates (exact, negative)

**Statement.** Let ℱ be the regions contained in some union of 4 parallel
coordinate planes, in any of the 3 directions and at any 4 heights. No
nonnegative combination of valid linear inequalities, each supported on a
region in ℱ, proves a(7) ≤ 74. This includes inequalities nobody has written
down yet. The uniform point x = 75/343 satisfies all of them at once.

**Proof.** By symmetry it suffices to treat the 19 classes of 4-subsets H of
heights, up to h → 6−h. For each slab R_H, a mixture of legal subsets of R_H
and their images under the stabilizer of R_H puts marginal ≥ 75/343 on every
cell. So (75/343)·1_R lies in conv(legal subsets of R), because that hull is
down-closed. This passes to every subregion by projection, and the uniform
point is the same for every region.

**Method.** [patterns/slab_tstar.py](patterns/slab_tstar.py) with
`SEEDS=shared/archive7.txt` (the 74 and the 73s under all 48 symmetries,
restricted to R), `STOP=75/343`, CP-SAT pricing capped at 20 s, run by
[patterns/slab4_run.sh](patterns/slab4_run.sh). Certificates are in
build/a7/research/patterns/slab4/*.cert. Each was rechecked by
[patterns/check_slab_cert.py](patterns/check_slab_cert.py), which takes lines
from model.grid_lines and derives the group from the 48 cube symmetries
itself, all in exact rationals. Total wall time about 30 min on 12 cores.

**Results.** 19 of 19 pass. Smallest certified marginals: 1234 0.218707,
0234 0.218737, 0245 0.218739, 0134 0.218753, 0123 0.218789. The target is
0.218659. Largest: 0156 0.221839. The runs stopped early, so these are lower
bounds on t*, not its value.

**Interpretation.** Together with E16 (plane sections), any linear
certificate excluding 75 needs regions that meet at least 5 parallel
coordinate layers. Regions mixing directions and oblique slabs are not
covered. Case splits and integer rounding are outside the statement, so
exhaustive search is unaffected.

**Next.** The 5-layer slabs (8 classes) are the natural follow-up. If they
pass, a linear certificate needs 6 of the 7 layers.

## E20. Extremal ladder on equally spaced triples (sampling, negative)

Split 75 by W, the heaviest equally spaced layer triple over all axes
(33 <= W <= 39 with planes <= 13), and price each rung. Estimated total is about
4.5e5 CPU-years, against 26,500 for budget.cpp. Rung 34 alone is 3.3e5. Caps
inherited from higher rungs save about 25% at W = 33 and nothing measurable at
W = 36. Controls: all 4,898 sets of 40 and no 41 at side five.
Decision: drop it. See [../ladder/README.md](../ladder/README.md).

## E21. Failing cores and oblique plane bounds on the ladder (sampling, negative)

- **Cores.** Failing board triples keep about 22–25 of 33–35 points. The
  time-weighted best-case reuse is 20–100× for W = 33–35 and about 1.5× at W = 36, assuming cores are free and
  never overlap. No violations against the 4,898 sets of 40 at side five.
- **Oblique bounds.** 38 non-coordinate normals, per-normal exact section
  maxima, checked at every node. Controls pass (side five complete). At 75
  they cut nothing: 0 root kills over 140k pairs at W = 33, time ×1.41. The
  bound misses by a median of about 5 points.
- **Decision.** Per-normal oblique bounds are dropped. Details in
  [../ladder/README.md](../ladder/README.md).
