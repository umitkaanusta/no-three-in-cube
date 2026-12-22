# One scale for the fakes and the depth-1 test

22 December 2026. Sections 1 and 2 are hand proofs. **a(7) is still open.** This connects
[LOCAL.md](LOCAL.md), [DEPTH.md](DEPTH.md) and [OBLIQUE.md](OBLIQUE.md).

## 1. Rescaling legal k-sets to size 75

Let 3 ≤ k ≤ 74 and let μ be a probability distribution on legal k-sets. Write (a)_j = a(a−1)…(a−j+1). For a set Q of
j ≤ 3 cells put

    y_Q = Pr(Q ⊂ T)·(75)_j/(k)_j.

These numbers have the marginals of a 75-point set, since Σ_r Pr(Q+r ⊂ T) = (k−j)Pr(Q ⊂ T), summed over r outside Q. They vanish on collinear triples.

**Theorem 1.** The second moments of the other points given x_p = 1 are positive semidefinite for y, at every p of positive
probability, if and only if, conditional on p ∈ T and with X the indicator of T∖p,

    73·E[XXᵀ] − (75−k)·diag(E[X]) ⪰ 0.                              (k)

*Proof.* Given p, points are rescaled by t = 74/(k−1) and pairs by tu with u = 73/(k−2). The matrix is
tu·E[XXᵀ] + t(1−u)·diag(E[X]). Multiply by (k−2)/t and use u − 1 = (75−k)/(k−2). ∎

* **k = 3.** Legal 3-sets are noncollinear triples, so this is the condition given x_p = 1 for the fakes of LOCAL.md, Section 6.
* **k = 74.** This is condition (*) of DEPTH.md at depth 1.

**Theorem 2.** If some μ satisfies (k) with k ≥ 4, then some μ' on legal (k−1)-sets satisfies (k−1).

*Proof.* Delete a uniformly random point. Then Pr(Q ⊂ T') = Pr(Q ⊂ T)·(k−1)_j/(k)_j, so y is unchanged. ∎

## 2. The threshold

Let K be the largest k for which (k) can be satisfied. LOCAL.md, Theorem 7, gives K ≥ 3.

**Corollary 3.** If K < 74 then a(7) = 74.

*Proof.* No distribution satisfies (*) at depth 1, so DEPTH.md, Theorem 1, supplies a certificate. ∎

The converse is not known, because exactness is proved only at depth 72. K says how many points a fact must
see at once. If K ≥ k, no argument using only the depth-1 condition and legality of k-point subsets can exclude 75.
Only the condition given x_p = 1 enters here. The fake of LOCAL.md also passes the tests given x_p = 0 and the line products.

## 3. Which layers to look at

OBLIQUE.md, Theorem 3, puts every non-queen collinear triple, along some axis, in one of six sets of three layers:

    {−3,0,3}  {−2,0,2}  {−3,−1,1}  {−1,1,3}  {−3,−1,3}  {−3,1,3}.

None is consecutive. A triple with step (3,3,2) is in no three consecutive layers along any axis, so
relaxations built on consecutive three-layer slabs miss it. The six patterns together see all non-queen triples, and each
involves up to 42 points of a legal set.

**Question.** Is there an inequality in points and pairs, valid for legal sets in one of these patterns, that the fake of LOCAL.md
violates? If its restriction to every pattern is a mixture of legal sets, slabs of this size are too weak as well.
Start with {−3,0,3}. If an inequality is found, the first test of a combined method is excluding 41 points at side five.

## 4. A control: empty lines

A 75 has 78 + e pairs on axis lines, where e counts empty axis lines (CHAINS.md, Section 1). For a fake that vanishes on collinear
triples the probability that a line is empty is 1 − E[t] + E[C(t,2)], with t the number of points on it. This could have been negative.
It is not: in the fake it is at least 0.151 on every line, at least 0.105 given an occupied cell
off the line and at least 0.141 given an empty cell. The expected e is about 27.8. So this count does not break the fake.

    build/a7/research/venv/bin/python a7/research/local/empty_lines.py
