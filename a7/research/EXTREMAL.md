# Extremal symmetrisation of a hypothetical 75

22 December 2026. **No contradiction was obtained.** The interval is unchanged: 74 ≤ a(7) ≤ 80.

The extremal argument is sound and gives strong structure (Sections 1 to 4). It cannot finish the proof on its own.
There is a 40-point set inside the 7-cube that passes every test of the argument, **for all 19 involutions at once** (Section 6).
So a proof along these lines must use something that depends on having 75 points in side seven.

| Result | Status |
|---|---|
| For k ≥ 2, every legal set of at least 75 points has overlap at most 75 − k with each of its 19 mirror images | proved |
| k = 1 happens exactly when some fixed-point-free symmetric legal 76 exists | proved |
| b(tp) ≥ 2 for every unmatched p, with no fixed-point exception | proved |
| Master theorem: exchanges may sacrifice core points as well as unmatched ones | proved |
| When all obstructions use core points, the conflict graph is 2-bicritical | proved |
| Deleting f fixed points raises the best exchange by at most f − 1; no component is an odd cycle through a fixed point | proved |
| Strict expansion is geometrically impossible | **false**, with explicit examples in side seven |
| Averaging over the 19 involutions helps | **false** as a local statement, same examples |

## 1. The extremal choice

"Symmetric" means invariant under at least one of the 19 involutions of the cube group. By the earlier exhaustive result no legal 75 is symmetric.
Suppose legal 75s exist. Choose a legal 75 S and an involution t with |S ∩ tS| as large as possible. Put

    I = S ∩ tS,   D = S∖I,   k = |D| ≥ 1.

I is t-invariant, S = I ⊔ D and tS = I ⊔ tD. The known overlap bound of 12 gives k ≤ 63. A set of cells is *t-fixed* if t fixes each of its cells.

**Theorem 1 (extremality for all sizes ≥ 75).** Let k ≥ 2. Then every legal S′ with |S′| ≥ 75 and every involution u satisfy |S′ ∩ uS′| ≤ 75 − k.
In particular no legal set of 75 or more points is symmetric.

*Proof.* Let I′ = S′ ∩ uS′. If |I′| ≤ 75, take a 75-subset of S′ containing I′. Its overlap is at least |I′|, so |I′| ≤ 75 − k by the choice of S.
If |I′| ≥ 76, then I′ is a symmetric legal set. Removing u-orbits and fixed points leads to a symmetric 75, or, if |I′| is even and has no fixed point, to a symmetric
76. Removing one point of that 76 gives a legal 75 with overlap 74 > 75 − k. Both are impossible. ∎

This settles the parity problem for k ≥ 2.

**Theorem 2 (the case k = 1).** k = 1 if and only if some involution t has a t-invariant legal 76 without t-fixed cells. In that case a(7) ≥ 76.

*Proof.* If such a 76 exists, removing a point gives overlap 74, the largest possible since no 75 is symmetric. Conversely let D = {p}. By the symmetrisation
lemma of BRIDGES.md, I ∪ {p,tp} minus at most one t-fixed point c is legal and t-invariant. If c exists the result is a symmetric 75, which is impossible. So I ∪ {p,tp} is a legal
invariant 76. It has no fixed point, since removing one would give a symmetric 75. ∎

So if a(7) = 75, then k ≥ 2 automatically. **From here on k ≥ 2.**

## 2. The master theorem

Every collinear triple in S ∪ tS that is not inside S or inside tS is called an obstruction. It contains a point of D and a point of tD,
because S = I ∪ D and tS = I ∪ tD are legal.

**Theorem 3 (strict expansion).** Let X ⊆ D be nonempty. Let Z ⊆ D∖X and R ⊆ I be such that

    S′ = (S ∖ (Z ∪ R)) ∪ tX    is legal.

Then |Z| + |R| ≥ |X| + 1, except possibly when Z = ∅, |R| = |X|, and R contains neither a t-fixed cell nor a pair {c, tc}.

