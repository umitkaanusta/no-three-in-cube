# What can point pairs prove?

The layer search becomes expensive as the layer counts drop. I tried a
different upper bound that uses all 4,429 lines at once. The experiment
gives a concrete obstruction to this approach. It accepts a fractional
88 even though the layer search excludes actual sets of that size. A
parity inequality removes this particular fractional solution. The
strengthened model still admits fractional solutions at 75 and 80.

Run from the repository root with NumPy installed.

    .venv/bin/python -m a7.moments

## Model

Let the 343 indicators of selected cells be X, and fix the desired total
k. A distribution on legal sets of size k would have first moments x and
second moments Y with

* 0 ≤ Yᵢⱼ ≤ min(xᵢ,xⱼ), Yᵢᵢ = xᵢ and Y symmetric,
* ∑ xᵢ = k, ∑ⱼ Yᵢⱼ = k xᵢ and Y − xxᵀ positive semidefinite,
* ∑ⱼ∈L Yᵢⱼ ≤ 2xᵢ and ∑ⱼ∈L (xⱼ − Yᵢⱼ) ≤ 2(1 − xᵢ) for every cell i and line L,
* 1 − ∑ᵢ∈L xᵢ + ∑ᵢ<ⱼ in L Yᵢⱼ ≥ 0.

The two line capacities follow by multiplying the ordinary line constraint
by Xᵢ or 1 − Xᵢ. The last expression is the probability the line is empty,
since the number on the line is 0, 1 or 2.

We only need a feasible fractional example to show the limitations of
these tests. We choose xᵢ = k/343 and write Y = (k/343) R. This is a
choice for constructing a fractional example. Actual sets need not have
uniform marginals under the cube's symmetries.

## An extra inequality

Give disjoint rows weights in {−1, 0, 1}. Let T be the weighted sum of
their occupancies, and U the number of nonzero-weight rows with exactly
one dot. For every odd integer h,

    (T − h)² + U ≥ 1.

If T differs from h the square is at least one. Otherwise T is odd,
which requires a singleton row. On a row with count r, the singleton
indicator equals 2r − r². The entire inequality therefore uses at most
second moments.

For example, take all seven rows of one plane with weight one and h = 13.
A plane with 13 points must have a singleton row. Averaging the inequality
over the fractional 88 constructed here fails on an outer plane.

The script checks all signed row weights in each coordinate plane. It
also assigns one common weight to each plane and counts singletons along
either of its two row directions. It tries all six axis orders. For each
choice of weights, the nearest odd h to the expected total minimizes the
left side in expectation, so a single h suffices. The minimum margin is
negative at the proposed 88, and zero at the two other examples. Zero
includes equality for trivial choices such as all weights zero.

## Exact checks

Matrix generation uses floating point. The script rounds R to a common
denominator of 10¹² and corrects its row sums along an odd cycle. The
checks on the rounded matrix use integers. To verify the covariance, write
J for the all-ones matrix and form T = 343 R − (k−1) J. The constant
vector is an eigenvector of T with eigenvalue 343. On its orthogonal
complement T agrees with the covariance up to a positive scalar. The
script constructs a rational Gram matrix and checks that subtracting
it from T leaves a symmetric strictly diagonally dominant matrix with
positive diagonal. This proves the required positivity. The check uses
arbitrary-precision products for the Gram matrix.

Different numerical libraries may propose different matrices. A failure
to generate a matrix proves nothing about feasibility. The checked
matrices are examples for the stated relaxation. They give no lower
bound on a(7).
