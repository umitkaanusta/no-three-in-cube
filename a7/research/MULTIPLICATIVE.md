# Why sides 4 and 6 have complete legal Latin squares

22 December 2026. **a(7) is still open and no bound changes.** Notation as in [AXIS.md](AXIS.md). Coordinates here run from 1 to n.

For a prime p and c ≠ 0 mod p let H(p,c) be the set of (x,y,z) in {1,…,p−1}³ with xyz ≡ c (mod p). It has side n = p − 1 and n² points, one on every
axis line, since any two coordinates determine the third. So it is a complete Latin square.

| Result | Status |
|---|---|
| H(5,c) is legal for every c | hand proof, checked exactly |
| H(7,c) is legal exactly for c = 2, 3, 4, 5 | hand proof, checked exactly |
| H(7,3) and H(7,4) extend to a legal 64 | exact computation |
| For an odd prime n, every point of a complete Latin square of order n lies on a wrapped collinear triple (mod n) in each coordinate plane through it | hand proof |
| For an odd prime p, the largest partial Latin square of order p with no wrapped collinear triple has exactly p(p−1) points | hand proof, examples checked for p ≤ 13 |
| No complete legal Latin square for n = 5, already from coordinate planes | case proof, 57 branches (Section 7) |
| No complete legal Latin square for n = 7 | still computer-assisted (AXIS.md) |

## 1. Legality

**Theorem 1.** H(5,c) is legal for all c ≠ 0, and H(7,c) is legal for c = 2, 3, 4, 5.

*Proof.* Suppose three points lie on a line with primitive integer direction (u,v,w), at integer parameters t₁ < t₂ < t₃. Coordinates differ by at most p − 2, so
nonzero entries of the direction are nonzero mod p, and the tᵢ are distinct mod p. At most one point lies on an axis line, so at most one entry is zero.

*One zero entry,* say u = 0. Then yz is constant on the line, a quadratic equation in t with three roots mod p. Impossible.

*No zero entry.* Dividing the coordinates by u, v, w mod p, the points have coordinates t+α, t+β, t+γ and

    (t+α)(t+β)(t+γ) − k = (t−t₁)(t−t₂)(t−t₃) mod p,    k = c/(uvw) ≠ 0.          (1)

*The tᵢ are a progression mod p in some order.* Shift and scale t so that they are −1, 0, 1. The right side of (1) is t³ − t. Comparing coefficients, α+β+γ = 0 and
α² + αβ + β² = 1. For p = 5 and p = 7 this conic has exactly six points (−3 is a nonsquare mod 5 and a square mod 7, giving p+1 and p−1). They are
(±1,0), (0,±1), (1,−1), (−1,1). In each, one of α, β, γ is 0, so k = αβγ = 0. Contradiction.

*Otherwise.* Mod 5 every three residues form a progression, so p = 5 is finished. Mod 7 the 14 other triples are the translates of {1,2,4} and {3,5,6}. The integers tᵢ are not equally spaced,
so t₃ − t₁ ≥ 3, and since coordinates differ by at most 5, every entry of the direction is ±1. Hence k = ±c. After a shift the right side of (1) is
t³ − 1 or t³ + 1. The left side splits, so t³ ∓ 1 + k splits, which mod 7 means that it is t³, t³ − 1 or t³ + 1. As k ≠ 0, k is ±1 or ±2.
For c = 3, 4 this is a contradiction.

Let c = 2 or 5, so k = ±2. By t → −t we may take the right side t³ − 1 and the left product t³ + 1. Then {α,β,γ} = {1,2,4}. The tᵢ are 1, 2, 4 mod 7 with
t₃ − t₁ ≤ 5, so up to a multiple of 7 they are 1, 2, 4 or 4, 8, 9. Each coordinate moves in unit steps inside {1,…,6}, so none of t+1, t+2, t+4 may vanish mod 7 for an integer t
between t₁ and t₃. In the first case t = 3 gives 3 + 4 = 7. In the second t runs over six consecutive integers, so only one residue is allowed for all of α, β, γ. Contradiction. ∎

For c = 1 the points (1,1,1), (2,2,2), (4,4,4) are collinear, and reflecting one coordinate handles c = 6.

**Where it stops.** For p ≥ 11 the conic has at least 10 points, so progressions with k ≠ 0 exist mod p. For p = 11 every H(11,c) has collinear triples (84 to 120 of them).

## 2. The optimum at side 6

The maximum 64 contains H(7,3) (up to symmetry). H(7,3) leaves 32 free cells: 24 have xyz ≡ 6 and 8 have xyz ≡ 1. The 64 is

    H(7,3)  +  all 24 free cells with xyz ≡ 6  +  4 of the 8 free cells with xyz ≡ 1.

H(7,2) and H(7,5) also leave 32 free cells, but reach only 52. At side 4, H(5,1) and H(5,4) extend to 28, the maximum, and H(5,2), H(5,3) to 24.
So the optimum at side 6, and some optima at side 4, are built from level sets of xyz mod n+1.

## 3. Odd primes

**Lemma 2.** Let n be an odd prime and π a permutation of the residues mod n. Every point (x,π(x)) lies on a line mod n with two other points of the graph.