*Proof.* Suppose |Z| + |R| ≤ |X|. Then |S′| ≥ 75. The orbits completed by X add 2|X| to the overlap. Removing R costs |R ∪ tR| ≤ 2|R|. So the overlap of S′ is
at least 75 − k + 2|X| − |R ∪ tR|. Theorem 1 gives 2|X| ≤ |R ∪ tR| ≤ 2|R| ≤ 2|X|. Equality everywhere gives |R| = |X|, Z = ∅ and |R ∪ tR| = 2|R|. ∎

No condition |X| ≤ k/2 is needed, X need not be independent, and no padding is needed.
The quantity to bound is an exact transversal number. Let 𝒯(X) be the set of traces on S∖X of the obstructions contained in S ∪ tX.
A valid Z ∪ R exists only if no trace is empty, and then it is precisely a transversal of 𝒯(X). So

    τ(X) ≥ |X| + 1,

apart from the stated exception. That exception produces another extremal pair with the same k, in which tR joins the unmatched points and X leaves them.

**Corollary 4 (mirror blocking, no exception).** b(tp) ≥ 2 for every p ∈ D.

*Proof.* If b(tp) = 0 use Z = R = ∅. If b(tp) = 1, the secant contains a point of D. If that point can be chosen different from p, put it in Z. Otherwise the secant is {p,c} with c ∈ I. Then
tc lies on the same line, so tc = c. Put c in R. It is t-fixed, so the exception does not apply. ∎

The fixed-point exception in the original lemma disappears because losing a fixed point costs 1 while completing p gains 2.

**Corollary 5 (pairs).** Let p, q ∈ D and b(tp) = b(tq) = 2. Suppose no obstruction contains both tp and tq, and that two points y₁, y₂ of S∖{p,q} together meet all four secants. Then y₁ and y₂ are both core points,
neither is t-fixed, and y₂ ≠ ty₁.

**Corollary 6 (independence).** Let H be the hypergraph on D whose edges are the orbit labels of the obstructions. Then α(H) ≤ ⌈k/2⌉ − 1, and H is not 2-colourable.

*Proof.* For independent X the set I ∪ X ∪ tX is legal, symmetric and has 75 − k + 2|X| points. By Theorem 1 this is at most 74. A proper 2-colouring would have a class with at least k/2 vertices. ∎

**Corollary 7 (empty cells on the mirror).** Let x ∉ S be a t-fixed cell. Then b(x) ≥ 2, or its unique secant is {c,tc}, or consists of two t-fixed points.

*Proof.* Inserting x gains 1. If x is free, delete any point of D. If the unique secant contains a point of D, delete it. Both contradict Theorem 1.
Otherwise the secant lies in I. Its image under t also passes through x, so uniqueness makes it t-invariant. ∎

**Small cases.** For the central inversion there are no fixed points in I, because the centre is the midpoint of every pair ±c. So |I| is even, k is odd, and k ≥ 3.
For k = 2 Corollary 4 forces fixed points c_p on the line p,tp and c_q on the line q,tq. The two disjoint secants through tp must meet D in different points.

## 3. Obstructions with core points: a graph with a name

Join p and q in a graph Γ on D if tp, q, c are collinear for some c ∈ I. Applying t gives p, tq, tc, so the relation is symmetric. Call c a *colour* of this conflict.

**Lemma 8 (colour maps).** For c ∈ I, sending p to the point of D on the line through tp and c, if any, defines a partial injection φ_c of D, and φ_{tc} is its inverse.
If c is t-fixed, φ_c is an involution, so its edges form a matching. For other c the pair {c,tc} gives a graph of maximum degree 2.

*Proof.* The line through tp and c contains c ∈ S and so at most one other point of S. Apply t for the inverse. ∎

Say that S is *core-locked* if every obstruction contains a core point and none uses only the orbit of a single p.

**Theorem 9.** If S is core-locked, then |N(X)| ≥ |X| + 1 for every nonempty independent X ⊆ D in Γ. Consequently

