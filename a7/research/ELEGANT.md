# Structural arguments about a hypothetical 75

22 December 2026. The interval is unchanged: **74 ≤ a(7) ≤ 80** (80 is Yu's
reported bound). Nothing here is close to a proof that a(7) = 74.

Each claim is labelled **proved** (by hand), **computer-assisted** (by hand plus a
finished exact computation), **evidence**, or **open**.

Notation: A legal set has no three collinear points. F(A) is the set of
empty cells on no secant of A, and b(x) is the number of secants through
the empty cell x. W is the saved 74. G is the group of 48 cube symmetries.
S always denotes a hypothetical legal 75.

## Main results

| Result | Status |
|---|---|
| "\|A\| = 73 ⇒ \|F(A)\| ≤ 1" holds exactly when every 75-set has at least two collinear triples | proved |
| The archive's "none of 120 admits two" follows from knowing only one class of 74 | proved, from the exact 11-exchange result |
| The analogue of the conjecture is false at n = 5, and true at n = 3, 4 and 6 | computer-assisted |
| \|F(A)\| ≤ (2n² − \|A\|)^(3/2) for every n | proved |
| A 75 yields at least 75 classes of 74, 2,677 of 73 and 2,597 asymmetric 73s with two inequivalent asymmetric extensions (before: 61, 1,232, 378) | computer-assisted |
| A legal set of 73 or more points has stabilizer of order 1, 2, 3 or 6 | computer-assisted |
| No linear argument from line capacities can rule out two free cells | proved, from the TRIPLES.md certificate |

## 1. Two free points and one collinear triple

Let M(N) be the least number of collinear triples in an N-subset of the cube.

**Theorem 1 (proved).** The following are equivalent.

1. Some legal 73 has two free points.
2. Some 75-set contains at most one collinear triple.
3. a(7) ≥ 75, or some legal 74 has an empty cell with b(x) = 1.

*Proof.* (1 ⇒ 2) Let u, v be free for A and B = A ∪ {u,v}. A triple in B
missing u lies in A ∪ {v}, which is legal. So every triple contains both
u and v, and its third point lies on the line uv. That line has at most one
point of A because u is free. So B has at most one triple.
(2 ⇒ 1) If B has the one triple {u,v,w}, put A = B∖{u,v}. Both A ∪ {u} and A ∪ {v}
miss one point of the triple, so both are legal. If B is legal, remove any two points.
(2 ⇔ 3) If B has the one triple {u,v,w}, then B∖{u} is a legal 74 with
b(u) = 1. The converse is adding x. ∎

The proof works for every n and every size, with 73, 74, 75 replaced by
m, m+1, m+2.

**Corollary 2 (proved).** W has a cell with b = 2, so M(75) ≤ 2. Therefore

* M(75) = 0 exactly when a(7) ≥ 75,
* M(75) = 1 exactly when a(7) = 74 and the conjecture fails,
* M(75) = 2 exactly when the conjecture holds.

So the conjecture is a(7) = 74 plus one more statement. Any proof of it
must also exclude 75-sets with a single violation, which makes it the harder target.

**Corollary 3 (uses the exact 11-exchange result).** If the conjecture fails,
there is a 74 not equivalent to W. If M(75) = 1, the three 74s obtained
from {u,v,w} are all inequivalent to W.

*Proof.* The three 74s differ pairwise by one exchange. No other 74 lies within
eleven exchanges of an image of W. So none of the three is an image of W.
If M(75) = 0, use the earlier result that no S∖{p} is equivalent to W. ∎

**What this says about the archive.** An archived 73 with two free points
would have produced a new class of 74. The archive has one class of
74, so the count "109 have none, 11 have one, 0 have two" had to show a zero. It adds no
evidence beyond the failed searches for a second 74. All 11 extendible
classes belong to the near family of W.

### The solved cubes (computer-assisted)

| n | optimum | optimal sets | min b over empty cells | \|F\| for extendible sets of size a(n)−1 |
|---|---:|---:|---|---|
| 3 | 16 | 2 | 3 for both | always 1 |
| 4 | 28 | 14 | 3 for all | always 1 |
| 5 | 40 | 4,898 | **1 for 4,392**, 2 for 504, 3 for 2 | 1 for 171,584 and **2 for 12,168** |
| 6 | 64 | 1 class | 3 | always 1 |
| 7 | 74 known | 1 class known | 2 for W | open |

So M(41) = 1 and the analogue fails at n = 5. The n = 6 row uses the earlier
exhaustive search that found a single stack of 64. An explicit 39 in the side-five
cube has free cells (0,3,2) and (2,3,0), and it is listed at the end.

