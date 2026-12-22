# Oblique lines as sumset conditions

22 December 2026. Hand proofs, except that Section 6 evaluates
statistics on the saved 74 and Theorem 11 uses a small numerical certificate. **a(7) is still open and no
contradiction for 75 follows.** Coordinates are −3,…,3, S is legal, L_h is
the layer at height h along a chosen axis, viewed in Z². Two results are
quoted from elsewhere and marked as such.

## 1. The step law

**Lemma 1.** Write a collinear triple as p, p+av, p+(a+b)v with v
primitive and a,b ≥ 1. Then (a+b)·‖v‖∞ ≤ 6.

*Proof.* The end points differ by (a+b)v, inside a box of width 6. ∎

Here a,b need not be coprime. The 145 directions with three-cell lines are

| ‖v‖∞ | directions | possible (a,b), up to order |
|---|---:|---|
| 1 | 13 | all with a+b ≤ 6 |
| 2 | 36 | (1,1), (1,2) |
| 3 | 96 | (1,1) |

Call the first 13 *queen directions*. The other 132 carry no ratio
beyond 1:2.

**Corollary 2.** Reduced ratios 1:4, 2:3, 1:5 occur only on queen lines
with at least six cells. There are 301 of these: 147 axis lines, 126 planar
diagonals and 28 space diagonals. They carry 1470 + 756 + 136 = 2362 such
triples, of which only **136** vary in all three coordinates.

*Proof.* These ratios need five steps. A seven-cell line has ten such
triples and a six-cell line four. The planar diagonals are 42 of length
seven and 84 of length six, and the space diagonals 4 and 24. ∎

The total agrees with the earlier machine count 988 + 988 + 386.

## 2. All non-queen lines are eighteen planar conditions

**Theorem 3.** S is legal if and only if it has at most two points on every
queen line and, for each of the three axes, its layers satisfy

    L_0  ∩ ½(L_{−3} + L_3) = ∅          L_0 ∩ ½(L_{−2} + L_2) = ∅
    L_{−1} ∩ ½(L_{−3} + L_1) = ∅        L_1 ∩ ½(L_{−1} + L_3) = ∅
    L_{−1} ∩ ⅓(2L_{−3} + L_3) = ∅       L_1 ∩ ⅓(L_{−3} + 2L_3) = ∅.

*Proof.* Each condition forbids collinear triples, so all are necessary.
Conversely take a triple in a non-queen direction v and an axis i with
|v_i| = ‖v‖∞. If this is 3 the heights are −3,0,3. If it is 2 they are three
terms of −3,−1,1,3 or −2,0,2. These give exactly the six conditions. ∎

So the 132 non-queen directions, which look like the complicated part, are
six statements per axis about sums of two planar sets. Heights ±2 occur in just one of the six.

## 3. A sharp sumset bound without three collinear points

**Theorem 4.** Let A,B ⊂ Z^d be finite with no three collinear points in
either, |A| = a ≥ 2 and |B| = b ≥ 2. Then

    |A + B| ≥ ⌈3(a+b)/2⌉ − 3.

*Proof.* Choose a direction and project along it. Order the image
lattice linearly, compatibly with addition. Fibres of A and B have one or
two points. Let r_A, r_B count nonempty fibres and D_A, D_B those of size
two, so a = r_A + D_A and b = r_B + D_B. Fibres of sizes s and t have a sum of
size at least s+t−1. Two nonempty sets of sizes x,y in an ordered group have a sum of size at
least x+y−1. Hence the fibres of A+B with at least 1, 2, 3 points number at least

    r_A + r_B − 1,   max(D_A + r_B, r_A + D_B) − 1,   D_A + D_B − 1

where a term in the maximum needs its D positive, and the third needs both.

If some direction has D_A, D_B > 0, bound the maximum by the average
(a+b)/2. The sum of the three counts is at least 3(a+b)/2 − 3.
Otherwise take the direction of a pair in A. There D_B = 0 and r_B = b, so the
first two counts give a + 2b − 2. The direction of a pair in B gives 2a + b − 2.
The larger is at least 3(a+b)/2 − 2. ∎

