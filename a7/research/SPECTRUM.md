# A ceiling on the spectral estimate, and a small-slack theorem

Use the quadratic form of TIGHT.md. For a putative 75 drop one axis
with m edges and put r = 75 − 2α, D = m − 2r. The retained independent
set has size F with

    4F = 150 − m + Q,   Q = Σ_{i<j} c_ij s_i s_j.

The reference sign 0 encodes the linear terms. The symmetric matrix C
has entries c_ij and zero diagonal. In particular Q ≤ D and Q ≡ D
modulo four for every sign assignment.

## 1. The spectral ceiling (hand proof)

Averaging (D−Q)ssᵀ over uniform signs gives DI−C, a positive
semidefinite matrix. Thus α ≥ ceil((150−m+λ_max(C))/4).

**For every 75 this lower bound is at most 36 in every direction.**
Only the axis-line restrictions are needed.

For component i write l_i for its order, d_i for the alternating sum,
u_i for the number of vertices without a dropped edge, a_i = |c_0i|,
and R_i for the absolute row sum including a_i. Each component lies
in a plane with at most 14 selected points. Its alternating sum has
absolute value 0 or 1, the latter only on an odd path. Thus

    a_i ≤ |d_i| + u_i,     R_i ≤ l_i + |d_i| ≤ 14.

Indeed the linear coefficient is the alternating sum over the entire
component plus that over its unmatched vertices. Other entries in the
row cost at most l_i − u_i. Also a_i ≤ 8 since either sign occurs at
most seven times. The number of paths, including isolated vertices,
is 75 minus the edge count in the other two directions, at most 23.
Likewise Σu_i = 75 − 2m ≤ 23. Consequently

    ΣR_i ≤ 98,   Σ a_i R_i ≤ 98 + 14·23 = 420,
    Σ a_i² ≤ Σ (|d_i| + 9u_i) ≤ 230.

For the last line use a²−1 ≤ 9(a−1) for 1 ≤ a ≤ 8 when |d|=1,
and a² ≤ 8u when d=0.

If an eigenvalue λ ≥ 19 existed, its eigenvector's largest absolute
entry would have to be at index 0. Normalize that entry to 1 and
write M for the largest other absolute entry. At its attaining row,

    19M ≤ a_i + (14−a_i)M ≤ 8 + 6M,

so M ≤ 8/13. Apply the eigenvector equation once more at every
component row and then at the reference row. This gives

    λ² ≤ Σ a_i [a_i + (R_i−a_i)M]
       ≤ (5·230 + 8·420)/13 < 361,

impossible. Since m ≥ 26 the claimed ceiling follows. This bounds
the method, not α itself. For the saved 74 the three spectral bounds
are 32,30,32, whereas the full quadratic optimizations give 36,38,36.

## 2. Few variables at small slack (hand proof)

Let h count variables incident to nonzero coefficients, including
the reference sign if active. For any integer quadratic form of
this type, **h ≤ 3 max Q ≤ 3D**.

Order variables uniformly at random. At each step choose the sign
maximizing the sum of incident terms whose other endpoint has already
been assigned. This gains the absolute value of an integer. At each
active vertex divide the incident coefficients by their largest common
power of two. Say j ≥ 1 of the resulting numbers are odd. The number
of these j neighbours preceding the vertex is uniform on 0,…,j.
With probability at least 1/3 it is odd. In that event the gain is
at least one regardless of all earlier choices. Sum expectations.
Disjoint triangles with all weights −1 attain equality.
Each triangle contributes at most one, attained by a nonconstant
sign assignment, and uses three active variables.

For α = 29 the only possible m are 34,35,36,37. Hence in each
direction at most 0,3,6,9 variables respectively are active. Every
inactive component has exactly zero linear imbalance and exact
cancellation against each other component separately.

## 3. Finite classification (small computer-assisted check)

Up to sign changes, permutation and removing unused variables, the
counts for Q ≤ D and Q ≡ D mod 4 are

| D | forms | largest support |
|---|---:|---:|
| 0 | 1 | 0 |
| 1 | 1 | 3 |
| 2 | 7 | 6 |
| 3 | 34 | 9 |

These are abstract forms. Realizability by a seven-cube is a separate
restriction. Here is the completeness argument for axis/slack.py.

A nonzero coefficient of maximum magnitude w can be switched to +w.
Conditioning its endpoints to agree shows w ≤ D by averaging. Merge
the endpoints. After removing the constant w the remaining quadratic
form has slack D−w, including its congruence. For D ≤ 3 the only
constant case is slack zero. Reverse the merge at every vertex of a
representative, also allowing a previously inactive merged vertex.
Each incident weight c splits as a+b=c with both magnitudes at most w.
Other surviving vertices retain their mutual weights. Any vertex that
vanished in the merge but was active before has just the two incident
weights v,−v, with v positive after switching. Fix the endpoints
opposite, optimize these vanished signs and average the other signs.
Then −w+2Σv ≤ D. This leaves only partitions of integers at most three.
The script tries these splits, checks every sign assignment, and
identifies equivalent forms by a signed bijection.

    python3 -m a7.research.axis.slack
    build/a7/research/venv/bin/python -m a7.research.axis.spectrum

## 4. Open direction

The plane-only 75 in [AXIS.md](AXIS.md) shows why an exclusion must
use lines varying in all three coordinates. For an ordered collinear
triple with middle point r, write ap + bq = (a+b)r with positive
coprime a,b. The primitive lattice step changes at least one coordinate
by at least one, so a+b ≤ 6. Up to reversal the possible pairs are
(1,1), (1,2), (1,3), (1,4), (2,3), (1,5).

For the midpoint case, endpoints in the same parity class always
give a lattice midpoint. A 75 must fit all those midpoints among
268 holes. Coincident midpoints give equal pair sums. The open question
is whether the resulting parallelograms force violations at other
ratios. No exclusion follows from this observation alone.