**Conclusion.** No rigidity theorem of the form "size a(n)−1 forces
|F| ≤ 1" holds for all n. A proof at n = 7 must use something special to 7.
Below 73 there is nothing to prove: removing two points of W gives a
72 with at least two free points, and smaller sizes follow the same way.

## 2. A rigidity theorem near 2n²

**Theorem 4 (proved).** Let A be legal in the n×n×n grid and d = 2n² − |A|. Then
each axis projection of F(A) has at most d points, and

    |F(A)| ≤ d^(3/2).

In particular |A| = 2n² − 1 forces |F(A)| ≤ 1. In the plane, |A| = 2n − d
forces |F(A)| ≤ d².

*Proof.* Fix an axis. An axis-parallel line through a free cell holds at most one point
of A, and the other lines hold at most two. The number of lines in this direction that meet
F(A) is the size of the projection π(F). Hence |A| ≤ 2n² − |π(F)|. The
Loomis–Whitney inequality gives |F|² ≤ |π₁F||π₂F||π₃F| ≤ d³. In the plane,
F lies in the product of its two projections. ∎

**Distance from the target.** At n = 7 and |A| = 73, d = 25 and the bound
is 125, against the desired 1. At n = 5 and |A| = 39 it gives 36, and the truth is 2.
The theorem is only strong near 2n², and a(7) is far below 98.

**Planar corollary (proved).** If u ≠ v are free for A and P is a coordinate
plane containing both, then |A ∩ P| ≤ 12, since u and v lie in different rows
or in different columns.

## 3. Near-symmetries of a 75

This replaces most of the slack in DELETIONS.md. I rechecked every
argument there. All are correct, including 61, 1,232 and 378.

For g in G let D(g) = {p ∈ S : gp ∉ S} and ρ(g) = |D(g)| = 75 − |S ∩ gS|.
Then ρ(g) = ρ(g⁻¹), ρ(gh) ≤ ρ(g) + ρ(h), and ρ(g) ≥ 1 for g ≠ 1 because a 75 is
asymmetric. Call an orbit of a subgroup H *partial* if S contains some but not
all of it. S is a union U of full H-orbits plus parts of partial orbits.

**Two observations (proved).** Each partial orbit of H = ⟨g₁,…⟩ contributes at
least 1 to some ρ(gᵢ). Every cell of a partial orbit is free for U: U is H-invariant, one cell
of the orbit lies in S ⊇ U, and H moves it to the others.

**Theorem 5 (computer-assisted).** For every legal 75:

1. ρ(g) ≥ 2 for every g of order 4 or 6.
2. At most one of the 19 involutions has ρ = 1. Hence ρ(t) + ρ(u) ≥ 3 for
   any two distinct involutions t, u.
3. At most one of the four threefold axes has ρ(g) = 1.

*Proof.* (1) If ρ(g) = 1 there is one partial ⟨g⟩-orbit. For order 4 it contributes at most
three points, so U is a g-invariant legal set of size at least 72 with a free cell. The
complete lists contain only sets of size 72, four for each of the two types, and none
has a free cell. For order 6 the partial orbit contributes at most five points. No invariant
U of size at least 70 has a free orbit bringing the total to 75.

(2) Suppose ρ(t) = ρ(u) = 1. There are at most two partial orbits of H = ⟨t,u⟩.
The order of tu is 2, 3, 4 or 6. Listing all partial patterns on all
orbits gives the largest number of points they can contribute, and so a lower bound for |U|.

| tu has order | pairs | points in partial orbits | needed \|U\| | outcome |
|---|---:|---:|---:|---|
| 2 (all 7 classes of V4) | 75 | ≤ 3 | ≥ 72 | every V4-invariant legal set has ≤ 72 points, and the 162 listed sets of 72 have no free cell |
| 3 (two classes of S3) | 24 | ≤ 5 | ≥ 70 | half turns: no candidate; mirrors: two candidates of size 70 with 5 free cells, no two of which can be added together |
| 4 (four pair classes, D4) | 48 | ≤ 7 | ≥ 68 | every listed set has 68 points and no free cell |
| 6 (D6) | 24 | ≤ 11 | ≥ 64 | direct 343-cell model infeasible |

(3) Two different threefold axes generate the rotation group A4. The
direct model with ρ = 1 for both rotations is infeasible at size 75. ∎

**Corollary 6 (computer-assisted).** A legal set with at least 73 points has
stabilizer of order 1, 2, 3 or 6, and in the last case the group is S3.

*Proof.* No group of order 4 fixes a set of more than 72 points, so the 2-part of the
order is at most 2. The cyclic group of order 6 has exact maximum 72. ∎

