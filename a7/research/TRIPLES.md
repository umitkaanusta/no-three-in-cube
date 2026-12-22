# Statistics on triples of points

22 December 2026. Hand proofs throughout, nothing was run. **a(7) is still open.**
This continues [OBLIQUE.md](OBLIQUE.md), Section 8. W is the saved 74. S is a hypothetical
legal 75. "Averaging" means passing from S to its 74-point subsets. Caps at fewer
than 74 points give weaker caps at 74 by averaging, so 74 is the only case needed.

| Result | Consequence |
|---|---|
| Theorem 1 | counting inside blocks of a partition, at any degree, is no stronger than deleting one point |
| Theorem 2 | the same counting as seen from each point needs perfect balance at many points |
| Theorem 3 | a balance principle for triples |
| Theorem 4 | W passes the triple principle, although it fails every Fourier pair version |

## 1. Partitions: raising the degree gains nothing

Partition the cells into k blocks and let x_i be the number of points of T in block i.
Fix r ≥ 2 and put X_r(T) = Σ C(x_i, r). Write m_r(N) for the least value of
X_r at N points, attained when block sizes differ by at most one. Write
75 = kq + s with 1 ≤ s ≤ k, and assume r ≤ q+1.

**Theorem 1.** A cap on X_r over all legal 74s, averaged up to 75, contradicts
X_r(S) ≥ m_r(75) only if s < k and **every** legal 74 has X_r(T) = m_r(74). That is, all its block
sizes differ by at most one.

*Proof.* A contradiction needs X_r(T)·75/(75−r) < m_r(75) for every legal 74 T.
Deleting a point from a block of size q+1 gives m_r(74) = m_r(75) − C(q,r−1). Also

    r·m_r(75) = (k−s)·q·C(q−1,r−1) + s(q+1)·C(q,r−1).

So the excess of X_r(T) over m_r(74) must be strictly below

    C(q,r−1) − r·m_r(75)/75 = (k−s)·q·C(q−1,r−2)/75.

For s = k this is zero, which is impossible. For s < k we have (k−s)q < 75, so the
bound is below C(q−1,r−2). But the least positive excess is C(q−1,r−2),
from replacing two blocks of size q by q−1 and q+1. So the excess is zero. ∎

**It is a deletion argument in disguise.** If every legal 74 has block sizes differing
by at most one and s < k, delete from S a point in a smallest block. The
sizes then differ by two. This proves the same thing with no counting.

**Corollary.** For a nonnegative combination of such statistics over several partitions
and degrees, every legal 74 must be equally distributed for at least one of them.

W is far from this for the natural partitions. Its x-layers have
12, 12, 8, 9, 11, 12, 10 points and its parity classes 6, 8, 9, 9, 9, 10, 10, 13. So no
statistic of any degree up to q+1 on x-layers or on parity classes can work alone.

## 2. Partitions seen from a point

Now let each cell p have its own partition of the other cells into k blocks. For p ∈ T
let X^p(T) count pairs of other points of T in a common block of p's partition, and let
X(T) = Σ_{p∈T} X^p(T). This has degree three. Write 74 = kq + s with 1 ≤ s ≤ k.

**Theorem 2.** An averaged cap on X contradicts X(S) ≥ 75·m_2(74) only if in every legal 74
**at least s(q+1) + 1 of the points** see the other 73 distributed as equally as possible.

*Proof.* The requirement is X(T) < 72·m_2(74). Here m_2(73) = m_2(74) − q and
2m_2(74) = q(74+s−k). So the total excess Σ_p (X^p − m_2(73)) is an integer below

    72·m_2(74) − 74·m_2(73) = 74q − 2m_2(74) = q(k−s).

Each point not in perfect balance contributes at least one. So at most q(k−s) − 1 points are unbalanced.
Subtract from 74 = q(k−s) + s(q+1). ∎

This is weaker than Theorem 1's requirement, since some points may be unbalanced. It is still a
demand for exact balance, and counting alone gives no reason for it.

