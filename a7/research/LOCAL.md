# A local proof at side three, and what it lacks at side seven

22 December 2026. Hand proofs. Sections 4 and 6 use explicit examples checked in exact arithmetic. **a(7) is still open.**
This follows [DEPTH.md](DEPTH.md), Section 6. A *local* proof uses only facts about cells on
one or two lines. It needs no list of legal sets. Write x_c ∈ {0,1} for occupation of the cell c.

## 1. The crossing inequality (any side)

**Lemma 1.** Let two lines cross at c, and let α, β be the numbers of points on them
other than c. For a legal set

    x_c ≤ (2−α)(2−β).

*Proof.* If x_c = 1 then α, β ≤ 1. If x_c = 0 then α, β ≤ 2. ∎

Expanding gives 4 − 2(α+β) + Σ x_a x_b, over a on one line and b on the other. So it
is linear in points and pairs. The pairs come with a plus sign and must be paid for:

**Lemma 2.** If a, b, e are collinear then x_a x_b ≤ 1 − x_e.

## 2. Side three

Let C, E, F count occupied corners, edge cells and face centres, and z the cube centre.

**Theorem 3.** N ≤ 16.8 for every legal set at side three. Hence a(3) ≤ 16.

*Proof.* Let A be the number of cube edges with both corners occupied.

* Lemma 1 at a face centre, with the two diagonals of the face, gives x_f ≤ 4 − 2u + s. Here u counts
  occupied corners of the face and s its sides with both corners occupied. Each corner is on
  three faces and each cube edge on two, so F ≤ 24 − 6C + 2A.
* Lemma 2 on the twelve cube edges gives E ≤ 12 − A.

Twice the second plus the first eliminates A:

    6C + 2E + F ≤ 48.                (1)

The twelve face diagonals and the twelve lines edge–face–edge give

    3C + 2F ≤ 24,                    (2)
    E + F ≤ 12.                      (3)

Then (2/15)(1) + (1/15)(2) + (11/15)(3) is C + E + F ≤ 6.4 + 1.6 + 8.8 = 16.8.
If z = 0 we are done. If z = 1 each of the 13 antipodal pairs holds at most one point and N ≤ 14. ∎

With the census value a(3) ≥ 16 this gives a(3) = 16. Only (1) is nonlinear. Line capacities
alone allow 18. No positive semidefinite matrix was needed.

This refutes 17 points directly. It is not a depth-1 certificate in the sense
of DEPTH.md, which is a condition on legal 16-sets.

## 3. The same ingredients cannot work at side seven

**Theorem 4.** No nonnegative combination of line capacities, Lemma 1 and Lemma 2, linear in
points and pairs, excludes 75 points at side seven. The same holds for 84 points.

*Proof.* Take a uniformly random N-subset of the 343 cells. It is a real distribution, so the
size is N and all pair moments are consistent. We check that each inequality holds in expectation. Put
ρ = N/343 and κ = ρ(N−1)/342. For N = 84, ρ < 0.24491 and 0.05943 < κ < 0.05944.

* Capacities: 7ρ < 2.
* Lemma 2: κ + ρ < 1.
* Lemma 1 with i, j ≤ 6 other cells on the lines: the expected right side is 4 − 2ρ(i+j) + ijκ.
  It decreases in i and j since 6κ < 2ρ. At i = j = 6 it exceeds 0.261 > ρ.

For N = 75, ρ < 0.2187 and κ > 0.0473, and the last value exceeds 0.45 > ρ.
A combination excluding N would be violated in expectation. ∎

**What the fake reveals.** It fails the *conditional* capacity

    x_c·(1 − α) ≥ 0,

because in the random 75-set an occupied cell on a seven-cell line sees 6·74/342 ≈ 1.30 other points
there on average, and at most 1 is allowed. So this is the first missing fact. It is a statement
seen from an occupied point, which is what depth 1 supplies.

A second constraint is known. AXIS.md, Theorem 6, has an explicit set of 75 points obeying every
line inside a coordinate plane. So lines varying in all three coordinates must be used as well.

## 4. Facts about pairs can never exclude 75

Let d_ℓ = 2 − |T∩ℓ| be the slack of a line ℓ with at least three cells. The *basic facts* are
x_c ≥ 0, 1 − x_c ≥ 0 and d_ℓ ≥ 0. Pair facts are products of two basic facts, squares of affine functions, and the
equation Σx_c = 75 multiplied by an affine function. They include the conditional capacity, since x_c·d_ℓ = x_c(1−α)
for c in ℓ, and Lemma 1, since

    (2−α)(2−β) − x_c = d_ℓ d_ℓ' + x_c d_ℓ + x_c d_ℓ'.

**Theorem 5.** Some numbers y_p, y_pq satisfy every pair fact for 75 points at side seven. So no
combination of pair facts excludes 75, whatever the weights.

**Construction.** Read coordinates modulo 7, so the cube becomes F₇³. Put y_p = ρ = 75/343 and y_pq = ρκ(q−p), where κ
depends only on the direction of q − p in F₇³. Write a direction by its absolute values in {0,1,2,3}. Up to scaling and order:

| Class | Directions | κ |
|---|---:|---:|
| Q: all nonzero entries equal (queen directions) | 13 | 1/6 |
| A: one zero, the others unequal | 12 | 6/25 |
| B: (1,1,2) | 12 | 1/4 |
| C: (1,1,3) | 12 | 23/100 |
| E: (1,2,3) | 8 | 229/1200 |

*Size.* A direction has six nonzero multiples, and 6Σκ = 74. So Σ_q y_pq = 74ρ, as needed.

