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
| No complete legal Latin square for n = 5, 7 | still computer-assisted (AXIS.md) |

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

Every layer of a complete Latin square is such a permutation, in all three directions. So for n = 5, 7 no complete Latin square can be legal for a modular reason, while for n + 1 prime the hyperbola yz ≡ c
gives layers that are. This does **not** prove that none is legal: a wrapped triple need not be a true one.

## 4. What this suggests for side 7

Neither 7 + 1 nor 7 works as a modulus here. The sides below 7 with good optima have n + 1 prime. This explains a construction, not an upper bound: it gives no reason yet why 75 is impossible.

Replay: `python3 a7/research/axis/multiplicative.py` (about 2 s).
