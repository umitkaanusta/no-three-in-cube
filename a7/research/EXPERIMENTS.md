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