1. every vertex has degree at least 2 and every component of Γ is nonbipartite,
2. D has a permutation π without fixed points such that p and tπ(p) are in conflict for all p, with all cycles of length 2 or odd,
3. the same holds after deleting any one vertex.

*Proof.* Take Z = N(X), R = ∅ in Theorem 3. The set S′ is legal, since every obstruction needs an edge between X and a retained orbit. This gives the inequality.
A bipartite component with sides A, B and |A| ≥ |B| would violate it with X = A. For 2 and 3, let A be any set of vertices in Γ (or in Γ − v) and let A₀ be its isolated vertices in the subgraph it induces.
All of A∖A₀ lies in N(A), and N(A₀) is disjoint from A. So |N(A)| ≥ |A∖A₀| + |N(A₀)| ≥ |A|, where deleting v costs at most the surplus 1. Hall's theorem in the bipartite graph of conflicts between D and tD gives π.
An even cycle of length above 2 splits into 2-cycles. ∎

Graphs with |N(X)| > |X| for all nonempty independent X are Pulleyblank's **2-bicritical graphs** (Math. Programming 17, 1979). By the Nemhauser–Trotter theory they are the graphs whose
fractional independent-set problem has the all-½ vector as its only optimum. (Both references are from memory.)

**What this means.** The vector ½(1_S + 1_{tS}) is t-invariant, has total 75 and satisfies every linear inequality valid for legal sets. So symmetrising S is rounding this half-integral point.
In the core-locked case the ordinary relaxation leaves no freedom. Only inequalities valid for *symmetric* legal sets, such as odd-cycle inequalities, can detect the obstruction.
Pulleyblank proved that almost all graphs are 2-bicritical. Expansion alone is therefore a mild condition and one should not expect a contradiction from it without geometry.

**Theorem 10 (sacrificing fixed points).** Let S be core-locked, F ⊆ I a nonempty set of t-fixed points, and Γ_F the graph Γ with conflicts coloured only by F removed. For nonempty X independent in Γ_F,

    |N_{Γ_F}(X)| + |F| ≥ |X| + 1.

In particular no component of Γ is an odd cycle containing an edge whose only colour is one fixed point.

*Proof.* Theorem 3 with Z = N_{Γ_F}(X) and R = F. The exception does not apply because F has fixed points. If a component is a cycle of length 2m+1 with such an edge, colour c, take F = {c}. A path on the
2m+1 vertices contains what remains of the component. Its m+1 alternate vertices X have at most m neighbours, and m + 1 < (m+1) + 1. ∎

**Theorem 11 (many core points are needed).** Let S be core-locked. For nonempty X ⊆ D let C(X) ⊆ I be the set of all colours of conflicts inside X. Then |C(X)| + |N(X)∖X| ≥ |X| + 1. With X = D: **at least k + 1 core points take part in obstructions.**

*Proof.* Take R = C(X) and Z = N(X)∖X. R is closed under t, and so is either empty or contains a fixed cell or a pair {c,tc}. So the exception does not apply. ∎

**With obstructions using three unmatched points.** If tp, q, r are collinear with p, q, r ∈ D distinct, then this forbids completing p while keeping q and r, and, by symmetry, completing both q and r while keeping p. Theorem 3 still applies, with
N(X) replaced by a minimum transversal of the traces. The equivalence with 2-bicritical graphs is lost. In the archived 73s between 19% and 50% of the secants through tD have both points in D, so this case cannot be ignored.

## 4. Arithmetic in side seven

Use centred coordinates −3,…,3.

**Lemma 12 (congruences).** Let ℓ be an integer linear form on Z³ and P₁, P₂, P₃ collinear lattice points with distinct values ℓᵢ. Then P₁ ≡ P₂ in every coordinate modulo |ℓ₂ − ℓ₁| / gcd(ℓ₂ − ℓ₁, ℓ₃ − ℓ₁).

