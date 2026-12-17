# Checking the bounds in Lean

All theorems use the integer grid and cross product from
[NoThreeInCube.lean](NoThreeInCube.lean). A lower bound asserts that a list
of the given length exists. An upper bound applies to every list of distinct
points in the grid satisfying the same collinearity predicate.

| Side | Lower bound in namespace `NoThreeInCube` | Upper bound in namespace `FullPlanes` |
| ---: | --- | --- |
| 7 | [`a7_ge_74`](OtherWitnesses.lean) | |
| 8 | [`a8_ge_94`](OtherWitnesses.lean) | |
| 9 | [`a9_ge_117`](NoThreeInCube.lean) | [`a9_le_158`](UpperNine.lean) |
| 10 | [`a10_ge_138`](OtherWitnesses.lean) | [`a10_le_198`](UpperLarge.lean) |
| 11 | [`a11_ge_164`](OtherWitnesses.lean) | [`a11_le_239`](UpperLarge.lean) |

## Replay

Run the commands below from the project root with Lean 4.24.0 installed via
elan. The script builds the shared library from the Lean source on each run.
The proofs require no Mathlib, solver, saved search output or downloaded tables.

| Command | Scope |
| --- | --- |
| `(cd lean && lean NoThreeInCube.lean)` | Just the 117 points |
| `sh lean/check.sh` | Both bounds at nine |
| `sh lean/check.sh large` | The 117 points and the upper bounds at ten and eleven |
| `sh lean/check.sh all` | All theorems in the table |

The last two commands use eight threads for the enumeration. On an Apple M4 Pro,
the combined ten and eleven computation took 14 minutes 55 seconds. Lean may
print nothing during this step. The default command checks side nine separately.
The script exits on the first failed command.

## What the kernel checks

The point lists are literals in the proof files. For each list the kernel
checks its length, absence of duplicates, grid membership and the three
cross-product components for each unordered triple, stopping at the first
nonzero component. The proofs of `swap12`, `swap23` and `ordered_sound` recover
the statement for every ordering. The additional witness proofs split the
computation into groups of eight first points to limit memory use.

The lower bounds use `decide +kernel`. Their printed dependencies are limited
to Lean's standard axioms. To regenerate the two files from the plain text
coordinates run `python3 gen_lean.py`. A clean checkout should show no diff.

## What the upper proofs check

1. [Layers.lean](Layers.lean) partitions any legal list by height. Each layer
   has at most two points per row. Equality at the layer bound forces equality
   in every row.
2. [Planes.lean](Planes.lean) generates candidate full layers row by row. A bit
   at position `y*n+z` represents the cell with coordinates `(y,z)`. Selecting
   points removes cells on lines through pairs of selected points. A branch
   can stop as soon as a remaining row has fewer than two available cells.
3. [Coverage.lean](Coverage.lean) proves that these pruning steps preserve
   every legal full layer. More precisely, for each actual full layer the
   catalogue contains a candidate using only points of that layer. This
   direction of inclusion suffices. Any forbidden triple found in these
   candidates would also occur in the original placement.
4. [Layers.lean](Layers.lean) proves that an occupied integral midpoint in
   three equally spaced layers contradicts the original integer cross product.
   At nine, [Test9.lean](Test9.lean) checks that no ordered triple of full
   layers survives. At ten and eleven, [Chains.lean](Chains.lean) checks
   that no two surviving triples can share the final two layers of the first
   and the initial two layers of the second, in order.
5. [UpperNine.lean](UpperNine.lean) and [Counts.lean](Counts.lean) combine
   these restrictions on the full heights with the individual layer bounds.
   [UpperLarge.lean](UpperLarge.lean) supplies the finite checks for the two
   larger cubes. No theorem assumes symmetry of the chosen points.

The finite checks in Test9 and Chains use `native_decide`. Their results rely
on Lean's compiler and runtime. The corresponding `#print axioms` output
includes `Lean.ofReduceBool` and `Lean.trustCompiler`. The kernel checks the
proofs that connect these computations to the geometry.
