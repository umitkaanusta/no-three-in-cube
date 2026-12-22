# One scale for the fakes and the depth-1 test

22 December 2026. Sections 1 and 2 are hand proofs. Section 3 is computer-assisted. **a(7) is still open.** This connects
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

The converse is not known, because exactness is proved only at depths 68 to 72. K says how many points a fact must
see at once. If K ≥ k, no argument using only the depth-1 condition and legality of k-point subsets can exclude 75.
Only the condition given x_p = 1 enters here. The fake of LOCAL.md also passes the tests given x_p = 0 and the line products.

## 3. Which layers to look at

OBLIQUE.md, Theorem 3, puts every non-queen collinear triple, along some axis, in one of six sets of three layers:

    {−3,0,3}  {−2,0,2}  {−3,−1,1}  {−1,1,3}  {−3,−1,3}  {−3,1,3}.

None is consecutive. A triple with step (3,3,2) is in no three consecutive layers along any axis, so
relaxations built on consecutive three-layer slabs miss it. The six patterns together see all non-queen triples, and each
involves up to 42 points of a legal set.

**Theorem 4 (computer-assisted).** There is a triple fake for 75 points with all the properties in LOCAL.md, Theorem 7, whose point and
pair probabilities on each of the six patterns, along every axis, are those of a probability distribution on legal sets.

So no inequality in points and pairs that is valid for legal sets in one of these patterns excludes 75, alone or combined with the others
and with the facts of Theorem 7. In particular a relaxation in which these slabs share point and pair marginals cannot prove a(7) = 74.

*Verification.* The fake is [local/triple75_relaxed.npz](local/triple75_relaxed.npz). It is invariant under the cube group, so one axis suffices, and the patterns
{−3,−1,3} and {−3,1,3}, like {−3,−1,1} and {−1,1,3}, are mirror images. For each of the four remaining patterns a file slab/mix*.npz holds the sets and weights.

| Pattern (cells 0–6) | Legal sets | Pair classes |
|---|---:|---:|
| 036 | 8,099 | 868 |
| 135 | 7,784 | 868 |
| 024 | 11,048 | 1,518 |
| 026 | 10,615 | 1,518 |

[slab/check_mixture.py](slab/check_mixture.py) tests legality of each set by cross products and compares averages over pair classes. The
floating-point residual is absorbed by a change of weights smaller than the smallest adjustable weight, using a
lower bound on the least eigenvalue of an integer Gram matrix. The sets were found by [slab/mixture.py](slab/mixture.py) and chains.cpp, by tuning
a random legal set to the target averages.

    PY=build/a7/research/venv/bin/python
    FAKE=a7/research/local/triple75_relaxed.npz $PY a7/research/local/triple_fake.py
    $PY a7/research/slab/check_mixture.py 036 135 024 026

**About the first fake.** For the fake of LOCAL.md the same question stayed undecided. It was fitted from lines at full capacity: given an occupied
cell, the expected slack of a seven-cell line is as low as 0.027, against 0.196 for the relaxed one. No violated inequality was found for it either.

**Not covered.** Slabs that also share triple probabilities, other sets of three layers (including consecutive ones), and four or more layers.

## 4. A control: empty lines

A 75 has 78 + e pairs on axis lines, where e counts empty axis lines (CHAINS.md, Section 1). For a fake that vanishes on collinear
triples the probability that a line is empty is 1 − E[t] + E[C(t,2)], with t the number of points on it. This could have been negative.
It is not: in the fake of LOCAL.md it is at least 0.151 on every line, at least 0.105 given an occupied cell
off the line and at least 0.141 given an empty cell. The expected e is about 27.8. So this count does not break the fake.

    build/a7/research/venv/bin/python a7/research/local/empty_lines.py
