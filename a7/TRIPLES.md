# Why the triple test still allows 75

A legal set would give consistent values for all products of up to three
cell indicators. We found **fractional values for 75** satisfying the tests
below. This shows a limitation of those tests. It does not construct a set,
change the interval 74–84, or rule out other arguments involving triples.

## Replay

From the repository root, with NumPy and Clang, run

    .venv/bin/python -m a7.triples
    .venv/bin/python -m a7.check_triples

The first command builds the C++ projection helper, generates a candidate,
checks it and saves it locally in `build/a7/triples.npz`. The second command
only reads the saved arrays and checks them. The verifier needs assertions
enabled. Numerical libraries can change the generated candidate. A generation
failure says nothing about feasibility.

The generator uses 1,516 pair orbits and 143,403 noncollinear triple orbits.
It alternates linear projections with corrections for negative eigenvalues,
then adds violated line-product constraints. It uses heuristics to choose
which constraints to project onto. The verifier checks the full families
below, including the short lines.

## What passes

Let X be the vector of 343 binary indicators, k = 75, and p = k/343. Write E
for a linear assignment of moments through degree three. It need not come
from a joint probability distribution. Reduce powers by Xᵢ² = Xᵢ. Our
example has E[1] = 1, E[Xᵢ] = p. Arrays R and T are normalized by p, so

    Rᵢⱼ = E[Xᵢ Xⱼ]/p
    Tᵢ[j,h] = E[Xᵢ Xⱼ Xₕ]/p.

Define the slack of a line L as S(L) = 2 − ∑ᵢ∈L Xᵢ. Use every maximal
grid line containing at least three cells. The following conditions hold.

* The total equals k after multiplying by any monomial of degree at most two
  and applying E. In particular ∑ₕ Tᵢ[j,h] = k Rᵢⱼ. All collinear triples
  of distinct cells have zero mass.
* Any product of up to three factors from Xᵢ, 1 − Xᵢ and S(L) has nonnegative
  assigned expectation. Factors may repeat. This includes products of three
  different line slacks.
* For any such single factor F and affine linear function f, E[F f²] ≥ 0.
  Equivalently the matrices Tᵢ, R − Tᵢ and 2R − ∑ᵢ∈L Tᵢ are positive
  semidefinite. The total identity lets us replace a constant in f by a
  multiple of ∑ Xᵢ. Adding the occupied and empty matrices gives R.
* The [pair parity inequalities](PAIR.md) hold. For every line the indicator
  of emptiness, 1 − ∑ Xᵢ + ∑ᵢ<ⱼ XᵢXⱼ within the line, has nonnegative
  expectation after multiplication by either value of an outside cell.
  For an inside cell this follows from the collinear zeros.

Consequently a contradiction obtained solely by nonnegative combinations
of these tests and the stated identities cannot exclude 75.

## How the arithmetic is checked

The arrays are integer numerators with denominator B = 48 × 10¹⁴. There are
20 cell representatives. The checker reconstructs all slices and checks
permutation symmetry of the three indices, as well as equivariance under
all cube symmetries. Thus there are 143 line representatives to check.

### Removing the rounding error exactly

The stored pair totals are exact. For each unordered pair i,j, let e be
the required change in ∑ₕ Tᵢ[j,h], in numerator units. Choose three more
cells a,b,c so no three among the five are collinear. This is always
possible greedily. With four cells chosen there are at most six lines
to avoid, each containing at most seven cells. Apply these changes to
unordered triples, using the same value for every permutation.

| Triple type | Change per triple |
| --- | ---: |
| i,j and one of a,b,c | e/3 |
| one of i,j and two of a,b,c | −e/6 |
| a,b,c | e/3 |

This adds e to the target pair and zero to every other pair. Superpose
the corrections. Every entry changes by at most one third of the sum
of the absolute unordered errors. The checker takes the ceiling, using
the ordered sum divided by six. One run gave a bound of 616,960/B, about
1.29 × 10⁻¹⁰. The argument proves an exact rational repair exists even
though the saved arrays are the rounded inputs. The repair need not
preserve symmetry because the margin checks apply before the correction
at every image. It can also be averaged over the group.

### Margins

Write b for that ceiling in numerator units. Every free triple is at
least b away from zero and from each of its three pair upper bounds.
All off-diagonal pair entries are below B/2 and p < 1/3. Together these
check all eight Boolean patterns on three distinct cells. A product
with one, two or three line factors involves at most 7, 49 or 343
triple terms. The checker leaves room for their combined error. Identities
on the line itself use the exact collinear zeros. For an empty line the
quadratic sum has at most 21 terms.

To check two more line factors against a matrix H weighted by F, first
form the vector E[F S(L) X]/p. For a second line M, subtract the sum of
its entries on M from 2 E[F S(L)]/p. The seven largest positive entries
bound every such sum. Whenever this bound is insufficient, the checker
enumerates every M.

For a symmetric matrix of side 343 with entry changes at most b, the
spectral norm of the change is at most 343b. A line matrix uses this
bound times its length. The corrected Tᵢ has the known null vector
k eᵢ − 1, and R − Tᵢ has null vector eᵢ. The checker adds a positive
rank-one term along the respective null vector, then subtracts the error
bound times the identity. Positive definiteness suffices because the
added term vanishes on the orthogonal complement. The line matrices
need no rank-one term.

Floating point proposes a Gram factor. The checker rounds it to an integer
matrix, then verifies strict diagonal dominance with positive diagonal
of the residual using integers. The factor's row norms are checked with
arbitrary precision before the fixed-width products. The dot products
are bounded by Cauchy–Schwarz. No numerical eigenvalue tolerance decides
feasibility.

## Pilot beyond the triple test

With SciPy installed, run `python -m a7.rows` after generating the arrays.
Three parallel rows admit at most 29³ patterns. The script enumerates their
legal patterns, then asks for a probability distribution matching all
rounded moments through degree three on the 21 cells. The two reflections
preserving a centered triple reduce this to 4,362 columns and 437 equations.
The 12 tested cases use x = 0…3 and y = 3−d, 3, 3+d for d = 1…3.

All 12 linear programs were numerically feasible in the pilot. This test
uses the rounded data directly. Its results are separate from the exact
certificate above. A common distribution across overlapping triples of
rows would be a stronger requirement.
