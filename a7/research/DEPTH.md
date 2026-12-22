# The balance test at every depth, and where it is exact

22 December 2026. Hand proofs. Section 7 has short exact checks of rational constants. **a(7) is still open.**
This continues [BALANCE.md](BALANCE.md). "Legal" means no three collinear
points in the 7-cube, m = 74, and b_T(z) is the number of pairs of T
collinear with the empty cell z. These pairs are disjoint.

| Result | Content |
|---|---|
| Theorem 1 | one test for each depth j = 0,…,72; each implies a(7) = 74 |
| Theorem 2 | the tests get weaker to satisfy as j grows: a certificate at j gives one at j+1 |
| Theorem 3 | a vertex with independent neighbourhood has weight at most 1/27 |
| Theorem 4 | the test at depth 72 is exact: it has a certificate if and only if a(7) = 74 |
| Theorem 5 | **an explicit certificate; the tests are exact at every depth from 68 to 72** |

## 1. The tests

Fix 0 ≤ j ≤ 72 and put s = 74 − j. A *certificate at depth j* gives each legal
j-set P a positive semidefinite matrix A_P on the other cells, such that
every legal 74-set T satisfies

    Σ_{P⊂T, |P|=j} ⟨A_P, s·XXᵀ − diag(X)⟩ < 0,    X = indicator of T∖P.

**Theorem 1.** A certificate at any depth implies a(7) = 74. If there is none, some
probability distribution μ on legal 74-sets has, for every P with
Pr(P ⊂ T) > 0 and conditional on P ⊂ T,

    s·E[XXᵀ] − diag(E[X]) ⪰ 0.                                  (*)

*Proof.* Let S be a legal 75 and P ⊂ S. Sum over the s+1 sets T with P ⊂ T ⊂ S. A
point of S∖P is present s times and a pair s−1 times, so the matrices add up to
s((s−1)J + I) − sI = s(s−1)J ⪰ 0. Summing over P contradicts the certificate.
The alternative is the separation argument of BALANCE.md, Section 1, with blocks
indexed by P. ∎

Depth 1 is the triple principle. Depth 0 is the weighted form of
OBLIQUE.md, Theorem 10. So the two exits left there are the first two steps of one ladder.

**Spectral form.** In the link of P let M be the walk "from a, pick a uniform other
point of X, given a ∈ X". It is self-adjoint for the stationary weights π. Then (*) says exactly

    λ_min(M) ≥ −1/s.

At depth 72 the link is a weighted graph and the condition is λ_min ≥ −1/2. A triangle
attains it. This is the borderline of a vector 3-colouring.

## 2. The tests are nested

**Theorem 2.** If μ satisfies (*) at depth j+1, it satisfies (*) at depth j. Hence a
certificate at depth j gives one at depth j+1.

*Proof.* Work in the link of a j-set P, with walk M, and let M_v be the walk in the link of P+v.
Let v have law π and write ‖·‖_v, ⟨·,·⟩_v for the norm and inner product there. Then

    ‖f‖² = E_v‖f‖_v²,   ⟨f,Mf⟩ = E_v⟨f,M_v f⟩_v,   mean of f over the link of v = (Mf)(v).

With ν = −1/(s−1) ≤ λ_min(M_v), splitting off the mean gives
⟨f,Mf⟩ ≥ ν‖f‖² + (1−ν)‖Mf‖². For an eigenvalue λ this reads (1−ν)λ² − λ + ν ≤ 0,
so λ ≥ ν/(1−ν) = −1/s. ∎

