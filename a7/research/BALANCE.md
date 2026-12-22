# A dual theorem for the triple balance test

This continues [TRIPLES.md](TRIPLES.md). The conclusions at side seven
are conditional structural results. No upper bound on a(7) is claimed.

For a family of legal m-sets, put s=m−1. A certificate consists of
vectors u_p(q) with

    s Σ_{p in T} ||Σ_{q in T−p} u_p(q)||² < Σ_{p in T} Σ_{q in T−p} ||u_p(q)||²

for every member T. A certificate excludes the full deletion family
of any (m+1)-set by Theorem 3 there.

## 1. A precise alternative (hand proof)

Exactly one of the following holds for a finite nonempty family.

* A certificate exists, allowing arbitrary finite-dimensional real vectors.
* There is a probability distribution on the family such that at every
  point p of positive inclusion probability, conditional on p being
  present, the indicator vector X of the other points satisfies

      s E[XXᵀ] − diag(E[X]) ⪰ 0.

Indeed form the tuple of matrices with p-block sXXᵀ−diag(X) for p
present and zero block otherwise, for each T. A certificate pairs
each tuple strictly negatively with a tuple of positive semidefinite
Gram matrices. A convex combination in the positive semidefinite cone
makes this impossible. Conversely if the compact convex hull misses
that closed cone, strict separation supplies a functional nonnegative
on the cone (by scaling) and negative on the hull. Testing rank-one
matrices shows that its blocks are positive semidefinite. Factor them
as Gram matrices. Dividing the averaged p-block by Pr(p in T) gives
the asserted conditional form.

**Hand consequences.** Fix p and keep only the d possible companions
of p in the support. Write μ=E[X]. The matrix E[XXᵀ] is positive
definite since all μ_i are positive. Thus at least d distinct members
contain p. No companion can always be present: its column would be
the sum of all columns divided by s, a dependence for s>1.

For any weights a, apply the inequality to a minus the constant
(a·μ)/s. This gives

    s Var(a·X) ≥ Σ μ_i a_i² − (a·μ)²/s.

If a is the indicator of any set meeting X in at most one point,
then λ=a·μ satisfies sλ(1−λ) ≥ λ−λ²/s, hence λ ≤ s/(s+1)
for s>1. This applies to the other cells of every line through p.
Summing singleton bounds yields d ≥ s+1=m. At equality the only
possible X are all d single deletions of the d companions and each
occurs with probability 1/d. Their union with p is legal for m≥4
because every triple survives at least one such deletion.

## 2. Geometry strengthens the support requirement

**Theorem.** Suppose no legal (m+1)-set exists, m≥4, but the second
alternative holds. At each active p put k=d−(m−1). Then

    m−1 ≤ 2k² + binom(k,2).

Fix a supported T containing p. There are k possible companions R
outside T. Each x in R occurs with p in a supported T' obtained by
deleting at most k points of T. Thus its blocking matching on T has
at most k edges, whose endpoints over all x cover at most 2k² points.

For every y in T−p some supported T' containing p omits y. Adding y
to T' is impossible by hypothesis. A blocking pair must use at least
one point of R since T is legal. If it uses just one, y was counted
among the matching endpoints. Otherwise y lies on a line through two
points of R. On such a line with two old T points both are already
counted as matching endpoints. Hence each pair in R adds at most one
previously uncounted point. This proves the bound.

At m=74, k≥6 since k=5 covers at most 60 of 73. Thus if a(7)=74
and the unrestricted test fails, **every active point must have at
least 79 companions and occur in at least 79 supported legal 74s**.
Equivalently a family on which the test fails either witnesses a
legal 75 or has this support requirement. The known orbit of W alone
cannot do it. The 79 counts labelled sets, not symmetry classes.

**Corollary.** Under those same hypotheses at least 119 labelled
74s must be supported. The union has at least 80 points, hence
contains a collinear triple. Summing the three incidence counts gives
at least 3·79, while each supported set contributes at most two.
Thus 2L ≥ 237 for support size L.

## 3. Exact tests at solved sizes

At side three, assign +1 to type 001 and −1 to type 022, zero elsewhere.
Both 16-sets in the census balance pointwise and have positive denominator.

At side five even an arbitrary function of the signed, ordered
displacement q−p fails. Two explicit legal 40s and their images suffice.
For every image and anchor p take the incidence row of the 39 signed
displacements from p. Stack those rows as R. On the 728 nonzero
displacements the matrix

    G = 39 RᵀR − diag(Rᵀ1)

is positive definite. Thus the sum of the desired strict negative
scores cannot be negative, even for vector weights (sum over coordinates).
The checker independently validates both sets by cross products. It
uses floating point only to propose an integer matrix B. It checks
||BGBᵀ−10¹⁰I||_∞ < 10¹⁰ by integer row sums with overflow bounds.
This proves positive definiteness by congruence. No census is needed.

**Position dependence succeeds at five.** The integer table in
balance/position5.txt gives a scalar row per listed anchor, using
25x+5y+z for both row labels and column indices. Unlisted rows vanish.
Use the 48 cube images as separate vector coordinates, applying each
symmetry to both endpoints. Summed scores range from −131920 to −2960
over all 119 classes in the existing census of 4898 legal 40s. This
check relies on that census. It illustrates the strict gain over
displacement weights, not an independent proof of the solved bound.

From the repository root run:

    PY=build/a7/research/venv/bin/python
    $PY -m a7.research.balance.additive
    python3 -m a7.research.balance.position
    $PY -m a7.research.balance.discover

The last command is optional. It uses least eigenvectors against a
distribution tilted toward badly scoring examples and prints rounded
weights. Numeric details may vary. The position checker uses only the
saved integers and the existing small-cube binaries.

## 4. Limitation at seven

Training on the single known 74 orbit cannot establish a universal
inequality. A new route would have to prove cancellation on unknown
74s, or exclude supported families with the conditional variance and
geometric properties above. The support argument alone does neither.

Continued in [DEPTH.md](DEPTH.md), where a deeper version of the test is shown to be exact.
