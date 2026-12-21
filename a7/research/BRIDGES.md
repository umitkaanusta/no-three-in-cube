# Bridges between size, symmetry, exchange and violations

22 December 2026. The interval is unchanged: **74 ≤ a(7) ≤ 80**. No contradiction for 75 was found.

**The main insight.** Two legal sets close to each other have a union with few collinear triples. An image gS of a set is
such a neighbour, so near-symmetry, small exchanges and few violations are instances of one inequality
(Theorem 1). When g is an involution one can do more and *symmetrise* S (Theorems 2 and 3). This gives by hand, for every n,
most of what ELEGANT.md needed a computer for.

| Result | Status |
|---|---|
| \|B∖A\| ≥ j, \|A∖B\| = k ⇒ adding j points of B to A creates at most jk collinear triples | proved, sharp |
| b(gp) ≤ ρ(g) whenever p ∈ S and gp ∉ S | proved |
| If no optimum has any symmetry, ρ(g) ≥ 2 for every g ≠ 1, except one threefold configuration | proved, all n |
| The number of legal one-point deletions of an (m+1)-set is 0, 1, 3 or m+1 | proved |
| At n = 5 optimal sets are much closer to symmetric than slightly smaller ones | evidence |
| "Some involution symmetrises every optimum without loss" | true for 85 of 87 asymmetric classes at n = 5, **false** for 2 |
| The fractional 75 violates one explicit inequality in board size and pair counts | exact |

Notation is that of [ELEGANT.md](ELEGANT.md). S is legal, D(g) = {p ∈ S : gp ∉ S}, ρ(g) = |D(g)| = |S∖gS|, δ(S) is the least ρ(g) over
g ≠ 1, b(x) is the number of secants of S through an empty cell x, and M(N) is the least number of collinear triples in an N-set.
An *optimum* is a legal set of size a(n).

## 1. The uncrossing inequality

**Theorem 1 (proved).** Let A and B be legal, k = |A∖B| and J ⊆ B∖A with |J| = j. Then A ∪ J has at most jk collinear triples.

*Proof.* A collinear triple in A ∪ J contains a point of J because A is legal, and a point of A∖B because B is legal. Fix a line
and let it hold i points of A∩B, a of A∖B and c of J. Then i + a ≤ 2 and i + c ≤ 2. If a, c ≥ 1 then i ≤ 1. For i = 1 we
have a = c = 1, one triple and ac = 1. For i = 0 the number of triples is C(a+c,3), which is 0, 1, 1 or 4 for
(a,c) = (1,1), (2,1), (1,2), (2,2), and is at most ac. Each pair in (A∖B) × J lies on one line, so summing gives at most jk. ∎

**Corollary (secants and symmetry).** For g in G, p ∈ S and gp ∉ S we have b(gp) ≤ ρ(g). Hence an asymmetric legal m-set satisfies

    M(m+1) ≤ δ(S),    and more generally    M(m+j) ≤ j·ρ(g) for j ≤ ρ(g).

*Proof.* Take A = S, B = gS, J = {gp}. ∎

**Corollary (distance and supersaturation).** If two legal m-sets differ in k points, then M(m+j) ≤ jk for every j ≤ k.
So fast growth of M forces legal m-sets, including the images of one set, to be far apart.

*Checks.* The bound held for 4,000 random pairs of side-five optima and 5,579 pairs (S, gS) of archived 73s. Equality
occurs in both.

**How far from a contradiction.** Greedy additions to the saved 74 give these upper bounds.

| j | 1 | 2 | 3 | 4 | 6 | 8 | 10 | 12 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| M(74+j) ≤ | 2 | 4 | 7 | 10 | 18 | 26 | 34 | 42 |

Distance k is excluded when M(74+j) > jk for some j ≤ k. Even if these values were exact, that would exclude only k = 1. The exchange searches
already exclude every distance up to 11 from the saved 74. At present no positive lower bound for M(75) is known. The theorem links
the three notions but does not decide any of them.

## 2. Symmetrisation

Let t be an involution in G. Put I = S ∩ tS, which is t-invariant.

**Lemma (proved).** Let p ∈ D(t). The line through p and tp contains at most one point c of I, and then tc = c. The set
I ∪ {p,tp}, with c removed if it exists, is legal and t-invariant.