Equality holds for A = B = {0,1}². The bound applies to 2A+B as well,
since dilation creates no collinear triple.

**Corollary 5.** For A as above, the midpoints of distinct pairs of A number
|A+A| − a ≥ 2a − 3. No point of A is such a midpoint, so exactly the a
doubles are lost. If A spans three dimensions, Freiman's lemma (quoted)
|A+A| ≥ 4a − 6 improves this to 3a − 6.

**Corollary 6.** In a 75 some parity class has at least ten points. Its
pairs alone have at least **24 distinct midpoints**, all empty cells.

*Proof.* 75 > 8·9. A plane section of a class embeds in a 4×4 board
preserving collinearity, so it holds at most 8 points. Thus the
class spans three dimensions. Use 3·10 − 6. ∎

## 4. Forced crossings

For a pair p,q let g be the gcd of the coordinates of q−p. The segment has
g−1 interior cells, all empty when p,q ∈ S.

**Theorem 7.** A legal 75 has at least 475 incidences between its pairs
and interior cells of their segments. Consequently at least **207 pairs
of its chords cross at an empty cell**.

*Proof.* As g = Σ_{k|g} φ(k), the incidences total Σ_{k≥2} φ(k)P_k, where P_k
counts pairs congruent modulo k. By convexity over 8, 27 and 64 classes,
P_2 ≥ 315, P_3 ≥ 69, P_4 ≥ 11. This gives 315 + 2·69 + 2·11 = 475. If ι(h) counts
the segments through hole h, then C(ι,2) ≥ ι−1, so Σ C(ι(h),2) ≥ 475 − 268. ∎

**Theorem 8.** At least **79** of the crossings are parallelograms c±u, c±w
centred at an empty cell c.

*Proof.* Consider the 315 pairs congruent modulo two. A midpoint on one of the 12 cube edges
comes from two points on that edge, so there are at most 12 of them. If s ≤ 24 points of S lie
on the edges, the 275 other cells contain 200 + s ≤ 224 holes. They receive at least 303
midpoints. Apply C(μ,2) ≥ μ−1 again. ∎

E18 in EXPERIMENTS.md gives more parallelograms, 1305, but
does not make their centres cells. Here the centre is a cell and legality
is what makes it empty.

## 5. Why this does not finish

**One axis can escape every midpoint condition.** Let the layers at negative
heights use only planar cells with y+z even, and those at positive heights only y+z odd.
Then L_{−j} and L_j share no planar parity class, and neither do L_{−3}, L_1 or
L_{−1}, L_3. All four midpoint conditions of Theorem 3 on that axis are vacuous. Theorem 4, applied
class by class, gives nothing there.

**All axes together cannot.** The 315 congruent pairs of Theorem 7 exist in any
75 points, and each blocks its midpoint. So the usable statement
must couple the axes. A sumset bound for one pair of layers is not enough.

**Both kinds of line are needed.**

* AXIS.md, Theorem 6: 75 points can satisfy every line in a coordinate
  plane. A proof needs directions varying in all three coordinates.
* An earlier CP-SAT run found 84 points avoiding ratios 1:1, 1:2 and 1:3
  (project notes, witness not saved). Given that, a proof also needs ratios 1:4, 2:3 or 1:5. By
  Corollary 2 these live on the 301 long queen lines, almost entirely inside
  coordinate planes.

So oblique lines by themselves are not where a proof can live. Subject
to the second point, the missing step is an interaction: the
sumset conditions of Theorem 3 against the long axis and diagonal lines.

## 6. Counts that average cannot win

An earlier version of this note asked for an upper bound on crossings. The
saved 74, W, answers that for a whole class of arguments.

**Theorem 9 (hereditary test).** Let X(S) be a sum of real weights over the
r-subsets of S. Suppose a cap X ≤ U is proved for all legal sets of some
size N with r ≤ N ≤ 74, and is carried to a 75 by averaging over its
N-subsets. Then the resulting cap at 75 is at least
X(W)·C(75,r)/C(74,r).