## 3. A balance principle for triples

Counting only sees sizes. The next version allows cancellation. Give each ordered pair of
distinct cells (p,q) a vector u_p(q) in a Hilbert space and put

    V_p(T) = Σ_{q∈T∖p} u_p(q),   D(T) = Σ_{p∈T} Σ_{q∈T∖p} |u_p(q)|².

**Theorem 3.** Every 75-set contains a 74-subset T with

    Σ_{p∈T} |V_p(T)|² ≥ D(T)/73.

So if some u satisfies the strict reverse inequality on every legal 74, then a(7) = 74.

*Proof.* Write Σ_{p∈S}|V_p(S)|² = D(S) + Y(S) ≥ 0, where Y collects the ordered
triples of distinct points. Over 74-subsets the means of D and Y are (73/75)D(S) and (72/75)Y(S).
Hence the mean of D + Y − D/73 is (72/75)(D(S) + Y(S)) ≥ 0. ∎

In the additive version u_p(q) depends only on q − p. In the simplest case it is a real number f(τ),
where the *type* τ of q − p is the sorted triple of absolute coordinate differences.
There are 83 types. Now V_p sums f over the types of differences seen from p.

## 4. The 74 passes

**Theorem 4.** There is a space of dimension at least six of functions f on types,
supported on types occurring in W, with V_p(W) = 0 for every p ∈ W. For every nonzero such f,
W and all its cube images satisfy the strict inequality required after Theorem 3.

*Proof.* At least 80 types occur in W, as listed below. The equations V_p(W) = 0 are 74 linear conditions
on at least 80 unknowns. For f ≠ 0 supported on occurring types D(W) > 0, so
0 < D(W)/73. Types are invariant under cube symmetries. ∎

*The 80 types.* Write abc for a type with a ≤ b ≤ c. Pairs of W realise:

* c = 6: all 28 except 566 and 666. Differences between layers x = 0 and x = 6 give all of these but 446,
  which comes from 506 and 162.
* c = 5: all 21. Layers x = 0 and x = 5 give all but 005 and 045, which come from 125, 625 and
  from 145, 605.
* c = 4: at least 14 of 15, from layers x = 0 and x = 4. Type 444 was not checked further.
* c = 3: all 10, from layers x = 0 and x = 3.
* c ≤ 2: all 9. Pairs are 003–103 (001), 000–110 (011), 011–122 (111), 035–235 (002), 003–204 (012),
  003–205 (022), 014–205 (112), 024–205 (122), 043–221 (222).

The total is 26 + 21 + 14 + 10 + 9 = 80. ∎

**Why this matters.** OBLIQUE.md, Theorem 11, shows that W defeats every positive definite pair function
of p − q. The obstruction disappears at degree three, already for the
simplest functions. So the triple version is a real enlargement.

**What it does not show.** The f of Theorem 4 is fitted to W. Six free dimensions
come from having more types than points, not from legality. A proof needs one u that
works for every legal 74, including classes nobody has seen.

## 5. Where legality could enter

Theorem 3 is true for all sets, so legality must supply the upper bound on Σ|V_p|².
From a point p of a legal set, the other 73 lie on 73 different lines through p. Thus

* on each line through p at most one term u_p(q) appears in V_p, and
* for the eighteen layer conditions of OBLIQUE.md, a point at p + v excludes one at p − v and at p + 2v.

So V_p is a sum with at most one term from each line through p. The bound needed is

    Σ_p |V_p(T)|² < D(T)/73,

where 73 independent random signs would give about D(T). Legality must therefore force cancellation of a factor 73 beyond
random. One term per line restricts which terms occur, but by itself gives no cancellation.
I do not have an argument that does this.

**The test to do first.** Theorem 3 has a version for every n, with a(n) and a(n) − 1 in place of 74 and 73. For
n = 3 there are 9 types and 16 points, and the optima are known. If no additive u works on them, the simplest
form of the principle already fails in a solved case, and u must depend on position. If one does work, its shape is the first
real hint of what to prove at n = 7.
