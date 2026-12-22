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
| Theorem 9 | **a colouring criterion: one good j-subset in every legal 74 is enough** |
| Theorem 13 | a good subset of guaranteed size from the numbers B_b alone; two-pair cells are the bottleneck |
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

## 8. Weakly blocked cells and colourings

### What line counting gives (hand proof)

T is a legal 74 with B_0 = 0 and e is its number of empty axis lines. Each direction has 25 + e_i full lines with five empty cells each.
A cell with b_T = b is on at most min(b,3) full axis lines, so 3·269 − 2B_1 − B_2 ≥ 375 + 5e, that is

    2B_1 + B_2 ≤ 432 − 5e.                                       (4)

Also Σ_b b·B_b ≥ 606 + 4e. Indeed axis lines give 375 + 5e. At least 306 pairs of T agree modulo 2 (74 = 9·8 + 2), each has an empty midpoint, and
at most 75 + e of them are on axis lines.

This says nothing useful about b = 3, since three axis lines per cell is all that counting forces. So B_3 and B_4 are out of reach this way. The next
criterion makes most weakly blocked cells harmless instead of counting them.

### The colouring criterion

For a legal set P let G_P be the graph on its free cells F(P), joining x and q when P+x+q is legal.

**Theorem 9 (hand proof).** Fix j and s = 74 − j ≥ 2. If every legal 74-set contains a j-subset P for which G_P can be coloured with s colours, then a(7) = 74, and
a certificate at depth j exists.

*Proof.* A legal 75 containing P gives s+1 pairwise adjacent free cells, impossible with s colours. For the certificate, take unit vectors v_1,…,v_s
with inner products −1/(s−1) and let A_P be the Gram matrix of the vectors v_{colour(x)}. Put A_P = 0 for the other j-sets. If P ⊂ T
is one of the chosen sets, the points of T∖P are pairwise adjacent, so they have different colours and their vectors sum to zero. Its score is s·0 − s < 0. ∎

So one good subset in each T is enough. Averages over all subsets, as in Section 7, are not needed.

**Lemma 10 (hand proof).** Assume there is no legal 75. For y ∈ T let C(y) be the cells with b_T = 1 whose pair contains y. Let Y ⊂ T and P = T∖Y. Suppose

* no blocking pair of a cell with b_T = 1 lies inside Y,
* for y ∈ Y and distinct z,z' ∈ C(y), the line zz' contains no point of Y other than y,
* every cell with b_T ≥ 2 has a blocking pair that misses Y.

Then G_P can be coloured with |Y| colours.

*Proof.* The free cells are Y and the cells of C(y), y ∈ Y. Each cell with b_T = 1 is in at most one of these C(y). Give y and C(y) one colour.
The pair of z ∈ C(y) is {y,p} with p ∈ P, so y and z are not adjacent. For z,z' ∈ C(y) the set T−y+z+z' has 75 points, so it has a collinear triple.
T−y+z and T−y+z' are legal, so the triple is z, z', x with x ∈ T−y. By assumption x ∈ P, so z and z' are not adjacent. ∎

So cells blocked once are harmless apart from the first two conditions, however many there are.

**Theorem 11 (hand proof).** If a(7) = 74, every legal 74 has a pair Y as in Lemma 10. So the hypothesis of Theorem 9 holds at depth 72.

*Proof.* Count the pairs {x,y} of T that fail. The first condition excludes at most B_1. For the second, given y with k = |C(y)|, at most min(C(k,2), 73) points x
are excluded, because a line zz' with a second point of T−y would contain a collinear triple of the legal set T−y+z. For integers k ≥ 0 this is at most 73k/13, and
Σ_y |C(y)| = 2B_1. A cell with b_T = 2 excludes 4 pairs, and one with b_T ≥ 3 none. The total is at most

    B_1 + (146/13)B_1 + 4B_2.

By (4), B_2 ≤ 432 − 2B_1, and the resulting bound increases with B_1. As B_1 ≤ 216 it is at most 216·159/13 < 2642. There are 2701 pairs. ∎

### How deep the saved 74 goes (computed)

[depth/colour25.txt](depth/colour25.txt) lists 25 points of W and a colouring of all 106 cells still free with 49 colours. So **every legal set containing these 25 points
has at most 74 points.** It is checked from scratch by [depth/colour.py](depth/colour.py). For comparison, Section 7 reaches depth 52 on W.

    build/a7/research/venv/bin/python a7/research/depth/colour.py check a7/research/depth/colour25.txt