*Proof.* The line holds p and at most one more point of S. It is mapped to itself by t. If c ∈ I lies on it, so does tc ∈ S,
so tc = c. A collinear triple in I ∪ {p,tp} cannot lie in I ∪ {p} ⊆ S or in I ∪ {tp} ⊆ tS, so it contains p, tp and c. ∎

**Theorem 2 (proved, all n).** Let S be an optimum and t an involution such that no optimum is t-invariant. Then ρ(t) ≥ 2. If moreover
no point c can occur, then ρ(t) ≥ 3. That is the case for the central inversion (a(n) ≥ 5) and, for even n, for every
involution except the reflections in diagonal planes.

*Proof.* ρ(t) = 0 is excluded. The Lemma gives a legal t-invariant set of size a(n) − ρ(t) + 2, or one less if c exists.
For ρ(t) = 1 that is at least a(n). For ρ(t) = 2 without c it is a(n). Both are impossible. The point c is the midpoint of p and tp and is a fixed
grid cell. For even n the listed involutions have no fixed cell. For inversion with n odd, c is the centre, and it cannot lie in I together with
a pair {x, −x}. ∎

**Theorem 3 (proved, all n).** Suppose no optimum has a nontrivial symmetry and let S be an optimum. Then ρ(g) ≥ 2 for every g ≠ 1, except
possibly when g has order 3 and S = U ∪ {p} with U g-invariant.

*Proof.* Involutions are Theorem 2. Let ρ(g) = 1. Then there is one partial ⟨g⟩-orbit O and it meets S in an arc. T = S∖O is g-invariant.
Orbits shorter than the order of g would make some power of g a symmetry of S, so |O| is the order.

*Order 4.* Write O = {p₀,p₁,p₂,p₃}. An arc of 1 or 3 points gives ρ(g²) = 1, against Theorem 2. Let the arc be p₀,p₁.
Rotation shows that T together with any two adjacent points of O is legal. By the Lemma for g², the line p₀p₂ contains at most one point c of T.
Then the line p₁p₃ contains gc and no other point of T. Remove c and gc, if they exist, from T ∪ O. No three points of O are collinear,
because a line through them would be preserved by g², hence contain O and be preserved by g, and g acts on a line with
orbits of size at most 2. So the result is legal, g-invariant and of size at least (a(n) − 2) + 4 − 2 = a(n), a contradiction.

*Order 6.* Here g³ is the inversion. Arcs of 1 or 5 points give ρ(g³) = 1, and arcs of 2 or 4 give ρ(g³) = 2, both against Theorem 2.
An arc of 3 contains pairs at cyclic distance 1 and 2, so T with any such pair is legal. An antipodal pair could only be blocked by the
centre, which is not in T. Triples inside O are not collinear: those with an antipodal pair would put
three orbit points at equal distance from the centre on a line through it, {p₀,p₂,p₄} is equilateral, and {p₀,p₁,p₂} lies in S. So T ∪ O is legal of
size a(n) + 3, a contradiction.

*Order 3.* If the arc has two points, all pairs can be added to T by rotation, and the triangle O is not collinear. So T ∪ O is
legal of size a(n) + 1, a contradiction. ∎

**Consequence for 75 (uses only the earlier exclusion of symmetric 75s).** If a(7) = 75, every 75 has ρ(g) ≥ 2 outside the threefold
exception. Its 75 one-point deletions are pairwise inequivalent. The same count as in ELEGANT.md gives at least 2,573 inequivalent 73s with no new
computation (four threefold axes at 48 each, and 10 more), and 2,714 using the computed fact that at most one axis is exceptional.
If a(7) > 75 the argument still produces, in each excluded case, either a symmetric 75 or a larger symmetric legal set, and the
unconditional statements remain those of ELEGANT.md.

### Going beyond distance one

For D₁ ⊆ D(t), let C(D₁) be the set of points c belonging to p ∈ D₁. Call D₁ *compatible* if I ∪ D₁ ∪ tD₁ minus C(D₁) is legal.

**Proposition 4 (proved).** If every t-invariant legal set has at most s points, every compatible D₁ satisfies

    2|D₁| − |C(D₁)| ≤ s − |S| + ρ(t).

*Proof.* The compatible set has size |S| − ρ(t) + 2|D₁| − |C(D₁)|. ∎