*Proof.* If not, the n − 1 slopes (π(y)−π(x))/(y−x), y ≠ x, are distinct and nonzero, so their product is (n−1)! ≡ −1. But numerators and denominators both run over all
nonzero residues, so the product is 1. ∎

That a wrapped triple exists is Theorem 1 of Cooper and Solymosi (arXiv math/0408396), and the least possible number is known to be (p−1)/2. See [NOVELTY.md](NOVELTY.md).

Every layer of a complete Latin square is such a permutation, in all three directions. So for n = 5, 7 no complete Latin square can be legal for a modular reason, while for n + 1 prime the hyperbola yz ≡ c
gives layers that are. This does **not** prove that none is legal: a wrapped triple need not be a true one.

## 4. What this suggests for side 7

Neither 7 + 1 nor 7 works as a modulus here. The sides below 7 with good optima have n + 1 prime. This explains a construction, not an upper bound: it gives no reason yet why 75 is impossible.

## 5. How many entries must be missing if lines wrap

**Theorem 3.** Let p be an odd prime. A partial Latin square of order p with no three points collinear mod p has at most p(p−1) points, and this is attained by

    Q(k) = {(x,y,z) : xy + yz + zx ≡ k (mod p)},    −k a nonresidue.

*Proof of the bound.* A layer with p points would be a full permutation, which Lemma 2 excludes. So each of the p layers misses at least one entry.

*Q(k) has p(p−1) points.* For fixed x the equation is (y+x)(z+x) ≡ k + x². The right side is never 0, because −k is a nonresidue. So y + x takes each nonzero
value once and determines z. Each layer has p − 1 points, with at most one in every row and column. The equation is symmetric, so the same holds in all directions.

*No wrapped triple.* On a line with direction (u,v,w) the equation has degree at most two in t. Three solutions make it an identity, so the whole line lies in Q(k). But on Q(k) none of x+y, y+z, z+x is ever
0, by the factorisation above. Along the line each of them is linear in t without a zero, hence constant. So u+v = v+w = w+u = 0, which gives u = v = w = 0 as p is odd. ∎

**Corollary 4.** ℓ(p) ≥ p(p−1) for every odd prime p. This gives 6, 20, 42 for p = 3, 5, 7. The true values are 8, 23, 47. So with real lines the missing entries drop from 3, 5, 7 to 1, 2, 2.

**Corollary 5.** Let A be a legal partial Latin square with 49 − d points in the 7-cube. In each direction at least 7 − d layers are full, and every point of a full layer lies on a wrapped triple
that is not a true one. This needs at least three triples per layer, so A has at least 9(7 − d) wrapped triples inside coordinate planes. For the largest size possible in a 75, d = 3, that is 36.

## 6. Single layers cannot give the missing 24

The target for a bipartite 75 is that two disjoint legal partial Latin squares miss at least 24 entries together. [AXIS.md](AXIS.md), Theorem 6, already has 75 points that obey every line inside a coordinate plane.
Deleting one point of it leaves two disjoint partial Latin squares with 74 points, missing 24. So conditions inside coordinate planes can never prove more than 24, and a proof of 24 from them would have to be exactly tight.
The slack has to come from lines that leave the coordinate planes. Whether the planes alone allow a bipartite 75 is not decided here.

**Limits.** Theorem 3 is about wrapped lines, and a 75 must contain many wrapped triples (a set in AG(3,7) without any has at most 50 points). So the theorem does not bound a 75. It shows what the boundary of the cube is worth:
at side 7 it saves a single partial Latin square five entries.

**A start at side 5.** Centre the coordinates at 0. Up to the symmetries of the square, only one legal full layer uses the centre cell: (0,0), (1,1), (−1,2), (2,−2), (−2,−1), which has eight images. In a complete legal
Latin square of order 5 every central axis line has one point, so such a layer occurs in all three directions. Section 7 starts from these.

## 7. No complete legal Latin square of order 5

**Theorem 6 (checkable case proof, tree written by a program).** There is no complete Latin square of order 5 whose layers in the three coordinate directions all have no three collinear points.
In particular there is no complete legal one.

*Proof.* Use heights and coordinates 0 to 4 and write the square as a 5×5 table of heights f(x,y). Every row and every column is a legal layer, that is, one of 56 permutations. Let c = f(2,2). The cells with entry c form
a legal layer through the centre. There are eight of those and they are equivalent under the symmetries of the square (Section 6), so we may take them to be 01, 14, 22, 33, 40.
Reversing the heights gives c ∈ {2,3,4}. For each c, [order5_proof.txt](axis/order5_proof.txt) lists the choices row by row and column by column. All 57 branches end at a row or column that no
legal permutation completes. ∎

The proof uses the rows, the columns and one layer of equal heights. **It uses no line that leaves the coordinate planes.** A separate enumeration that fills height layers one at a time also finds no such square.

**What it does not teach.** I had hoped the three layers through the centre would clash through slanted lines, giving a mechanism for side 7. They do not need to. The contradiction is casework inside the coordinate planes,
and by Section 6 the coordinate planes cannot carry a proof for two partial squares missing 23 entries, except possibly an exactly tight one. So this case gives no tool for a 75.

Replay: `python3 a7/research/axis/multiplicative.py` (about 2 s) and
`python3 a7/research/axis/quadric.py` (seconds) and
`python3 a7/research/axis/order5.py` (under a second, prints the proof tree).
