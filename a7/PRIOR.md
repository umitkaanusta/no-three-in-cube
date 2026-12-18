# Prior work on the upper bounds: notes

Read on 18 December 2026, for idea 1 of the write-up ("how was a(6) = 64
proved, and would it scale to 7?"). Sources are the authors' own papers
and READMEs. Nothing here was re-run by us. Figures marked *repo* come
from a README or certificate file, not a paper.

## Kudriashov: a(5) = 40 and a(6) = 64 (arXiv 2609.25133, repo oeis-A399138)

**Original proof (paper, Sec. 3).**
* Plain SAT: one variable per cell, "at most two" on every line with ≥ 3
  lattice points, and a global "at least M" totalizer truncated at 2n².
* Symmetry breaking with the 47 lex-leader constraints of the cube group.
* Split by the contents of the first two z-columns. A column holds 0, 1 or
  2 points, giving 16² = 256 pieces at n = 5 and 22² = 484 at n = 6.
  Pieces that resisted were split again on the third column.
* kissat throughout, with Glucose as a second solver at n = 5 only. The
  paper says: "The upper bound for n=6 rests on one SAT solver."
* No total CPU time is given. The monolithic n = 5 instance "defeated
  Glucose for 10,000 seconds while its pieces fell in minutes", and the
  last Glucose piece took 2,785 s.
* Split pieces kept no DRAT traces ("tens of gigabytes").

**DRAT re-proof, 29 Nov 2026 (*repo*, CERTIFICATE.md, separate encoder).**
| n | target | split | cases | solve | DRAT check |
|---|---|---|---:|---:|---:|
| 5 | 41 | ordered deficit profile of the 5 planes in one direction (deficit 9 over 5 planes) | 715 | 6,094 s | 11,454 s |
| 6 | 65 | per direction: which plane is full (12 points), or which plane misses two | 1,728 = 12³ | 16,516 s | 21,095 s |

CaDiCaL 1.7.3 and drat-trim were used. The step from the cases to the
theorem is a written argument, not a checked one.

**Side seven (*repo*).** a(7) ≤ 90, DRAT-checked by a downward ladder:
* K = 98…94: monolithic instances.
* K = 95…93: one formula each, with the plane lemma.
* K = 92: 343 cases (a full plane chosen in each direction).
* K = 91: 854 cases, split into full-plane and all-13 cases.

The K = 94 instance alone took about 5,800 s to solve and 7,000 s to check.
A plain K = 92 formula gave no answer in 500 s. The 98 case was first
excluded by Withers (a(7) ≤ 97). The paper itself gives no bound for n = 7.
It estimates an unaided exhaustive search at n = 6 to be "4.6 × 10²² nodes".

## Lee: a(7) ≤ 88 (repo A399138-upper-bounds, draft v0.2, 12 Dec 2026)

* Each direction has unused capacity of at most 9. Either every direction
  has a full plane (perpendicular case), or a deficient direction forces
  three equally spaced 13-planes (parallel case).
* Exhaustive JS, Python and C++ programs over catalogues of full and
  near-full boards (132 and 15,532 at n = 7). No SAT, no certificate.
* Two implementations, plus an independent check by Claude, share the same
  case split. "The upper bounds are not Lean theorems."
* Also reported: n = 8 ≤ 118, with a conditional result at 118.

## Nishida: a(7) ≥ 74 (arXiv 2612.00585)

* CP-SAT over orbits of each of 26 symmetry classes, 120 s per class.
  The reflection (x,y,z) → (x,z,y) gave 74 in about 15 s.
* Lower bound only. The paper says the only known upper bound is 98, which
  is already out of date.

## What transfers to a 75

1. **The deficit is what made n ≤ 6 tractable.** Write the target as
   2n² − d. Excluding 41 at n = 5 means d = 9, 65 at n = 6 means d = 7, and
   every rung of the side-seven ladder had d ≤ 7. A 75 has **d = 23**.
   Every split in these sources enumerates where the deficit goes among the
   planes, and the number of such distributions explodes with d. With d = 23
   over 7 planes per direction, there are about 4.75 × 10⁵ compositions per
   direction before caps. None of these methods transfers directly. Our
   largest-plane split already uses the same idea in a better form.
2. **SAT needs splitting, as our pilots showed.** Their monolithic n = 5
   failed too. Our "SAT can't re-prove a(5)" pilot ran unsplit, so it
   understates SAT. With the profile split, SAT did n = 5 in 6,094 s against
   0.5–2 s for rectangles.cpp, so SAT is roughly 3,000–10,000× slower there.
3. **SAT time grew only 2.7× from n = 5 to n = 6** (6,094 s to 16,516 s).
   But the deficit fell (9 to 7), so this says little about n = 7. We have
   no n = 6 data point for our own engine, which is the missing
   calibration.
4. **Our 84 is the best upper bound**, ahead of Lee's 88 (no certificate)
   and Kudriashov's 90 (DRAT). It rests on one program,
   [planes.cpp](planes.cpp). A DRAT re-proof of 85 by the ladder method
   would be an independent check (open question 7). Their K = 91 needed 854
   cases, so 85 (d = 13) is probably expensive.

## Follow-ups this suggests

* **n = 6 control:** run our stack-mode and largest-plane searches at n = 6
  with target 65. This gives a third validation size and a scaling point
  against SAT (16,516 s). Our engines are compiled for each N, so this is a
  new build plus a run, cost unknown, which needs a pilot first.
* **SAT on leaves:** only worth it if SAT beats our engine on the hard
  depth-3 and depth-4 subproblems. At n = 5 it loses by about 3,000×, so
  this has a low prior.
* Lex-leader symmetry breaking adds nothing for us: a 75 has trivial
  stabilizer, and our searches already canonicalise the root plane.
