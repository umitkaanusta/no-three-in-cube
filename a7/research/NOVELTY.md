# Which of the structural results are new?

Search of 22 December 2026: web searches plus a reading of the closest papers. "Not found" means only that. No expert has been asked, and the working repositories behind the papers were not searched.

| Our result | Closest earlier work | Verdict |
|---|---|---|
| xyz ≡ c (mod n+1) is a legal Latin square at n = 4, 6 ([MULTIPLICATIVE.md](MULTIPLICATIVE.md), Theorem 1) | In the plane, xy ≡ c (mod p) is the classical Hall–Jackson–Sudbery–Wild construction. No three-variable version found | not found, natural extension |
| The 64 at n = 6 contains xyz ≡ 3 (mod 7) and 24 points with xyz ≡ 6 | Kudriashov found the 64 and its layer sizes 12, 10, 10, 10, 10, 12, and leaves the pattern unexplained | description not found |
| Lemma 2: a permutation mod an odd prime has a wrapped collinear triple | Cooper and Solymosi (2004), Theorem 1. The sharp minimum (p−1)/2 follows from Li and from Blokhuis–Mazzocca; Cooper and Hyatt (2025) describe all minimisers | **known**. Ours says every point lies on a triple, by a different short proof |
| Theorem 3: at most p(p−1) points for a wrapped partial Latin square, attained by xy+yz+zx ≡ k | Follows quickly from the previous row, and the example is an elliptic quadric, a standard cap | statement not found, but **an easy consequence of known facts** |
| Corollary 4: ℓ(p) ≥ p(p−1) | Kudriashov's a(p) ≥ p² (Prop. 3.1) is a different statement with a similar proof | not found |
| No legal Latin square of order 5 | none found | not found |
| Hand proof of a(3) ≤ 16 | The value is in Kudriashov's paper by exhaustive computation | value **known**, no hand proof found |
| Numbers of legal layers 4, 18, 56, 272, 1000 | OEIS A179040 | **known** |

## A link worth following

Kudriashov (arXiv 2609.25133, Section 3.3) notes that for n = 2, 3, 4, 6 the optimum has layer sizes 2n, 2n−2, …, 2n−2, 2n along every axis, so a(n) = 2n² − 2n + 4. At n = 5 and 7 these layer sizes are impossible, by computation.
He writes: "We do not have a proof of why."

Our sets built from xyz mod n+1, the 28 at n = 4 and the 64 at n = 6, have exactly these layer sizes. So the formula explains why the pattern *can* occur at n = 4 and 6. It does not yet explain why it cannot at n = 5 and 7.
His computation at n = 5 says more: the two outer layers can never both be full in a set of 40.

## Sources

* J. Cooper, J. Solymosi, Collinear points in permutations, arXiv math/0408396
* L. Li, On the number of collinear triples in permutations, arXiv 0802.0572
* J. Cooper, J. Hyatt, Permutations minimizing the number of collinear triples, arXiv 2501.02331
* A. Pór, D. Wood, No-three-in-line-in-3D, Algorithmica 2007
* A. Kudriashov, Certified computations on no-three-in-line problems, arXiv 2609.25133
* D. Nagy, Z. Nagy, R. Woodroofe, The extensible no-three-in-line problem, arXiv 2209.01447
* OEIS A179040, A399138