The archive attains orders 1, 2 and 6 at size 73.

**Theorem 7 (computer-assisted).** The subsets of a legal 75 include at least

* **75** inequivalent 74s, so all one-point deletions are inequivalent,
* **2,677** inequivalent 73s,
* **2,597** inequivalent asymmetric 73s, each with two inequivalent asymmetric
  extensions to 74.

*Proof.* If g maps S∖A onto S∖B with |A| = |B|, then D(g) ⊆ A and D(g⁻¹) ⊆ B.

*Triangle completion.* Let g have order 3 and ρ(g) = 1, with partial triangle T and U = S∖T.
If S contains two vertices of T, rotation shows that every two vertices can be added to U. A collinear triple in
U ∪ T would then contain all of T, which is an equilateral triangle. So U ∪ T is a legal invariant 76.
Since 76 ≡ 1 mod 3 and the axis holds at most two points, it has exactly one fixed point. Removing that point gives a symmetric 75,
a contradiction. Hence S contains just one vertex p of T, and D(g) = D(g⁻¹) = {p}.
(This argument is from [THREEFOLD.md](THREEFOLD.md), rechecked here.)

*One point.* Then ρ(g) = 1, A = D(g) and B = D(g⁻¹). For involutions A = B. Orders 4 and 6 are excluded by
Theorem 5, and for order 3 A = B by triangle completion. So all 75 deletions are inequivalent.

*Two points.* Any two equivalent deletions are related directly by some g.
The involution t with ρ(t) = 1, if any, pairs {p,x} with {p,tx} and costs at most 37 classes.
The threefold axis with ρ = 1, if any, permutes the 74 pairs containing p. Here |U| = 74, so U has two fixed points and 24
triangles, and the cost is 48. An involution with ρ = 2 fixes its deletion pair. The noninvolutions with ρ = 2 form at most
13 further inverse pairs, one equivalence each. This leaves 2775 − 37 − 48 − 13 = 2,677.
Without the threefold axis it is 2775 − 37 − 14 = 2,724.

*Two extensions.* Discard the pairs {p,q} for which S∖{p,q}, S∖{p} or S∖{q} is symmetric. The two special
points lie in at most 147 pairs. Elements with ρ = 2 cost at most 13 + 18 = 31. This leaves 2775 − 147 − 31 = 2,597. ∎

If the threefold case were excluded, the last two numbers would be 2,724 and 2,669.
The remaining threefold case is a C3-invariant 74 with two axis points and a free off-axis triangle whose three sides are
each blocked by one point of U. The blockers form a full orbit in the same plane x+y+z = constant.

[BRIDGES.md](BRIDGES.md) proves most of Theorem 5 by hand when a(7) = 75.

**What this does not give.** These are consequences of a 75, not a contradiction.
Corollary 3 says that not even one of the 75 classes is known. That
is circumstantial evidence, and searches reach some classes far more easily than others.

## 4. Direction B: two prescribed free cells

**Theorem 8 (proved from TRIPLES.md).** For every pair u ≠ v there is a fractional
73 with weights in [0,1], zero at u and v, total at most 2 on each line and at most 1
on each line through u or v.

*Proof.* TRIPLES.md certifies a linear functional E of degree 3 with total 75. Every pair
has E[XᵤXᵥ] > 0, since it is a sum of nonnegative triples and the noncollinear ones are
positive. Put yᵢ = E[XᵢXᵤXᵥ]/E[XᵤXᵥ]. The certified product conditions give
0 ≤ yᵢ ≤ 1 and total at most 2 on each line. Also yᵤ = yᵥ = 1 and Σyᵢ = 75. Delete u and v. ∎

So Hall conditions, matching deficiencies and any weighting of line capacities
cannot prove the conjecture. Matching between directions through u and
v is a subset of these inequalities.

**How far off the bounds are.** To prove the conjecture a bound must reach 72.

| Bound | Value |
|---|---|
| Lines through one cell (each may hold one point) | 145 at the centre, up to 289 |
| LP with all lines and coordinate planes, 7 choices of (u,v) | 94.3 to 96 |
| Same LP with one free cell, and with none | 97 and 98 |
| Pencil of planes through uv, exact capacity of each, 7 choices | 108 to 210 |

The pencil is worse than the trivial bound because most of its planes are thin and
fill up completely. Two free cells buy only about 2 to 4 units of the
25 that are needed. Combining exact plane distributions with the LP was not tried here.

## 5. Direction C: the distribution of b

For empty x, b(x) = |A| − r(x), where r(x) is the number of lines through x
that meet A. So b(u) = 0 says only that A looks injective from u. The smallest number of
lines through a cell is 145, so no cell is forced to have b > 0 by counting.