This concerns sets containing those 25 points only. Theorem 9 needs such a subset in **every** legal 74.

### The question this leaves

For larger s, cells with b_T ≥ 2 become free, and each may take the colour of any y ∈ Y that meets one of its pairs once. So a cell with many pairs is
rarely freed, and once freed it has many colours to choose from. The dangerous cells are those with exactly two blocking pairs, which are freed most easily and
have the fewest choices. By (4) they are limited only together with B_1.

**Next lemma wanted.** For s = 3, 4, …: every legal 74 has an s-subset Y whose freed cells with b_T = 2 can be given distinct colours not used by any C(y).

## 9. Cells with two blocking pairs

Assume there is no legal 75, so B_0 = 0. For Q ⊂ T let K(Q) = F(T∖Q), that is, Q and the empty cells all of whose blocking pairs meet Q.

### Two-pair cells need not have distinct colours

**Lemma 12 (hand proof).** Let Q ⊂ Y ⊂ T and P = T∖Y. Suppose no line through two cells of K(Q) contains a point of Y∖Q. Then a legal set
containing P has at most |Q| points in K(Q).

*Proof.* Let D ⊂ K(Q) have |Q|+1 cells. (T∖Q) ∪ D has 75 points, so it contains a collinear triple. If at most one of its cells were in D, the other two would be in T∖Q.
A cell of D∩Q cannot be on such a line because T is legal, and an empty cell of K(Q) cannot because each of its blocking pairs meets Q. So at least two cells of the triple are in D. If the
third is in T∖Q, it is not in Y∖Q by assumption, so it is in P. In all cases P ∪ D is not legal. ∎

So Theorem 9's conclusion a(7) = 74 also follows if every legal 74 has a Y that splits into blocks Q_1, Q_2, … as in Lemma 12 with F(P) = ∪K(Q_i): a legal set
containing P then has at most |P| + Σ|Q_i| = 74 points. Blocks of size one are the colours of Lemma 10.

A cell with b_T = 2 freed by x and y lies in K({x,y}). **So if x and y form one block, every two-pair cell they free is harmless, however many there are.** What costs
something is a two-pair cell whose pairs are hit from two different blocks.

### A guaranteed size

Call {x,y} ⊂ T *bad* if it violates one of the first two conditions of Lemma 10, and let q be the number of bad pairs. As in Theorem 11,
q ≤ B_1 + (146/13)B_1.

**Theorem 13 (hand proof).** T has a subset Y satisfying Lemma 10 with

    |Y| ≥ 74 ∫₀¹ (1−t)^(2q/74) · Π_{b≥2} (1 − (2t−t²)^(b−1))^(2bB_b/74) dt.

*Proof.* Give the points of T independent uniform times in [0,1]. Put y in Y unless

* some x with {x,y} bad is earlier, or
* some cell z with b_T(z) ≥ 2 has y in one blocking pair, and each of its other pairs has an earlier point.

Y has no bad pair. It frees no cell z with b_T(z) ≥ 2: otherwise take the first point of Y in each blocking pair of z, and let y be the last of these. All other
pairs then have an earlier point, so y was not put in Y.

Now let y have time t. Each other point is earlier with probability t, independently. The events "x is not earlier" and "not all other pairs of z have an earlier point" are all
decreasing in the set of earlier points, so by Harris' inequality the probability that all hold is at least the product. The factors are 1−t for each bad pair at y, and 1 − (2t−t²)^(b−1) for
each cell z with y in one of its b disjoint pairs. Sum over y and use the inequality of arithmetic and geometric means for the 74 products. A cell with b pairs occurs for 2b points
and a bad pair for two. ∎

[depth/random_order.py](depth/random_order.py) evaluates the integral from below.

| Numbers of blocking pairs | Integral | So |Y| ≥ |
|---|---:|---:|
| all 269 cells with b = 2 | 2.46 | 3 |
| all with b = 3 | 7.37 | 8 |
| all with b = 4 | 11.73 | 12 |
| all with b = 5 | 15.34 | 16 |
| 40 cells with b = 2, the rest b = 3 | 5.99 | 6 |
| W | 14.99 | 15 |

**Corollary 14 (hand proof except the integral).** Suppose a(7) = 74. If every legal 74 has B_1 = 0 and B_2 ≤ 3, then certificates exist at depth 66.

