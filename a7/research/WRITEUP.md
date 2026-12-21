# Three-track research program on a(7): verified conclusions

Status 21 Dec 2026. Interval unchanged: **74 ≤ a(7) ≤ 84** (82 reported
by Wessel, unchecked). Details, seeds and budgets are in
[EXPERIMENTS.md](EXPERIMENTS.md). "Exact" means an exhaustive computation
with a positive control. "Heuristic" means search evidence only.

## 1. Constructive search (Track A)

**Legal-space ILS beats penalty search by one to two orders of magnitude
(heuristic).** [ils.cpp](ml/ils.cpp) keeps the set legal and uses
(1,2)-swaps, forced insertions and strict acceptance (P=0.01):
- n=6 optimum (64): about 0.3 s on one thread;
- n=7 73: median about 2 s on one thread;
- penalty tabu ([ts.cpp](ml/ts.cpp), an improved version of the
  notebook's): about 200–250 thread-seconds per 73, and the old binary
  is slower still.

**The saved 74 was rediscovered from unrestricted random starts**, once,
after about 90 thread-minutes (seed 21). This is the first such
rediscovery in the repository. No other 74 class and no 75 has been seen.

**Learned move ranking with an immediate label hurts (heuristic,
negative).** The model predicts the immediate outcome of a forced
insertion (AUC 0.83–0.86 on a held-out seed), but steering by it lowers
the success rate at equal wall clock. The label rewards greed.

## 2. Structure of elite sets (Track B)

**Near-symmetry is specific to the top of the landscape.** Measure the
largest overlap |S ∩ g(S)| over nonidentity cube symmetries g:
- 73s and 74s: 26 of 85 classes are exactly invariant and 14 more are
  within 1–3 points;
- legal sets of size 64–72 from the same search, and profile-matched
  random sets: median 26–32, never within 3.

A 75 cannot be invariant (main WRITEUP 3.1). Whether a 75 must be nearly
invariant is open. The cheapest exact route (a complete census of
invariant 74s) costs about 8.5 h for the easiest symmetry type alone.

**Mod-7 Fourier structure is generic (negative).** Legal sets favour
linear forms of kind (±1,±2,±3) mod 7 at every size from 64 up. This is
not a mark of quality.

## 3. Exact local exclusions (Track C)

**No 74, hence no 75, within 11 exchanges of any far-family 73 (exact,
one implementation for k ≥ 10).** The archive
[archive7.txt](shared/archive7.txt) holds 77 classes of 73 overlapping
every image of the saved 74 in at most 42 points. For each, no legal set
arises by deleting k points and adding k+1, for 1 ≤ k ≤ 11 (distance.cpp,
via [neigh.py](patterns/neigh.py)). A 75 within k exchanges of a 73
contains a 74 within k exchanges, so 75s are excluded too.
- Positive controls: the 7 classes of 73 near the saved 74 return it at
  k=1.
- An independent second implementation (exchange.cpp plus
  check_exchange.py) agrees where it has been run so far.

These are local statements about specific basins. They explain why
search stalls there, and they justify restarting a walk that re-enters a
known basin.
