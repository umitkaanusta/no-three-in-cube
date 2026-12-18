# Execute the shared empty line search

Work in /Users/umitkaanusta/workplace/no-three-in-cube on attack-a7.
Preserve uncommitted work. No commit or push. Leave the paused 84 search
and scripts alone. Stay on side seven except for the validation controls.
Estimate time before running. Ask before any run over 30 minutes.
Announce compute-only waits. Keep updates short. Log commands, counts,
timings and cutoffs in a7/HANDOFF.md. Separate proofs from pilots.

Read the HANDOFF section "Shared empty lines", then voids.cpp,
early_rows.cpp and central.cpp through complete(). Start executing
the steps below. No literature search, solver survey or new SA run.

## 1. Drop the central size assumption for the (1,1) case

All coordinate planes have size at most 11. The x=2 and x=4 planes
each have 11 points, both avoiding y=1 and z=1. The centre plane x=3
can only have 9, 10 or 11 because 75 − 6×11 = 9. The 11 case is done.
Use the existing executable interface. The last argument is the middle
size. Stride 1 is exhaustive. Set the directory once in your shell.

    d=build/a7/voids
    mkdir -p "$d"
    for n in 3 5 7; do
        clang++ -std=c++17 -O3 -mcpu=native -pthread -DN=$n a7/voids.cpp -o $d/new$n && mv $d/new$n $d/v$n
    done
    python3 -m a7.test_voids
    $d/v7 1 1 257 8 10
    $d/v7 1 1 257 8 9

Multiply each pilot time by 257. Expect the order of minutes. If safe
run these individually, after estimating each. Save stdout and check
exit status, DONE, 3466 boards, 3005218 sampled pairs and hits.

    $d/v7 1 1 1 8 10
    $d/v7 1 1 1 8 9

For any SET, independently check the coordinates in verify.py. Stop and
report a valid 75 immediately. If both exhaustive runs have zero hits,
state the result without assuming anything about x=3 beyond the ceiling.
Apply coordinate reflections and permutations. This covers planes two
steps apart on either side of the centre, with common empty lines at
distance one from the transverse boundaries. It does not settle 75.

## 2. Speed up the remaining cases before scaling

In a new driver or a guarded path specific to voids, enforce a necessary
condition while building the middle board. The y=u plane through the
common missing row has at most 10 cells, since two of its seven x rows
are empty. It needs at least 9. The other five x rows must all be
occupied, and at most one can be a singleton. The same holds for z=v.
Every other y plane and every other z plane has at least 10 points.
The two deficits are independent across y and z.

Use early::Search::base and loss. For a partial middle board m,
outside x planes have domains base[x] minus the union of loss[i][x]
for i in m. For x=3 use m | free. For the special y row, cap the
popcount in each of the five domains at two and require sum >= 9.
Repeat for the special z column. Run first with three rows left.
Use a second check with two left only if a pilot pays for it.
Avoid scanning irrelevant bits by precomputing the losses on the two
stripes and short circuiting as soon as a second missing cell appears.
Keep the original one-row check. Never require a full double row until
the single available deficit has actually been spent.

Validate with the original driver on identical strides. Compare sorted
surviving triples (instrument full board masks, not just counts), plus
the final output. Include (1,1) size 9, where the pilot had survivors.
Run test_voids for n=3,5 and the known 74 after every change. The
controls lack the special hole assumptions, so also test the new cut
directly against completions on reduced examples where its assumptions
hold. For a generic side n use lower bound goal − (n−1)×ceiling.
Do not apply the side-seven threshold of 9 to a different problem.

## 3. Extend to the other boundary cases

Pick the faster validated implementation. For each pair (0,1), (0,0)
and each middle size 10,9 run a timing pilot first.

    $d/v7 0 1 509 8 10

Substitute the indicated coordinates and sizes. Multiply by 509.
Only change 509 to 1 after estimating. Never split a long job to evade
the approval rule. Expected pair counts are 7367041 and 8023380.
If every case closes, the result covers any common empty row and
column both within one step of the boundary, without fixing the
central size. A shared empty row alone is a different, much larger case.

## 4. Next structural attack if the above closes

Exploit the exact remaining deficit in y and z. In each direction the
plane through the hole is either size 9 with all six others 11, or
size 10 with exactly one other 10 and five 11s. For each direction
keep a bitset of these seven possible deficit locations. Intersect it
with the possibilities left by the current transverse capacities.
If a transverse plane is forced to be 11, propagate it back to the
middle board. For each possible middle row, compute the best completion
of its transverse board with that row fixed and reject the row if no
remaining deficit location can support it. Cache by fixed and available
masks. Benchmark at common hole (1,2), stride 4093, middle size 11.
Compare with mode 2 on exactly the same pairs. Keep only measured wins.

## Live status at transfer
First read this override. The (1,1) and (0,1) middle 11 cases are DONE with zero hits. The (0,0) run was launched next with v7 0 0 1 8 11, no log. If HANDOFF lacks a DONE result for it, verify no run is active and rerun that command after a stride 509 pilot (around 4 minutes). Do not infer an exclusion from a pilot. The optional relaxation experiments in build/a7/voids are separate from the exact search.