For a 75 with s = 74 the right side is ρ(t) − 1. So in D(t) fewer than about half of the points are compatible, for all 19
involutions at once. **A 75 must resist symmetrisation in every direction.** To get a contradiction one must find one
involution where slightly more than half of D(t) is compatible.

Turán-type bounds do not provide it. By Theorem 1 the obstructions are the secants through tD(t). With
average b̄ over those cells they guarantee only about ρ/(1+b̄) compatible points. One would need b̄ close to 1, and the average of b
over the empty cells of the saved 74 is about 6.1.

## 3. Does large size force near-symmetry?

**Upper bound on δ.** Averaging gives only the trivial δ(S) ≤ (48/47)(|S| − Σ s_O²/|O|) over cube orbits O with s_O points. I found no proof of a better one.

**Side five (evidence).** All 4,898 optima, against legal sets visited by a random walk. The walk samples are correlated and not uniform.

| Size | 34 | 36 | 37 | 38 | 39 | 40 (all) |
|---|---:|---:|---:|---:|---:|---:|
| median δ | 14 | 14 | 13 | 12 | 9 | 4 |
| largest δ seen | 21 | 21 | 21 | 21 | 20 | 15 |

Among the optima, δ = 0 for 722, 2 for 1,008, 3 to 8 for 2,976, 10 for 48 and 14 or 15 for 144. **δ = 1 never occurs.** Theorem 3 does not explain this, because
symmetric optima exist at n = 5. The Lemma does show that such a set would symmetrise to another optimum or a larger set.

**Side seven.** The 120 archived 73s split in two: 75 have δ ≤ 5 and 45 have δ between 19 and 44. So size 73 does not force near-symmetry.
Any theorem of this kind must use optimality itself, or an extra invariant.

**Symmetrisation test (exact for each set).** For an asymmetric S, compute the largest t-invariant legal subset of S ∪ tS and take the best of the 19 involutions.

* n = 5: of 87 asymmetric classes of optima, **85 reach 40 again**. One class with δ = 14 reaches 39 and one with δ = 14 reaches 38.
* n = 7: only 3 classes of 73 were completed. All reach 73, but they have δ = 2, so this carries little weight.

If every 75 could be symmetrised without loss, the exclusion of symmetric 75s would rule out a(7) = 75. The two exceptions show that this
cannot be proved from legality and optimality for all n. A loss of one point is already fatal for the argument, because symmetric 74s exist.

## 4. Exchange geometry

**Theorem 5 (proved).** Let B have m+1 points. The number of legal sets B∖{p} is 0, 1, 3 or m+1.

*Proof.* If B is legal the number is m+1. Otherwise B∖{p} is legal exactly when p lies in every collinear triple of B. Suppose two points u, v do. All triples then
lie on the line uv. A fourth point w′ of B on that line would give the triple {u,w,w′} without v. So B has the single triple {u,v,w}, and the number is 3. ∎

**Corollary (proved).** Join two legal m-sets if they differ by one exchange. Each edge A, A′ determines B = A ∪ A′, which is legal or has exactly one collinear triple.
If m = a(n), each edge therefore lies in a triangle of three deletions of the same B, deg(A) = 2N₁(A), and an edge exists exactly when M(m+1) = 1.

So there is no gradual route from "large degree" to a 75. A clique of four or more 74s inside a common 75-set is already the full K₇₅. One edge
is already equivalent to M(75) ≤ 1, the statement treated in ELEGANT.md. Questions about positive degree restate direction A, which is
the circularity to avoid. The formula deg(A) = 74N₀(A) + 2N₁(A) is correct.

**Degree sum around a 75 (proved).** Let S be a 75 not contained in a legal 76, and let nᵢ be the number of empty cells with b = i. Then

    Σ_p deg(S∖p) = 5550 + 294 n₁ + 8 n₂.

*Proof.* A cell with b = 1 becomes free for 2 deletions and has b = 1 for the other 73. A cell with b = 2 has b = 1 for 4 deletions, since secants through one cell are disjoint.
The deleted point is free. So ΣN₀ = 75 + 2n₁ and ΣN₁ = 73n₁ + 4n₂. ∎

Hence the K₇₅ is an isolated component exactly when n₁ = n₂ = 0. This gives no contradiction, since nothing forces n₁ or n₂ to be positive.

