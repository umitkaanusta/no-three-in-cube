# Toward a(7) = 74 exactly

**Open.** We know a legal 74, and we want to show that no legal 75 exists. This folder keeps only what serves that goal: a Lean core, what we have learned, and the candidate routes.
*Legal* means no three collinear points. W is the known 74.

## What Lean checks

`sh exact7/lean/check.sh`, Lean 4.24.0, no Mathlib, no compiled code trusted.

| Theorem | Says |
|---|---|
| `bound_iff` | "every legal set has at most 74 points" is the same as "no legal set has exactly 75" |
| `cover_bound` | if classes cover S and S has at most kᵢ points in class i, then \|S\| ≤ Σ kᵢ |
| `Certificate.bound` | if the free cells of P split into m classes of pairwise incompatible cells, no legal set containing P has more than \|P\| + m points |
| `p25_bound` | 25 explicit points of W lie in no legal 75 (49 classes, 25 + 49 = 74) |
| `le_74_of_unavoidable` | **if every legal 75 contains some P with such a certificate of total at most 74, then every legal set has at most 74 points** |

The last theorem is the frame of a full proof. One half, checking certificates, now works. The other half is missing: a list of sets P that every 75 must meet.

## What we have learned

1. **Averages fail.** Line counts stop at 98. Pair facts and most triple facts are satisfied by explicit fake 75s (LOCAL.md, SCALE.md).
2. **Coordinate planes are not enough.** 76 points obey every line inside a coordinate plane (SLANTED.md). A proof needs several slanted directions together.
3. **Small sides mislead.** n = 3 and 4 need no slanted lines. n = 4 and 6 have a multiplicative structure that n = 7 lacks (MULTIPLICATIVE.md).
4. **One layer is too little.** Fixing a middle layer and counting lines still allows 95 (DEPTH.md, Section 11).
5. **The right P is small but special.** 25 well-chosen points of W are enough. Sets met by a layer-by-layer search are far worse (DEPTH.md, Section 12).
6. **A 75 would be rich.** Its 75 one-point deletions would be pairwise inequivalent legal 74s (ELEGANT.md, partly computer-assisted). We know one class.

The notes named here are in [a7/research](../a7/research).

## Candidate routes

| | Route | What must be proved | Known obstacle |
|---|---|---|---|
| **A** | Unavoidable sets | every 75 contains one of a manageable list of certified sets P | no idea yet which P are forced |
| **B** | Averaged certificates | one weighted inequality that is negative on every legal 74 | explicit formula works only with 68 or more points fixed |
| **C** | Symmetrisation | every 75 can be made symmetric without losing a point; symmetric 75s are already excluded by computation | false for 2 of 87 classes at n = 5 |
| **D** | Few classes of 74 | fewer than 75 inequivalent legal 74s exist | needs control of all 74s, probably harder than the goal |

## Recommendation: A

It is the only route with a finished, machine-checked half, and partial results add up: each new certificate excludes a definite family of 75s for good.
The first question is whether P can be described by a **pattern** and not a list of points: which features of the 25 points make their certificate work, and can a pigeonhole argument force those features in any 75?
A useful first result would be a certificate for a whole family of sets at once.
If the certificates turn out to depend on exact positions, A becomes another large search and should be dropped.
