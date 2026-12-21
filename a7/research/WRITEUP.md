# Three-track research program on a(7): verified conclusions

Status 21 Dec 2026. Interval: **74 ≤ a(7) ≤ 80** using
[Yu's reported bound](https://doi.org/10.5281/zenodo.25471019), not repeated in
full here. Our own completed bound is 84. Details, seeds and budgets are in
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

**The saved 74 was rediscovered from unrestricted random starts**, first
after about 90 thread-minutes (seed 21). This is the first such
rediscovery in the repository.
- About 2.5 thread-days of ILS at K ≥ 74 gave 5 independent hits, all
  the saved class.
- A crossover campaign gave 9 more hits, also the saved class, but that
  was leakage from parents near the 74.
- No other 74 class and no 75 has been seen.

**The reachable 73 level looks saturated.** The archive holds 120
classes of 73. A one-hour 5-thread run that restarts whenever it re-enters
a known class re-entered known classes 5,286 times and found 3 new ones.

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
  check_exchange.py) agrees for k ≤ 9 on every far class: the first 105
  classes, then the 5 far classes added later.
- k = 10, 11 rest on distance.cpp alone. The count is now
  102 far classes, plus 18 near classes (overlap at least 72 with the
  74), which are the 74 minus a point or a few cells from it.

**No 74 or 75 near any invariant core found (exact, one
implementation).** None of the 728 classes of invariant 72s found by the
orbit-level search has a 74 within 9 exchanges, and none of the 28
classes of invariant 73s within 10.

**A 75 forces new 74 classes (exact, elementary).** Let S be a 75. Each
S∖p is a legal 74. If S∖p were an image of the saved 74 W, then S would
share 74 points with an image of W. The exchange searches cap that at 59
(main WRITEUP, "Exchange distance"). So all 75 subsets S∖p are 74s
inequivalent to W. One class covers at most 48 of them, since S∖p
determines p, so a 75 yields at least two new 74 classes. Likewise, each
far archived 73 shares at most 61 points with any 75 (k ≤ 11 above).
Hence the failure to find any second 74 class, after about 3 thread-days
of diversified search, counts against a 75 as well. It remains heuristic
evidence.

These are local statements about specific basins. They explain why
search stalls there, and they justify restarting a walk that re-enters a
known basin.
