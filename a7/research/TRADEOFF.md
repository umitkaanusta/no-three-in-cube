# How far can a 75 be from two partial Latin squares?

The results in Sections 1–3 are hand proofs. Only the axis-line caps
are needed. Write G for the graph joining points that agree in two
coordinates, N for its order, α for its independence number, t for
the fewest vertex deletions making it bipartite, and A for the number
of edges whose endpoints both have degree three. Each independent
set is a partial Latin square. Write E_i for the edge count in
direction i, and E for the total.

## 1. A cut in each direction

    N − 2α ≤ t ≤ min_i floor(E_i/2).

The left inequality follows by taking the larger colour class after
deletion. For the right, drop direction i. What remains in each layer
is a union of paths, isolated vertices and even cycles, since the two
edge colours alternate. Choose a proper two-colouring of each layer,
then flip each layer independently with probability 1/2. Each dropped
edge has endpoints in different layers, so the expected number of
monochromatic edges is E_i/2. Delete one endpoint of each such edge.

As each direction is a matching, for N = 75 we have t ≤ 18 and
**α ≥ 29**. Also E_i = 26 + e_i with e_i the empty lines in that
direction. Every direction therefore satisfies

    e_i ≥ max(0,124 − 4α).

The equality case t = E_i/2 requires perfect cancellation. Independently
flip the two-coloured components instead of layers. If any two components
have unequal numbers of connecting edges joining like versus unlike
colours, fixing their relative signs favourably beats the expected value.
More generally this saves half the sum of the absolute imbalances on
any disjoint matching of component pairs.

## 2. Odd cycles have a cost in vertices or adjacent branch points

**Theorem.** For every such axis graph, 6t ≤ N + 2A.

Work componentwise. No odd cycle has length below seven. Each varying
coordinate must change at least twice on a closed walk, and a cycle
using just two directions alternates. If a component has no even cycle,
its cycles are vertex-disjoint. Indeed two intersecting distinct cycles
in a subcubic graph must share an edge, and a path leaving and returning
to the first cycle along the second gives three internally disjoint
paths between the same two distinct vertices. Two have the same parity
and form an even cycle. Thus in this case t ≤ N/7.

Otherwise strip leaves and isolated vertices, which does not change t.
The remaining connected core has degrees two and three. Write h for
its number of degree-three vertices. A spanning tree containing all
but one edge of a chosen even cycle can retain that last edge and
remain bipartite. Deleting one endpoint of each edge outside that
unicyclic subgraph costs at most E_core − N_core = h/2. Hence h ≥ 2t.

If h = 0 the result follows. Otherwise suppress all degree-two
vertices. This gives 3h/2 chains, allowing loops and parallel edges.
Let a count chains of length one, and o count odd-length chains
longer than one. Then a ≤ A. Colour all branch vertices alike.
Each odd chain can be repaired with one deletion (for length one
delete an endpoint). Therefore t ≤ a + o. The chains of length at
least two each use one internal vertex and the longer odd ones at
least one more. Thus

    N ≥ h + (3h/2 − a) + o ≥ 5h/2 + t − 2a ≥ 6t − 2A.

In particular a 75 with A = 0 has t ≤ 12, so it contains two disjoint
partial Latin squares covering at least 63 points and one of size at
least 32. If α = 31 then A ≥ 2.

## 3. Counting after removing branch points

Let b count the degree-three vertices. The graph on the other N − b
vertices has E − 3b + A edges. Discarding one endpoint per edge gives

    α ≥ N + 2b − E − A.

For N = 75, using e = Σe_i and the degree counts from CHAINS.md gives

    A ≥ 9 + 3e + 2n_1 + 4n_0 − α.

Consequently the following necessary conditions hold simultaneously.

| α | minimum t | minimum e in each direction | minimum total e | minimum A |
|---|---:|---:|---:|---:|
| 29 | 17 | 8 | 24 | 60 |
| 30 | 15 | 4 | 12 | 15 |
| 31 | 13 | 0 | 0 | 2 |

For α = 29 the last entry uses the stronger 5e − 60 bound from CHAINS.md.
Conversely A = 0 implies α ≥ 32 and e ≤ floor((α − 9)/3).
These restrictions are independent of any census of Latin squares.
They leave the range around α = 38 of the saved 74 wide open.

## 4. Separate computer-assisted upper endpoint

The parameter ℓ(7) in AXIS.md appears to equal 47. The 47-point
witness is explicit in axis/square47.txt. The following completeness
claim rests on one exhaustive program. Every 47-point legal partial
Latin square is equivalent under the 48 cube symmetries to this
witness, whose orbit has size eight. No further point can be added
while keeping the partial Latin property. Its largest legal superset
has size 60. Thus subject to that census, any legal 75 has α ≤ 46.

A 47 has at least five full x layers since the total deficit from
seven per layer is two. Choose five of them. Reflection reduces the
21 choices to 12. Each full layer is a legal permutation board. For
the first use one representative under the eight symmetries of yz
(134 of 1000 boards). Later full layers use the entire catalogue.
When inserting a point exclude the three axis lines and every line
through an earlier point and the new one. The sum of the smaller
available row and column counts per remaining layer bounds capacity,
as does the number of available yz positions in their union.

The 12 masks and numbers of five-board prefixes surviving these
necessary tests are

    31 47 55 59 61 62 79 87 91 93 103 107
     1  6  1  3  0  0  2  7  1  0  14  11

Finish the two other layers by branching on an available row, either
choosing one of its points or leaving it empty. Only mask 59 produces
a result, a single representative. The separate Python checker verifies
the witness, counts its orbit and enumerates its extensions by testing
cross products. Among 30 free cells it finds at most 13 compatible
additions, attained. The pre-existing CP-SAT extension script agrees.
Neither extension check independently verifies completeness of the
47-point census.

    clang++ -O3 -std=c++17 a7/research/axis/near.cpp -o /tmp/near
    /tmp/near > /tmp/all47
    python3 -m a7.research.axis.near_check < /tmp/all47
    grep '^found ' /tmp/all47 | build/a7/research/venv/bin/python a7/research/axis/extend.py 7