**Side five (exact).** The graph on the 4,898 optima has 12,168 edges, each in exactly one triangle. There are 506 isolated sets, 24 separate triangles and
**four components of 1,080 sets**. A large part of the optimal family is thus connected by single exchanges, unlike the isolated saved 74. Positive degree there does not force any of the structures excluded at n = 7.

## 5. The fractional 75

Where do its moments of degree at most 3 stop being realisable by a distribution on legal configurations? These are statements about the one stored object.

| Cells | Size | Realisable? |
|---|---:|---|
| every set of 4 cells in the cube | 4 | yes, no violation in 132 million cases |
| every 3×3 subgrid of a coordinate plane, up to symmetry | 9 | yes, 760 cases |
| crosses, diagonal pairs, two 2×2×2 cubes, five 4×4 subgrids | 8–16 | yes |
| five square-symmetric 5×5 subgrids | 25 | yes |
| four full rows (earlier result) | 28 | yes |
| central plane without its middle row and column | 36 | yes |
| full coordinate planes x = 0, 1, 2, 3 (earlier result) | 49 | **no** |

The positive entries are numerical linear programs. The smallest failing collection I know is the full plane. I did not test sets between 37 and 48 cells, so it may not be minimal.

**What fails on the plane.** I projected the plane x = 3 onto coarser statistics. For a board let n be its size and q_c the number of its pairs in class c. The tests use n, all q_c and all products n·q_c.

| Pair classes | Number | Realisable? |
|---|---:|---|
| directions; directions with line length; displacements | up to 27 for displacements | yes |
| pairs of rings; pairs of cell types; cell types with same row or column | 10; 55; more | yes |
| all pair positions up to the symmetries of the square | 171 | **no** |

**Proposition 6 (exact).** There are integers y_c, z_c, listed in [plane_cut.txt](bridges/plane_cut.txt), such that every legal 7×7 board satisfies

    const + a·n + Σ_c (y_c + n z_c) q_c ≤ 129012.

The fractional 75 gives at least 142,163 on the plane x = 3, after allowing for its rounding repair. All 101,612,896 boards were scored in exact integers.

This is far smaller than the earlier separators, which use 2,579 coefficients. It has 344. The failure lies in **how the positions of pairs vary with the size of the board**. It is not a readable inequality,
and every coarser grouping I tried lost it. The eight board classes scoring closest to the maximum all have 12 points.

**Distance from a proof.** The cut removes one candidate. Earlier work already shows that much stronger plane constraints leave a gap:
29.11 against 28 at n = 4 for pair moments, and 45 against 40 at n = 5 for triple moments. I did not re-optimise with this cut.

## 6. Ideas that failed

* **Bounding δ above through b.** Theorem 1 bounds b above by ρ, which bounds δ from below. The useful direction would need many lightly blocked cells, and a 75 need not have any.
* **Degree or clique arguments for 74s.** Circular by Theorem 5.
* **Size alone forcing symmetry.** False at size 73.
* **Lossless symmetrisation as a general theorem.** False for two classes at n = 5.
* **A small forbidden pattern inside the fractional 75.** None was found with up to 36 cells.

## 7. The next question

**Can every legal 75 be symmetrised without loss for at least one of the 19 involutions?** A yes rules out a(7) = 75, since symmetric 75s are excluded. To get a(7) ≤ 74 one must
also exclude symmetric legal sets of 76 or more points. Only those without a fixed point matter at size 76, since removing a fixed point gives a symmetric 75. By Proposition 4
it is enough to find a compatible D₁ with 2|D₁| − |C(D₁)| ≥ ρ(t). This is the first reformulation here that uses the symmetry exclusion for sets that are not nearly symmetric.

It could easily be false, because it holds only for 85 of 87 classes at n = 5. The next cheap test is the 45 archived 73s with δ ≥ 19. If most of them reach 73, the idea deserves
real effort. If they typically lose several points, it should be dropped.

## 8. Replay

    python3 a7/research/bridges/symmetry.py
    python3 a7/research/bridges/exchange.py
    build/a7/research/venv/bin/python a7/research/bridges/symmetrise.py 5 0 1
    build/a7/research/venv/bin/python a7/research/bridges/plane_cut.py

The random walk of Section 3 and the realisability scans of Section 5 were run from scratch scripts and are not saved here. Exploratory compute was roughly 10 CPU-minutes.