*Proof.* (ℓ₂ − ℓ₁)(P₃ − P₁) = (ℓ₃ − ℓ₁)(P₂ − P₁). Divide by the gcd g. Then (ℓ₂−ℓ₁)/g divides each coordinate of P₂ − P₁, being coprime to (ℓ₃−ℓ₁)/g. ∎

This covers all cases asked for: ℓ = x for the mirror x → −x, ℓ = x − y for the diagonal mirror, and any coordinate that t negates for half-turns and inversion. It does not need the third point to be in the core or on the mirror.

**The coordinate mirror.** Let p = (a,u) and q = (b,v) with a, b ≥ 1 on the same side, and c = (d,w). Then tp = (−a,u) and u ≡ v modulo (a+b)/gcd(a+b, a+d). For d = 0 the moduli stated in the task are correct.

| Depths a, b | d = 0 | other core coordinates d |
|---|---|---|
| 1, 1 | 2 | ±2: 2; ±3: **1** |
| 1, 2 | 3 | −3, −2, 1, 3: 3 |
| 1, 3 | 4 | −3, 1: 2; ±2: 4 |
| 2, 2 | 2 | ±1, ±3: 4 |
| 2, 3 | 5 | −3, ±1, 2: 5 |
| 3, 3 | 2 | ±1: 3; ±2: 6 |

Points on opposite sides with a ≠ b and d = 0 have modulus |a−b|/gcd(a,b), which is 1, 2, 1 for (1,2), (1,3), (2,3). For a = b the line is parallel to the mirror and misses it.

**Consequence.** Rows u, v ∈ {−3,…,3}² that differ by 5 in some coordinate must use values in {−3,−2,2,3} there. On one side, u = v is impossible because the row would contain p, q and c. So a core conflict between depths 2 and 3
needs a coordinate in which the two rows differ by exactly 5. Only 72 of the 2,352 ordered pairs of rows can carry one through a given core plane (32 for d = −3).
Two unmatched points at depths 2 and 3 on the same side, with rows in {−1,0,1}², are never in core conflict.

**Where the arithmetic fails to help.** At depths (1,1) with d = ±3 the modulus is 1 and 576 pairs of rows are available. In-plane conflicts at equal depths need only u ≡ v mod 2, again 576 pairs. Neither residues nor depths
make H bipartite.

**Lemma 13 (parity classes).** In centred coordinates the seven sign changes (inversion, three face half-turns, three coordinate mirrors) satisfy tp ≡ p mod 2. Each obstruction lies in at most two of the eight parity classes.

*Proof.* −a ≡ a mod 2. Successive lattice points on a line alternate between at most two classes. ∎

So for these seven involutions the obstructions split by pairs of classes. This is a decomposition, not a contradiction: triangles exist within one class (Section 6).
The lemma fails for the other twelve involutions. The diagonal mirror changes the class of 168 of the 343 cells.

## 5. Secondary potentials

Two kinds of moves keep k and so are available to a lexicographic choice.

* **Flips.** If C is a union of components of H, replacing C by tC keeps S legal and keeps I. With j components this gives 2^j extremal 75s.
* **Tight exchanges.** These are the exception in Theorem 3.

*Proof for flips.* An obstruction in the new set would use labels from C and from D∖C, which no edge of H does, or lie in tS or S. ∎

**Why this did not lead further.** H was connected in all 43 archived 73s and in all the solved examples I examined, so the only flip was S ↔ tS. By Corollary 4 a tight exchange needs |X| ≥ 2.
In the two stuck classes of Section 6 there is none: S and tS are the only optima in S ∪ tS with that overlap. A secondary potential then has nothing to optimise.

## 6. Where the argument breaks

**Theorem 14 (computer-assisted).** There is a legal 40-set T in the central 5×5×5 of the 7-cube such that for every one of the 19 involutions t, every legal 40-subset of T ∪ tT other than T and tT has strictly smaller overlap with its t-image. T is not symmetric.