*Proof.* Integrate only over t ≤ 2/5, where h = 2t−t² ≤ 0.64 < 2/3. There (1−h^(b−1))^b increases with b ≥ 2: with u = h^(b−1),

    b·log(1/(1−u)) − (b+1)·log(1/(1−uh)) = Σ_{k≥1} (u^k/k)·(b − (b+1)h^k) ≥ 0,

as h^k ≤ h < 2/3 ≤ b/(b+1). So the worst case is B_2 = 3 and 266 cells with b = 3, where the truncated integral still exceeds 7.25. Hence |Y| ≥ 8. The conditions of
Lemma 10 pass to subsets of Y, so every legal 74 has a good Y of size exactly 8. Apply Theorem 9. ∎

(For h near 1 the monotonicity fails, so the truncation is needed.)

### Conclusion on two-pair cells

* The lemma asked for at the end of Section 8 holds in its simplest form, with no freed cell having b ≥ 2, for s = 3 whenever B_1 = 0 (truncate as in Corollary 14). In general the size depends on B_1 and B_2.
* Many two-pair cells are the real obstacle to this argument. If all cells had b = 2, it would guarantee only 3 points.
* Counting full axis lines cannot exclude that: with B_1 = 0, inequality (4) allows all 269. So a bound on B_2 must use other lines.
* The guarantee is far from the truth on W, 15 against 49 found by colouring, since Theorem 13 frees no cell with b ≥ 2 at all and does not use blocks of size two.

**Next lemma wanted.** A legal 74 cannot have nearly all its empty cells on at most two secants. The 306 pairs of T that agree modulo 2 have empty midpoints, which already gives
Σ_b b·B_b ≥ 606 + 4e > 2·269. What is missing is that these midpoints cannot pile up on few cells.

## 10. The midpoint lemma, and why it is not enough

For an empty cell z let μ(z) be the number of pairs of T with midpoint z. The pairs at one z are disjoint, so μ(z) ≤ 37.

**Lemma 15 (hand proof).** For distinct empty cells z and z', μ(z) + μ(z') ≤ 55. Hence Σ_{z∈H} μ(z) ≤ (55/2)|H| for every set H of at least two empty cells.