The side-five cube has real examples with b(u) = b(v) = 0. I compared 259 sampled
39s having two free cells with 1,838 having one (**evidence**).

| | \|F\| = 1 | \|F\| = 2 |
|---|---:|---:|
| mean Σ b | 363.7 (320–387) | 367.8 (353–380) |
| mean Σ b² | 1859 (1406–2167) | 1918 (1783–2032) |
| mean max b | 11.8 | 11.7 |
| mean number of cells with b = 1 | 3.2 | 3.0 |

The ranges for |F| = 2 lie inside those for |F| = 1. I found no inequality on these statistics
that sees the second zero. Theorem 1 explains the difficulty: the second zero encodes one missing
violation, not a global change.

## 6. Other approaches

1. **Count violations instead of excluding them (Section 1).** Useful as a reformulation.
   It places the conjecture above a(7) = 74 in difficulty.
2. **Projection inequalities (Section 2).** Gives a theorem for all n. Quantitatively
   weak at n = 7.
3. **Near-symmetry as a length function on G (Section 3).** The productive one. The gap: a
   75 is only known to have an involution with overlap at least 12, while
   Theorem 5 speaks about overlaps of 73 and 74.
4. **Caps in affine space over F₇.** Collinear cells remain collinear mod 7, but not
   conversely. A cap in AG(3,7) has at most 50 points, so a 75 must contain modular lines
   with three or more points. Each point sees 74 others along 57 directions, which gives at least
   75·17/3 = 425 modular triples. W has 856 and a random 74-set had 910. There is no upper bound on
   wrapped triples to collide with this, so the approach stops there.
5. **Spheres and convex shells.** A sphere about the centre meets each line at most twice, so all
   its lattice points together are legal. As a region it has capacity equal to its size and gives
   no upper bound. W spreads over 16 of the 19 shells and does not favour a few.
6. **Compression.** Pushing each column of W down gives a set with 132 violated lines.
   Compression preserves the axis capacities but destroys oblique legality, so extremal sets
   cannot be assumed compressed.
7. **Local averaging.** M(N) ≥ ⌈N·M(N−1)/(N−3)⌉ by deleting a point. It only
   carries violations upward from 75, so it cannot show M(75) > 0.

## 7. Computations and checks

Replay from the repository root:

    python3 a7/research/elegant/smallcubes.py
    python3 a7/research/elegant/nearsym.py
    build/a7/research/venv/bin/python a7/research/elegant/nearsym_sat.py

* `smallcubes.py` and `nearsym.py` need the existing `build/a7/budget/b3`, `b4`, `b5`.
* **Orders 4 and 8** use a layer enumeration. At side five it reproduces exactly the invariant sets in the census
  of 4,898, for all groups of order 2, 4 and 8. At side seven, V4 classes that can be sliced along
  two different axes gave the same answer (one class).
* **Orders 6 and 12** rest on CP-SAT alone. This affects parts 1 (order 6), 2 (tu of order 3 or 6) and 3 of
  Theorem 5, and through them Theorem 7. A second solver has not been run.
* The merge counts in Theorem 7 were tested on planted 75-point sets, ignoring legality. The bounds held,
  and were attained in the mirror case.
* Theorem 5 also uses the earlier exhaustive result that no 75 is symmetric.
* **Unfinished:** 75s with ρ = 1 for one threefold axis. CP-SAT gave no answer in 1,500 s on 8 threads.

## 8. The next question

**How nearly symmetric can a 75 be?** Precisely: find the largest k for which every legal 75 satisfies
ρ(t) + ρ(u) ≥ k for all commuting involutions t ≠ u. Theorem 5 gives k ≥ 3.

It is the best next step for three reasons.

* Large sets drop off sharply under V4. The maximum is 72 and nothing of size 72 extends.
* The next values need only V4-invariant sets of slightly smaller size with many free cells, and that
  enumeration took seconds to four minutes per class at 72.
* The archived 73s tend to be nearly symmetric: E6 found 40 of 85 classes within 3 points of invariance.

This would not settle a(7) alone. That also needs a proof that a 75 must be nearly symmetric, and the
present guarantee (12 shared points) is far too weak. The first concrete step is the threefold case left open above.

## Example: a legal 39 in the side-five cube with two free cells

Free cells: 032 and 230. The one triple of the resulting 41-set is 032, 131, 230.

    011 013 021 023 034 042 044 101 110 114 123 124 130 131 142 201 203 210 211 234
    243 244 302 303 314 320 324 331 333 340 341 400 402 412 420 421 433 441 443