(This is Oppenheim's trickling-down argument, applied to the least eigenvalue.)

## 3. A sharp star inequality

**Theorem 3.** Let a weighted graph have λ_min(M) ≥ −1/2 and stationary weights π
of sum 1. Every vertex has π_x ≤ 1/3. If no edge joins two neighbours of x, then
**π_x ≤ 1/27**.

*Proof.* M fixes constants, so for all f

    ⟨f,Mf⟩ + ½‖f‖² ≥ (3/2)(Σπf)².

The indicator of x gives π_x ≤ 1/3. Now let N be the neighbourhood of x,
p = π_x, q = π(N) and f = t·1_x + u·1_N. As N is independent, ⟨f,Mf⟩ = 2tup.
The determinant of the resulting form in (t,u) gives

    q(1−3p)(1−3q) ≥ p(2−3q)²,   that is   p ≤ q(1−3q)/(4−9q).

Finally 4 − 9q − 27q(1−3q) = (9q−2)² ≥ 0. ∎

In particular a triangle-free graph with λ_min ≥ −1/2 has at least 27 vertices.

## 4. Exactness at depth 72

**Theorem 4.** a(7) = 74 if and only if a certificate at depth 72 exists.

*Proof.* One direction is Theorem 1. Suppose there is no legal 75 and no certificate.
Take μ as in Theorem 1. For a 72-set P the link graph joins a and b with weight μ(P∪{a,b}).
Draw T from μ and a uniform ordered pair (x,y) of distinct points of T. Put P = T∖{x,y}. Given P, the
point x has law π, so

    E[1/π_x] = E[d_P],   d_P = number of vertices of the link graph.      (1)

We bound the two sides. Let B₁ and B₂ count the cells with b_T = 1 and 2.
There are 269 empty cells and none has b_T = 0.

*Upper bound.* A vertex z ∉ T of the link is free for P, so x,y meet all its blocking
pairs. This needs b_T(z) ≤ 2. Among the 2701 pairs of T, 145 work if b_T(z) = 1 and 4 if b_T(z) = 2. So

    E[d_P | T] ≤ 2 + (145B₁ + 4(269−B₁))/2701 < 2.399 + 0.0523·B₁.        (2)

*Lower bound.* For y ∈ T let C(y) be the cells with b_T = 1 whose blocking pair
contains y, and k = |C(y)|. A neighbour a ≠ y of x is free for T−y, so N(x) ⊂ {y} ∪ C(y),
**whatever x is**. Suppose an edge joins two neighbours.

* Edge y–c. Every triple in T+c contains x, y and c. So x is the partner of y in the blocking pair of c.
* Edge c–c'. Every triple in P+x+c+c' contains x, c and c', so x is on the line cc', and that line misses P. If y is on it,
  x is again a partner. If not, x is the only point of T on it.

So for given y at most k + C(k,2) = k(k+1)/2 of the 73 choices of x are bad. For integers k ≥ 0,
min(1, k(k+1)/146) ≤ k/12. As Σ_y |C(y)| = 2B₁, a pair is bad with probability at most
2B₁/(74·12) = B₁/444. Theorem 3 gives 1/π_x ≥ 27 for good pairs and ≥ 3 for bad ones, so

    E[1/π_x] ≥ 27 − 24·E[B₁]/444 > 27 − 0.0541·E[B₁].                     (3)

*Few cells with b = 1.* In each axis direction T has 25 + (number of empty lines) full lines,
each with five empty cells. That is at least 375 incidences. A cell with b_T = 1 is on at most one full
line and any other on at most three. So B₁ + 3(269 − B₁) ≥ 375 and B₁ ≤ 216.

By (1)–(3), 27 − 2.399 < 0.1064·E[B₁] ≤ 22.99, which is false. ∎

## 5. What this gives, and what it does not

* The balance method has no blind spot at depth 72. If a(7) = 74, a proof
  of this form exists. The depth-1 test is not known to have that property.
* Let δ be the least depth with a certificate. Then a(7) = 74 exactly when δ is defined, and then δ ≤ 72.
  Using the census at side five, the analogous depth there is at most 1 (BALANCE.md, Section 3).
* Theorem 4 is an existence statement by separation. Section 7 supersedes it with explicit matrices and reaches depth 68.
  Neither lowers the bound on a(7).

The useful depth is small. At depth 1 there are only 20 matrices up to symmetry, one for each orbit of cells.
So the aim is to push exactness down.

## 6. Depth 71: vertex counting alone fails

(Depth 71 is exact all the same, by the different argument of Section 7.)

Here s = 3, the link consists of triples and the hypothesis is λ_min ≥ −1/3. An earlier version
asked for a bound on π_x assuming only that no four vertices have all four triples supported. **That is too weak.**

**Example.** Take the ten triples of the six-vertex projective plane, uniformly. Every pair is in two triples, so
M = (J−I)/5 and λ_min = −1/5. The triples at a vertex form a pentagon, which has no triangle, so no four vertices
have all four triples. Each π_x is 1/6, against 1/4 for a real 75. The analogue of (2) allows about 21 vertices,
so six cannot be excluded by counting.

**Geometry excludes the example.** Suppose it is the link of a legal 71-set P and there is no legal 75. All pairs are supported, so P+a+b is
always legal, and every four of the six points contain a collinear triple. Take a line L with the most of these
points, at least three. If two of them, d and e, were off L, choose two on L but not on de. These four contain no collinear triple.
So five points are on L. Every legal triple then contains the sixth point, but in the example it is in only half of them. ∎

So legality must enter the inequality and not only the count. [LOCAL.md](LOCAL.md) starts on that from small depth.

## 7. An explicit certificate, exact down to depth 68

Let 2 ≤ s ≤ 73, j = 74 − s and θ > 0. For a legal j-set P let F(P) be the cells z ∉ P with P+z legal. Call x, q in F(P) *adjacent*
if P+x+q is legal. For x ∈ F(P) define a vector on F(P) by

    g_x(x) = sθ,    g_x(q) = −θ if q is adjacent to x,    g_x(q) = 1 otherwise,

and put **A_P = Σ_x g_x g_xᵀ**, which is positive semidefinite.

For a legal 74-set T let B_b be the number of empty cells with b_T = b. For an empty cell z and an s-subset Y of T that meets all
blocking pairs of z, let c be the number of these pairs that Y meets exactly once, and m = s − c. Put

    ω(c) = [s(s − m − mθ)² − (s−m) − mθ²] / (s(s²−1)θ²),

and let κ_b be the mean over all s-subsets Y of ω(c) if Y meets all b pairs, and 0 otherwise.

**Theorem 5.** The score of T under these matrices is a positive multiple of

    B_0 − 1 + Σ_{b≥1} κ_b B_b.

*Proof.* Let P = T∖Y. The score adds s(Σ_{q∈Y} g_x(q))² − Σ_{q∈Y} g_x(q)² over x ∈ F(P). If x ∈ Y, all other points of Y are adjacent to x.
The sum is θ and the term is sθ² − s²θ² − (s−1)θ² = −(s²−1)θ². The s such x give −s(s²−1)θ². If x = z ∉ T, then z is in F(P) exactly when Y
meets all its blocking pairs. A point y ∈ Y is not adjacent to z exactly when y is in a blocking pair whose other point is in P, that is, when Y
meets the pair once. So z has m neighbours in Y, and its term is s(s²−1)θ²·ω(c). For b = 0 we have c = 0 and ω = 1. Average over Y. ∎

**Corollary 6 (hand proof at depth 71).** With s = 3 and θ = 1, ω(c) = ((2c−3)² − 1)/8, which is 1 at c = 0 and c = 3 and 0 at c = 1, 2. A cell
with b = 1 has c = 0 for the 72 sets Y containing its pair. A cell with b = 3 has c = 3 for 8 sets. All others cost nothing. So

    score ∝ B_0 − 1 + (72B_1 + 8B_3)/64824.

If a(7) = 74 then B_0 = 0, and 72·269 = 19368 < 64824. So this is a certificate.

**Corollary 7.** For 68 ≤ j ≤ 72, a certificate at depth j exists if and only if a(7) = 74. It is given by Theorem 5 with

| Depth | s | θ | 269·max κ_b |
|---|---:|---:|---:|
| 72 | 2 | 2 | 0.100 |
| 71 | 3 | 1 | 0.299 |
| 70 | 4 | 1/2 | 0.223 |
| 69 | 5 | 3/8 | 0.399 |
| 68 | 6 | 2/7 | 0.831 |

*Proof.* There are 269 empty cells and none has b = 0, so a last column below 1 makes every score negative. The constants are evaluated in
rational arithmetic by [depth/explicit.py](depth/explicit.py), which also compares Theorem 5 with the matrices on samples from W. ∎

**What limits the depth.** At depth 67 no choice or mixture of θ found numerically brings this bound below 1.458, also after using
B_1 + 3(269−B_1) ≥ 375. The obstacle is the worst case of 269 cells that all have few blocking pairs. Real sets
are far from it. For W, with counts

    b    2  3  4  5  6  7  8  9 11 12 13
    B_b  3 14 43 50 58 50 27 10  8  5  1,

the score is negative down to depth 52 (θ = 11/50).

**Corollary 8 (conditional).** If every legal 74 satisfies Σ_{b≥1} κ_b B_b < 1 for some fixed s and θ, then
a(7) = 74 if and only if a certificate exists at depth 74 − s.

**Reading.** For s ≤ 6 the sign of the score says exactly whether T has a free cell. So at these depths the test only restates the question. New
information can enter only where the terms κ_b B_b matter, that is, at depth 67 or less for this family. The question it leaves is about
74s alone: **how many empty cells of a legal 74 can have only 1, 2, 3 or 4 blocking pairs?** Any upper bound there lowers the exact depth.

[SCALE.md](SCALE.md) puts the fakes there and the depth-1 test here on one scale.