*Proof.* Averaging gives X(S) ≤ U·C(75,r)/C(N,r). The N-subsets of W are legal and
their mean is X(W)·C(N,r)/C(74,r), so U is at least that. ∎

| Statistic | r | value on W | cap at 75 is at least | lower bound at 75 |
|---|---:|---:|---:|---:|
| pairs congruent mod 2 | 2 | 319 | 327.7 | 315 |
| pairs congruent mod 3 | 2 | 85 | 87.3 | 69 |
| pairs congruent mod 4 | 2 | 33 | 33.9 | 11 |
| interior incidences Σι | 2 | 623 | 640.1 | 475 |
| chord crossings at a cell | 4 | 1314 | 1388.0 | 207 |
| parallelograms centred at a cell | 4 | 396 | 418.3 | 79 |

So none of the bounds in Section 4 can meet a cap of this kind. The lower bounds
would have to rise past the fourth column first.

## 7. The Fourier version is closed

**Theorem 10.** Assign a unit vector u_p in a Hilbert space to each cell, and write
V_T = Σ_{p∈T} u_p. Every 75-set S has, for each N ≤ 75, an N-subset T with

    |V_T|² ≥ N(75−N)/74.

*Proof.* The mean of |V_T|² over N-subsets is N + N(N−1)(|V_S|²−75)/(75·74).
Use |V_S|² ≥ 0. ∎

This suggests a proof strategy: find u for which every legal N-set is more
balanced than that. For N = 74 the requirement is |V_T| < 1 for every legal 74. Any such u would prove
a(7) = 74. Positive definite functions of p − q are the case
in which ⟨u_p,u_q⟩ depends only on p − q. This is the additive, or Fourier, case.

**Theorem 11 (computer-assisted).** No u with ⟨u_p,u_q⟩ = φ(p − q), φ positive
definite on Z³, works for any N from 2 to 74.

*Proof.* By Bochner's theorem
⟨u_p,u_q⟩ = ∫ e^{iθ·(p−q)} dμ(θ) for a probability measure μ on the torus. Hence the mean of
|V_{gW}|² over the 48 cube symmetries g is ∫ F dμ, where

    F(θ) = (1/48) Σ_g |Σ_{p∈W} e^{iθ·gp}|².

The program below certifies F > 1 on the whole torus. So some image T of W has
|V_T|² > 1. The mean over N-subsets of T is
N + N(N−1)(|V_T|²−74)/(74·73), which exceeds N − N(N−1)/74 = N(75−N)/74.
Thus some legal N-set fails the requirement. ∎

The certificate uses that √F is Lipschitz with constant at most Σ_{p∈W}|p|, and
splits [0,π]³ into cubes until each has √F > 1. It took 2,752,432 cubes in
floating point with a 10⁻⁶ margin. The smallest value seen is about 2.39, near
(0, 0.719, 0.719), so rounding is not an issue.

    build/a7/research/venv/bin/python a7/research/oblique/spectrum_floor.py

**Scope.** This closes positive definite kernels in p − q against caps proved at
74 points or fewer, including every convexity bound on residue classes. It does not cover
kernels that depend on the cells themselves, functions positive definite only on
the cube and not on Z³, lower bounds using legality of the 75
in another way, or caps special to 75 points.

## 8. What remains

Two exits are left, and neither is close to a proof.

1. **Position-dependent kernels in Theorem 10.** One needs unit vectors on the 343 cells for which every legal 74
   has |V_T| < 1. W alone does not visibly rule this out. But
   checking the condition needs control of all legal 74s, and W is the only class known, not
   the only class proved.
2. **Statistics of degree three.** The number of collinear triples is one, and "at least one in every
   75-set" is the problem itself. The question is whether a simpler cubic
   statistic, coupling the eighteen conditions of Theorem 3 with the long
   queen lines, has a provable lower bound at 75 passing Theorem 9.
   Continued in [TRIPLES.md](TRIPLES.md).

Theorem 9 gives a quick test for any proposal: evaluate it on W first.