*Proof.* Join two points of T when their midpoint is z or z'. Each of the two kinds of edge is a matching, and no edge is of both kinds. So components are paths or cycles in which the kinds
alternate. Going along two consecutive edges sends p to 2z' − (2z − p) = p + 2(z'−z), a fixed nonzero translation. A cycle would return to its start, impossible.
A path with five vertices would contain p, p + w, p + 2w with w = 2(z'−z), which are collinear. So a component has at most four vertices, and at most 3/4 as many edges as
vertices. This gives 3·74/4 = 55.5. Average over pairs in H for the second claim. ∎

**Corollary 16 (hand proof).** If B_0 = 0, at least three empty cells have b_T ≥ 3. So B_1 + B_2 ≤ 266.

*Proof.* Let H be the set of these cells, a(z) ≤ 3 the number of full axis lines at z and ν(z) ≤ μ(z) the number of pairs with midpoint z not on an axis line. By Section 8,
Σ(a+ν) ≥ 606 + 4e over all empty cells, and a + ν ≤ b_T ≤ 2 outside H. So Σ_H (a+ν−2) ≥ 68. For |H| = 1 the left side is at most 1 + 37, and for |H| = 2 at most 2 + 55. ∎

**All secants (floating point, not verified exactly).** Σ_b b·B_b is a quadratic function of T: each pair counts the other cells on its line. A numerical lower bound for this
function over all 74-subsets, from a diagonal shift making it convex, is about 1165. For W it is 1635. So the average of b_T is at least about 4.3 and not only 2.25.
With b_T ≤ 37 it would give at least 18 cells with b_T ≥ 3.

**Why this stops here.** By Theorem 13 with B_1 = 0, matching the depth 68 of Section 7 needs roughly B_2 ≤ 40. An average cannot give that. For instance
200 cells with b = 2 and 69 cells with b near 11 satisfy every count above, and W itself has cells with b = 13. The missing information is how
the numbers b_T are distributed, and sums over all cells do not see it. I do not see a way to get B_2 ≤ 40 from counting.

**A different use of the criterion.** Sections 8 and 9 assume a(7) = 74. Theorem 9 and Lemma 12 do not need that assumption if the classes are bounded by P alone. A line with
one point of P allows one more point, an empty line two, a full line none. Covering F(P) by such lines gives

    |S| ≤ |P| + Σ (remaining capacities)

for every legal S ⊇ P. For P empty and parallel axis lines this is 98. For the 25 points of Section 8 a cover by colour classes gives 74. The question without any
assumption is how fast the best bound of this kind must fall as points are added, for **every** legal P.

## 11. One full middle layer is not enough

Let P be the m points of T in the middle layer z = 3, and bound the other six layers by line capacities reduced by P: a line with one point of P allows one more point,
a line with two allows none.

* Vertical lines alone give m + m·1 + (49−m)·2 = 98, so no gain. The seven rows of each other layer give m + 84.
* With all lines, the fractional optimum still equals m + 84 for the best sampled P at every m ≤ 11, so it reaches 95 at m = 11 with

      P = 01 05 14 15 20 40 42 52 56 61 66   (cells written yz).

  At m = 12, 13, 14 the largest values met were 95.6, 94.5 and 93.7. These are floating-point linear programs on sampled P, not proved maxima.

So fixing one middle layer and counting lines cannot give a bound below 95 for every P, up to the exact check of that one linear program. The slanted lines through P take effect only from about twelve
points on, and they save about four points at m = 14. Getting from 95 to 74 needs interaction between layers, not one layer against line capacities.

## 12. Cover bounds cannot make the search affordable

Section 10 suggested using the colouring bound to cut off the exact search. This section limits what that can gain.

Let P be legal and F the free cells. A *cover* assigns every free cell to at least one class of these types:

* a colour class: cells pairwise incompatible given P, capacity 1
* part of a line L, capacity 2 − |L ∩ P|
* part of a coordinate plane, capacity (a proved cap for that plane) − |P in the plane|

The cover bound is the sum of the capacities. Let LP(P) be the maximum of Σ x over x in [0,1]^F, subject to these same capacity inequalities for every line, every plane and
every maximal set of pairwise incompatible cells.

**Proposition 17 (hand proof).** Every cover bound is at least LP(P). So if LP(P) ≥ 75 − |P|, no cover by lines, planes and colour classes shows that P is not contained in a legal 75.

*Proof.* Take an optimal x. A colour class lies in a maximal incompatible set, and a part of a line or plane has at most the sum of the whole, since x ≥ 0. So Σ x over each class
is at most its capacity. Every free cell is in some class, hence LP(P) = Σ x ≤ Σ over classes of Σ x ≤ the cover bound. ∎

The same proof covers weighted averages of covers. In Section 8 it says that the number of colours is never below LP(P).

**Ceiling (sampled estimate, floating point).** [cover_ceiling.py](depth/cover_ceiling.py) solves LP(P) at sampled nodes of a7/budget.cpp with M = 12. "Saved" is the share of search time
that disappears if the bound is applied at every node and costs nothing. "Survivors" is the time of nodes with three or more planes fixed that are not cut. It remains even if
the bound is also applied inside every partly built plane, since fewer points only weaken the bound.

| Target | saved | best speedup at nodes | survivors | best speedup with partial planes |
|---|---:|---:|---:|---:|
| 82 (J = 2, 3) | 0.90 | 10× | 0 | not limited by this sample |
| 80 (J = 1, 2, 3) | 0.82 | 5.4× | 0 | not limited by this sample |
| 75 (J = 0, 1) | 0.44 | **1.8×** | 0.14 | **7×** |

* At target 75 none of the 158 nodes with only F and B fixed is cut. The LP is 0 to 6 above what is needed.
* The gain shrinks as the target drops, which is the wrong direction for 75.
* The two seeds at 75, J = 1 give 0.75 and 0.36 saved, so the 1.8× is rough. The real gain would be smaller, because these LPs cost far more than the branch time
  they save (19 to 243 times in an earlier pilot, a7/HANDOFF.md) and a fast colouring is weaker than the LP.
* Controls: no prefix of 20 known 40-sets at n = 5, of 5 known 28-sets at n = 4, or of W is cut.

So the 25-point example of Section 8 is special to subsets chosen inside W. For the prefixes a plane-by-plane search meets, the bound comes too late. A bound that helps at 75 must
already act when two planes are fixed, and must use more than the capacities of lines, planes and incompatible sets.

[SCALE.md](SCALE.md) puts the fakes there and the depth-1 test here on one scale.