*Proof.* The 19 involutions of the 7-cube restrict to those of the central 5-cube, and collinearity is the same. Compare T with the complete list of 4,898 optima at n = 5. Two classes have this property. ∎

One of them, in side-five coordinates 0,…,4:

    000 001 011 013 020 024 032 034 042 043 102 103 113 114 120 130 131 141 144 200
    201 210 214 243 244 302 303 310 312 324 333 334 340 341 412 421 431 433 440 442

So the conclusion of Theorem 3 holds for T, with 40 in place of 75, for all X, Z, R and all 19 involutions at once. Consequences:

* **The answer to the main question is yes.** Side-seven geometry does support an obstruction system with strict expansion for every permissible collection of orbits.
* **Averaging over involutions does not help** as long as only S ∪ tS is used for each t.
* **Larger exchanges with arbitrary cells do not help either, up to a point.** The nearest optimum with a larger best overlap is **14** exchanges away for this class and **11** for the other.

T is optimal in side five, so the obstacle persists even for optimal sets. It is not a global counterexample: symmetric optima exist at n = 5, so T does not maximise overlap among all 40s.

**Fixed involutions with no symmetric optimum.** For one fixed t the whole argument applies to every solved cube in which no optimum is t-invariant. Such cases exist, and nothing contradictory happens there.

| Cube, involution | k | least b(tp) | Secants through tD |
|---|---:|---:|---|
| n = 3, inversion | 4 | 3 | all through the core; Γ = K₄, 2-bicritical |
| n = 3, coordinate mirror | 4 | 3 | 16 core, 8 on the line p,tp |
| n = 3, edge half-turn | 4 | 3 | 20 core, 4 on the line p,tp |
| n = 5, coordinate mirror | 14 | 3 | 272 core, 96 with two points of D, 48 on the line p,tp (8 optima) |

These are true global extremal pairs for that t. Scaling by 3 places the n = 3 examples in {−3,0,3}³ inside the 7-cube. The inversion example is the cleanest: a legal 16-set with an obstruction graph K₄.
In every row Corollary 4 holds with room to spare, since the least b is 3.

**No local count can work.** A disjoint union of triangles is 2-bicritical with all degrees equal to 2. So "b(tp) ≥ 2" is consistent with expansion for every k divisible by 3.

## 7. How strong are the necessary conditions in practice?

**Side five (exact).** Among the 2,217 pairs (class of optima, involution that does not preserve it):

| | improvable inside S ∪ tS | not improvable |
|---|---:|---:|
| some b(tp) ≤ 1 | 1,326 | 0 |
| all b(tp) ≥ 2 | 61 | 830 |

**Almost all of the power is in the one-point lemma.** Once it is satisfied, exchanges of any size succeed in only 7% of cases. Allowing repeated climbs with changing involutions, 117 of the 119 classes are symmetric under an involution or reach such a class. The other two are the stuck ones.

**Archived 73s far from symmetric.** For 43 of the 45 (the run stopped at its time limit before the other two) I took the involution with the largest overlap. (These are not extremal, since symmetric 73s exist.)

* k runs from 19 to 44 and the average of b(tp) from 3.4 to 5.3.
* 28 satisfy b(tp) ≥ 2 everywhere. The other 15 are improvable by Corollary 4.
* α(H)/k lies between 0.33 and 0.43, always below ½. Keeping the whole core, the best symmetrisation loses **4 to 11 points**, most often 5.
* Whether the 27 others of the 28 can be improved with core deletions is unknown (solver limit 5 s). One was proved not improvable.

This largely answers the question at the end of BRIDGES.md. Lossless symmetrisation inside S ∪ tS is common at side five and looks unlikely for generic large sets at side seven, although core deletions could still recover some of the loss.

## 8. Failed conjectures

| Conjecture | Status |
|---|---|
| A mirror point can be blocked just once by a fixed point at the extremum | false, Corollary 4 |
| Γ or H is bipartite or has no odd cycles | false, K₄ at n = 3 |
| Residue classes in side seven prevent strict expansion | false, Section 6 |
| All 19 involutions cannot be blocked together | false for local exchanges, Theorem 14 |
| Every optimum climbs to a symmetric one by exchanges in S ∪ tS | false for 2 of 119 classes at n = 5 |
| Component flips give a useful secondary potential | no evidence, H was always connected |

