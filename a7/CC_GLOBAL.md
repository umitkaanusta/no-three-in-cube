# CC task — can a fixed prefix force a global shortage?

Work on attack-a7. Start from e86e02a or its descendants. Execute the
pilot below. Read WRITEUP.md sections 2, 5 and 6, HANDOFF.md “Joint
plane capacities and binary equations”, then budget.cpp branch and
descend, perpplane.cpp test, central.cpp and joint.hpp. Keep the existing
search order. This is an unrestricted 75 experiment. Do not assume
ceiling 11, a full plane, an empty centre or a particular placement.

## One question

Can the search be killed a whole branching level earlier by proving
that different planes compete for the same cells? Test this on actual
expensive surviving nodes before building a fast implementation.

Fix a prefix S of selected points. Let V be the free cells returned
by test and R = goal − |S|. Join two distinct cells of V if they
form a triple with any point of S. Any clique in this graph admits
at most one new point. Look especially for triangles whose three edges
use different fixed witnesses. These give constraints across the cube
even when no single geometric line contains all three vertices.

Use one common set of cell variables across all 21 planes. The earlier
JOINT test allowed skipped planes to disappear and AFFINE lost its
equations under single deletions. Here every remaining point must be
paid for simultaneously in all three views, with every fixed-point
conflict active. The earlier root LP lacked this particular integral
prefix. This is a hypothesis about search cost, not a bound on a(7).

## 1. Freeze a small reproducible benchmark

* Behind a compile flag dump snapshots just after test succeeds in
  budget::branch, before branching. Exclude terminal nodes. Save S,
  done, free, all caps, depth, slack, parent sample ID, Knuth weight
  and baseline child count. Do not mutate the RNG or search state.
  Zero free masks on closed planes. Confirm fixed rows count once.
* Use TIES=3 PRUNE=1 SPLIT=8 and -DREUSE. Start with b7 75 12 J 8 89
  for J=0,1. Use the same inputs for every variant. Collect up to
  64 distinct nodes with at least three open x planes and positive
  fanout. Stratify by depth and slack. Include high-fanout prefixes
  and report their results separately. Keep seeds 97 and 101 held out.
  Add prefixes of the saved 74 with goal 74 as mandatory positives.
* Give sampling 90 seconds. Record coverage, any bias and censored
  nodes. Preserve old binaries and logs under build/a7. Use a fresh
  build/a7/global directory.

## 2. Test strength offline first

Use a continuous LP solver already available locally. No integer
solver search. Maximize sum of v over V with 0 ≤ v ≤ 1. Run the
following nested models on the same snapshots.

1. All residual coordinate plane caps, every geometric line's residual
   capacity 2 − |line ∩ S|, and all edges above.
2. Add all graph triangles, deduplicated. If too many, separate
   violated ones for at most five rounds. Include larger verified
   cliques by greedy extension if cheap. Missing cuts are safe.
3. Add legal board distributions on small domains in ALL directions.
   Compute a valid total cap c for each plane, including fixed points.
   For its axis use slack s = sum of its seven caps − goal. A goal
   completion needs between max(fixed count,c−s) and c points in
   this plane. Enumerate legal boards containing all fixed points
   in that range from fixed ∪ free. Use fill_rows after removing
   secants of the fixed points within this plane. For transverse views
   transpose both masks correctly. Stop at 513 boards and omit that
   entire distribution if truncated. Never constrain a plane to a
   partial catalogue. For complete lists use nonnegative board
   weights summing to one, equating their cell marginals to v.
   A complete empty list is an exclusion. Retain the basic caps
   even for omitted lists. Record which planes were covered.

The size floors are conditional on reaching goal. An optimum below R
indicates a possible exclusion of that target only. Recheck prospective
cuts with the ablations “no cliques beyond lines” and “no distributions”.
Report how many need both. If truncation dominates, retry eight costly
nodes at 4096 boards before judging the idea. Cap the offline pilot
at five minutes. Timeouts and numerical ambiguity mean unknown.

## 3. Separate numerical evidence from a checkable cut

For a promising node try to extract the following integer certificate.
Assign nonnegative integer prices to valid cliques and residual line
or cap inequalities. Assign integer cell prices within each completely
listed plane. Require the total price covering EACH optional cell to
be at least D, a positive integer. Charge each inequality its price
times its residual RHS. Charge a listed plane the maximum sum of
its cell prices over the OPTIONAL part of any listed board. If total
charge < D × R, exclusion follows by summing over any completion.
Plane prices may be signed. Start from rounded duals at D=10000,
repair undercoverage with unit cell upper bounds, and recompute every
maximum with integers. Verify clique edges by integer cross products,
all capacities and full domain enumeration independently. Never prune
from floating point, a timed-out enumeration or a sample. If the LP
is infeasible and no certificate is recovered, label it numerical only.

## 4. Stop or promote

Estimate the fraction of immediate child work cut using sum of
weight × fanout, with raw counts and per-depth results too. Do not
double-count ancestors and descendants as saved subtrees. Report
the high-fanout stratum separately from unbiased probes. Stop if
even the strongest model removes under 10% of weighted children
or cuts only near leaves. If it clears 10%, repeat on held-out seeds.
Only pursue a fast C++ version if it clears 50% on both held-out
seeds and at least one nonterminal cut has an integer certificate.
Target the cheapest successful ablation. A final speed claim needs
paired wall timings with the original adaptive baseline. Report a
negative result plainly and stop if the gate fails.

## Rules

Validate new code against n=3,4,5 with 2,14,4898 exact optima and
no 17,29,41, side-five reference equality, plus the saved 74 trace.
Check that known completions satisfy the new model on sampled prefixes
at each size. Log commands, seeds, node counts, timings and outcomes
in HANDOFF.md. Update WRITEUP.md for significant results. Estimate
runtime first, announce compute-only waits, ask before any run over
30 minutes. Keep proofs and estimates separate. No commit or push.
Preserve uncommitted work. Leave even.cpp, uneven.cpp, check_uneven.cpp,
build/a7/even and queue.sh alone. Stay on side seven except controls.