*Squares.* The matrix is translation invariant on F₇³, so characters diagonalise it. A nontrivial character has a kernel
plane with eight directions, and its eigenvalue is

    λ = ρ(1 − 74/6 + 7·Σ_{directions in the plane} κ).

So each plane needs Σκ ≥ 34/21 ≈ 1.6190. By the class of the normal vector:

| Normal | Directions in the plane | Σκ |
|---|---|---:|
| (1,0,0), (1,±1,0) | 4Q+4A, 4Q+2B+2C | 1.6267 |
| (1,±1,±1) | 3Q+3B+2E | 1.6317 |
| class A | Q+A+2B+2C+2E | 1.7483 |
| class B | 2Q+2A+2C+2E | 1.6550 |
| class C | Q+2A+2B+3C | 1.8367 |
| class E | Q+3A+3B+E | 1.8275 |

*Conditional capacity.* A line of five or more cells is a queen line, and (L−1)/6 ≤ 1. On other lines (L−1)κ ≤ 3/4.
For q off ℓ the sum of κ over ℓ is at most 7/4 < 2, so x_q d_ℓ is fine. As E d_ℓ ≥ 2 − 7ρ > 0.469 and 2ρ < 0.438, so is (1−x_q)d_ℓ.
Products of the cell facts alone follow from κ ≤ 1 and 2ρ < 1.

*Two lines.* Write E(d_ℓ d_ℓ') = m m' + Cov with m = 2 − Lρ.

* If both lengths are at most five, the variance of |T∩ℓ| is below m² (the ratio of standard deviation to m is at most 0.88). Apply Cauchy–Schwarz.
* If ℓ has seven cells it is a full line of F₇³. The eight planes through a queen direction have Σλ = (23/6)ρ. So
  Cov(|T∩ℓ|, x_q) ≥ −(23/6)ρ/49 > −0.0172 for q off ℓ, and it is positive on ℓ. For L' ≤ 7 this gives
  E(d d') ≥ 0.469(2 − ρL') − 0.0172L' > 0.
* If ℓ has six cells, it is a full line without one cell r. That costs at most ρ(1/4−ρ) < 0.0069 more per cell of ℓ' and
  ρ(1−ρ) < 0.171 more if r is in ℓ'. For L' ≤ 6 the loss is below 0.32, while m m' > 0.47. ∎

**Check.** [local/pair_fake.py](local/pair_fake.py) confirms all of this in exact arithmetic for all 4429 lines.
The least E(d_ℓ d_ℓ') is 0.112 and the least eigenvalue is (4/75)ρ. The conditional capacity is tight exactly on
seven-cell lines.

## 5. What this means

* At side three pair facts, with one multiplication by the centre cell, are enough. At side seven they are not.
* The missing information is about three points at once. Pairs alone let a set look legal because no pair
  fact records that a *particular* collinear triple is absent. Only the average along the line is seen.
* The fake lives on the torus F₇³. It treats a cube line and its wrapped-around translates alike.

The same question for triples is settled next.

## 6. Local facts about triples cannot exclude 75 either

**Lemma 6 (hand proof).** A fake triple distribution that vanishes on collinear triples and is invariant under all translations
of F₇³ has size at most 66.

*Proof.* Take a direction of F₇³ outside the class (1,2,3). Every three-point subset of a line in that direction has a translate that is collinear
in the cube, so it gets weight zero. Hence an occupied point sees on average at most one other point on such a line. In the eight remaining
directions the three-term progressions still vanish, and a progression-free subset of Z₇ has at most three elements, so
at most two others are seen. These bounds hold for fakes with positive semidefinite links too. In the first case all pairs seen
from p vanish, so E[α²] = E[α] and E[α] ≤ 1. In the second the allowed pairs {q,r} with 0 form the 6-cycle 1,3,2,6,4,5. It is
bipartite, with classes {1,2,4} and {3,5,6}. Each class sees no pair, so it contributes at most 1. Hence N − 1 ≤ 49 + 2·8. ∎

So the symmetry used in Section 4 must be dropped. Use instead that **any** nonnegative symmetric weight on noncollinear
triples gives consistent marginals: sum over r and divide by 73, sum over q and divide by 74, then scale to size 75.
Only inequalities remain to be checked.

**Theorem 7 (computer-assisted).** There are y_p, y_pq, y_pqr for 75 points at side seven, invariant under the cube symmetries, with
y_pqr = 0 exactly on collinear triples, satisfying the size equations and

* positive definiteness of the second moments of the other points, both given x_p = 1 and given x_p = 0, for every p,
* E[u·v·w] ≥ 0 for u, v, w cell facts (x_c or 1−x_c), for two cell facts and one line slack,
  and for one cell fact and two line slacks.

So no combination of these facts excludes 75.

*Verification.* [local/triple75.npz](local/triple75.npz) has one integer from 23 to 418 for each of the 143,403 classes of
noncollinear triples. [local/triple_fake.py](local/triple_fake.py) checks everything in exact integer arithmetic in about
six seconds. Positive definiteness uses integer Cholesky factors with a residual bound. The weights were found by
[local/triple_fit.py](local/triple_fit.py), whose floating-point output is not part of the proof.

**Not covered:** products of three line slacks, and facts about four or more points.

**Larger sizes (floating point only).** The same fit passes all these tests at 77. At 80 it came close within 45 seconds,
with one eigenvalue still at −0.0012. At 85 and 95 it did not converge. None of these three decides anything.

## 7. Consequence for the program

Facts about lines and at most three points at a time are too weak for 75. This does not affect
the certificates of DEPTH.md at depth 1, whose inequality has to hold only on genuinely legal 74-sets. It does say that
such an inequality cannot be *proved* from the listed facts alone. An input that sees many points together is needed, for
example exact statements about whole layers or slabs.

Continued in [SCALE.md](SCALE.md).
