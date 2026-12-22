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

| `Tree.bound` | the forcing lemma below, for whole proof trees |
| `a3_le_16` | **a(3) ≤ 16**, proved completely in this frame by a tree with 172 leaves |

So the frame works from end to end at side 3. At side 7 the missing part is a manageable list of sets P that every 75 must meet.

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

## Route A: state on 22 December 2026

**Forcing lemma (proved in Lean as `Tree.bound`).** Cover the free cells of P by classes with capacities: a class of pairwise incompatible cells holds one point, an empty line holds two. Set some classes aside
so that the rest hold at most 74 − |P| points together. Then every legal 75 containing P has a point in the classes set aside. Starting from P = ∅ and repeating gives an unavoidable list with no guessing.

**Good news: small certificates are common** ([core_search.py](core_search.py), searches of 50 seconds; the certificates found are valid upper bounds, up to the program being right).

| Set | Smallest certified subset found | Random subsets, average bound at 30 / 40 / 50 points |
|---|---:|---:|
| the known 74 | 26 (25 in an earlier search) | 82 / 75 / 74 |
| seven inequivalent 73s | 28 to 30 | 81–86 / 74–76 / 73–74 |

So the 25 points are not a special feature of the known 74.

**Bad news: a list of positions is too long.**

* The forcing lemma as programmed ([forcing_size.py](forcing_size.py)) needs 172 steps at side 3, about 10^6 at side 4, 10^11 at side 5 and **at least about 10^19 at side 7** (sampled, no symmetry used, likely an
  underestimate). That is worse than the existing search.
* Better choices cannot rescue it. A heuristic count ([list_size.py](list_size.py)) compares all legal k-sets with the k-subsets of a single 75. A list of 25-point sets would need about 10^14 entries up to symmetry, and larger sets need more.
  This assumes that a 75 has no special feature to exploit.

**Consequence.** Route A survives only with certificates for *patterns*: one certificate that covers millions of position sets at once, or a proved special feature of every 75 that makes the list short.

**Pattern certificates: tested, and they do not help.** Two short hand proofs explain why counts are weak.

1. *Column counts never close a case by line counting.* Suppose a pattern prescribes the number c ≤ 2 of points in each vertical column, 75 in total. Put weight c/n on each cell of that column. Vertical lines have
   weight c ≤ 2. Any other line meets each column at most once and has at most n cells, so its weight is at most n · 2/n = 2. All line capacities hold and the total is still 75.
2. *Loose points cause few clashes.* Suppose P is known only to have one point in each of several blocks. If no block lies wholly on the line xy, each point can be chosen off that line, so x and y do not clash for that choice.
   (If the chosen points must also form a legal set, this needs checking.) An exact point affects every line through it; a block can affect at most one line.

Test ([pattern_tree.py](pattern_tree.py)): prove a(n) < target by splitting cases, closing a case when the linear program with all line capacities stays below the target. Splits are on cells only, or also on counts in lines, pieces of
axis lines and layers.

| n, target excluded | Cells only | Cells or counts |
|---|---:|---:|
| 3, 17 (exact) | 3 cases | 4 cases |
| 4, 29 | 73 cases (exact); sampled 10^1.8–10^1.9 | sampled 10^1.9–10^2.0 |
| 5, 41 (sampled, 9 to 19 descents) | 10^5.1, 10^6.1 | 10^5.5 |

Count splits were rarely chosen and never shortened the tree. Only these kinds of count were tested, so this is evidence against pattern certificates, not a proof that none exists.

**Side result: linear programs close cases much earlier than the forcing lemma.** Compare 3 with 172 at side 3, and 73 with about 10^6 at side 4. The units differ: every linear program case costs far more.
Sampled sizes: 10^5.5 and 10^7.4 at side 6 (target 65; 4 and 3 descents), and **about 10^12 at side 7 (target 75), from only two finished descents** of depth 40 and 41. A third had reached depth 51 unfinished, so the true
size is probably larger. At about 9 programs a second and 9 per case split, 10^12 cases would cost tens of thousands of CPU-years, or of the order of a thousand if all 48 symmetries could be used. This is too uncertain to
compare with the 26,500 CPU-years of the existing search. Everything here is floating point and proves nothing by itself.

**Verdict.** By the test set in advance, route A with position lists or count patterns is dropped. It would reopen only with a proved special feature of every 75.

## Route C: dropped on 22 December 2026

Most of this was already known in [EXTREMAL.md](../a7/research/EXTREMAL.md), whose Section 11 has the new part. Both side-five exceptions are *doubly blocked*: every empty cell lies on at least two secants, so no
one-for-one exchange exists. The known 74 has the same property. Of 17 archived 73s far from symmetric, none could be shown to symmetrise without loss, and 6 were proved unable to for all 19 involutions.
