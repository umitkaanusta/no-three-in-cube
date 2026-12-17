# Side seven research handoff

Work on `attack-a7`. The goal is an exact value. The current interval is
**74–84**. The lower bound has a Lean proof. The upper bound comes from
one C++ search with internal cross-checks. See [README](README.md) for
the case split. Independent reproduction of the upper bound is outstanding.

## Where to start

The current target is the fractional 75 in [TRIPLES](TRIPLES.md).
Regenerate it with `.venv/bin/python -m a7.triples` from the repository
root. The arrays are local in `build/a7/triples.npz`. The separate check
is `.venv/bin/python -m a7.check_triples`. They contain moments, not a
point set. The [three-row pilot](rows.py) also needs SciPy.

## Next experiment

Start in the central plane x = 3 with rows y = 0, 2, 4, 6. Each row has
29 states, the empty set, seven singletons and 21 pairs. Make one joint
distribution on legal row patterns for each of the four triples of rows.
For unequal row spacings test the integer determinant. The pilot's midpoint
test is specific to equally spaced rows.

1. Match the rounded first, second and third moments on each triple.
2. For each pair of shared rows require both distributions to give the same
   probability for each of the 29 × 29 joint states. These equalities add
   fourth-order information about the two rows simultaneously holding pairs.
3. If feasible, scale up to all 35 triples of the seven rows. Alternatively,
   check one distribution over all legal configurations of the four rows
   together. There are at most 29⁴ = 707,281 patterns before pruning.
4. If infeasible, extract a separating inequality, verify its coefficients
   against legal patterns and bound its margin against the certificate's
   rounding correction. Add it to the global relaxation and reoptimize.
   Excluding this one example would still leave other fractional solutions.

Avoid permanent symmetry assumptions on integer point sets. Symmetry
averaging is valid for these convex feasibility tests when the constraints
and the data are invariant. Keep the distinction between a local numerical
test, a fractional certificate and an unrestricted upper bound.
