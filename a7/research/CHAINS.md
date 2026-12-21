# Three insertions and a density argument for side seven

## 1. The axis graph of a 75

Join two selected points when they agree in two coordinates. Every
nonempty axis line holds one or two points. Call a degree-three vertex
a branch point. For a legal 75 let e denote the total number of empty
axis lines across the three directions, and n_i the count of degree i.

There are 225 incidences between points and axis lines, and 147−e
nonempty lines. Thus there are 78+e edges, and

    n_3 = 6 + 2e + n_1 + 2n_0.

In particular there are at least six branch points. Follow each edge
out of a branch point, continuing through vertices of degree two until
reaching another branch point, the starting point, or a leaf. A cycle
consisting entirely of degree-two vertices has no entrance and cannot
occur on such a walk.

At most n_1 of the 3n_3 starts terminate at leaves. Pair the others
with their reverses. The number c of resulting chains, including
returns to their starting point, satisfies

    c ≥ (3n_3 − n_1)/2 = 9 + 3e + n_1 + 3n_0.

Their interiors are disjoint, with at most
n_2 = 69 − 2e − 2n_1 − 3n_0 vertices available. For any positive
integer L at least c − floor(n_2/L) chains have length at most L.
In particular the shortest has length at most

    1 + floor((69 − 2e)/(9 + 3e)).

| Empty lines e | Maximum length guaranteed for the shortest chain |
|---|---:|
| 0 | 8 |
| 1 | 6 |
| 2 | 5 |
| 3 | 4 |
| 4–6 | 3 |
| 7–12 | 2 |
| ≥13 | 1 |

For L = 1 this gives at least 5e − 60 + 3n_1 + 6n_0 edges joining
branch points. A return needs at least four edges since an axis triangle
would have three points on a line. Thus for e ≥ 4 the two ends in
the table can always be taken distinct.

An adjacent pair forces six distinct occupied cells. If the pair lies
along x they take the form

    (a,u,v) (a,b,v) (a,u,c)
    (d,u,v) (d,f,v) (d,u,g)

with a ≠ d, b,f ≠ u and c,g ≠ v. The case b = f or c = g gives
an axis rectangle. The coordinates need not be consecutive. With no
adjacent branch points, necessarily 5e + 3n_1 + 6n_0 ≤ 60, and the
branch points have injective projection onto each coordinate plane.

**Control.** W has e = 13 and 37 adjacent pairs. All 120 archived
73s have adjacent pairs, ranging from 24 to 63. This does not prove
adjacency at 75. The formulas above use 75, while the script counts
the actual chains at each size.

## 2. Three prescribed insertions

Let T = {x,y,z} be noncollinear new cells. Delete the forced set F
of occupied cells on the three lines joining pairs of T. On S ∖ F
form the union G of the three blocking matchings, discarding edges
incident to F. The exact insertion cost is |F| + τ(G), where τ is
minimum vertex cover. This exhausts triples with one or two new cells.
G is simple because an edge of two colours lies on a joining line.
Its maximum degree is three.

Let Π be the plane through T. Every component is inside Π or wholly
outside. A blocking line through one vertex in Π stays in Π.

**Lemma.** Outside Π, every odd cycle has length at least seven.

If a colour occurs exactly once, remove that edge. The remaining path
lies in a plane through the other two centres and its first vertex.
The removed edge then places the third centre in that same plane,
impossible off Π. A two-colour cycle has even length. Hence each colour
occurs at least twice on an odd cycle, giving the bound.

The bound is sharp in side seven. Take x = 666, y = 250, z = 342.
The legal cycle 443 220 240 453 564 360 140 has successive edge
colours x,y,x,z,x,y,z. All seven vertices are outside Π.

**Stronger geometric interpretation.** In homogeneous real coordinates
choose the three centres (x,1),(y,1),(z,1) as the first three basis
vectors and any vector outside their span as the fourth. Off Π the
fourth coefficient is nonzero. Divide by it to obtain coordinates
(a,b,c,1). Two points are on a line through x precisely when b,c
agree, and similarly for y,z. Thus the whole off-plane problem is an
axis graph in rational coordinates if the fourth vector is rational.
The same cycle restriction applies to the original axis graph by
observing that a coordinate cannot change just once on a closed walk.

## 3. Numerical controls

On W there are 3,200,046 noncollinear insertion triples. The least
cost is five, attained by eight triples. Removing isolated vertices
and taking the neighbour of any degree-one vertex into the cover
solves all but 50,380 triples without branching. This reduction is
exact because a cover using the leaf can replace it by its neighbour.
For the rest branch on taking a vertex or all its neighbours.
Before leaf reduction, 23,786 triples have an odd cycle inside Π and
102 have one outside Π. The counts may overlap. The full histogram and
odd cycle counts rest on one C++ implementation. A separate Python
check retains only holes with b ≤ 5 (110), then pairs of cost at most
five (161), and directly verifies the same eight minimum triples by
branching on uncovered constraints. Every subset of an insertion has
cost at most that of the insertion.

For the pair identity in BLOCKING.md on W, Σb = 1635, Σ binom(d(p),2)
= 74712, there are 44868 odd-order paths of at least three vertices,
and 5008 pairs whose joining line meets W. Thus the total cost equals

    268 × 1635 − (74712 + 44868)/2 + 5008 = 383398.

The mean is 10.64 against a minimum of four. Even the sum of independent
costs less all possible overlap savings cannot force a pair of cost
one on these data. The mean alone leaves too much slack.

## Reproduction

    python3 -m a7.research.axis_chains
    clang++ -std=c++17 -O3 a7/research/triple_cost.cpp -o /tmp/triple_cost
    /tmp/triple_cost < a7/research/shared/archive7.txt
    python3 -m a7.research.check_triple_cost