## 9. The remaining obstruction and the next theorem

Any proof has to separate a 75 in side seven from T, which is optimal in side five and blocked in every direction. The argument has used optimality only through exchanges. It never used how large 75 is.
It must therefore gain one of two things: a non-local move, changing about 11 or more points in the side-five examples, or an inequality that depends on the number 75.

**Next theorem to try.** Let P_t be the convex hull of the t-invariant legal sets. For a legal 75 the point ½(1_S + 1_{tS}) lies outside P_t for all 19 involutions.
*Find one explicit inequality, valid for P_t, that every legal 75 satisfies on average over t.* Such an inequality would be a contradiction if it forced total weight below 75.
Its natural form is an odd-cycle inequality on Γ. The coordinate mirror is the best place to start. There an invariant set is three layers with disjoint projections plus one middle layer, and Lemma 12 controls the odd cycles.
The inequality must fail to exclude T in side five, which gives a quick test of any candidate.

I do not regard this as close. More local symmetrisation should be dropped: Theorem 14 shows it cannot succeed without new input.

## 10. Scripts and checks

    python3 a7/research/extremal/solved.py
    python3 a7/research/extremal/stuck.py
    python3 a7/research/extremal/arithmetic.py
    build/a7/research/venv/bin/python a7/research/extremal/structure.py small
    build/a7/research/venv/bin/python a7/research/extremal/structure.py far PART PARTS

`stuck.py` checks Corollary 4 against all 2,217 pairs at side five. The side-five statements rest on the complete census of 4,898 optima.
Total compute was about 13 CPU-minutes, including a final replay of `solved.py`, `stuck.py` and `arithmetic.py`.

## 11. What the two exceptions have in common, and whether it carries over to side seven

Call a legal set *doubly blocked* if b(x) ≥ 2 for every empty cell x: no point can be added at the cost of deleting only one.
A doubly blocked set satisfies the one-point lemma (Corollary 4) for all 19 involutions at once, because every mirror cell tp with p ∈ D is an empty cell. So the test that does almost all the work in Section 7 never fires.

**Side five** (all 119 classes of optima, best size of a t-invariant legal subset of S ∪ tS over the 19 involutions):

| Class | Symmetric | Asymmetric, reaches 40 | Asymmetric, fails |
|---|---:|---:|---:|
| some b ≤ 1 | 19 | 82 | **0** |
| doubly blocked | 13 | 3 | **2** |

Both exceptions are doubly blocked, and only 5 asymmetric classes are. Double blocking is not sufficient for failure, and that b ≤ 1 always led to success is an observation, not a theorem.

**Side seven.** The saved 74 is doubly blocked, and so are 41 of the 120 archived 73s. Nothing known prevents a 75 from being so; an empty cell of the saved 74 lies on about 6 secants on average.

*The test asked for in BRIDGES.md, Section 7.* Of the 45 archived 73s far from every mirror symmetry (δ ≥ 19), 17 were examined within the time limit. For each involution t the solver decided whether S ∪ tS holds a t-invariant legal set of 73 points,
core deletions allowed. **None was found: 294 of the 323 cases were proved impossible and 29 were undecided.** For 6 of the 17 sets all 19 involutions were proved impossible. Some of these sets have a cell with b = 1, so at side seven
failure does not even need double blocking.

These 73s are not optimal, one solver was used, and the sets are not a random sample. So this does not show that a 75 would fail. It does show that "large and legal" is not enough, and by the criterion set in BRIDGES.md the symmetrisation route is dropped.

    build/a7/research/venv/bin/python a7/research/extremal/doubly_blocked.py 5
    build/a7/research/venv/bin/python a7/research/extremal/doubly_blocked.py 7 PART PARTS
