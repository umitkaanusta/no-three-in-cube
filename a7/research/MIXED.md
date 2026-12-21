# Mixed triples and perfect matchings

This extends §3 of [EXTREMAL.md](EXTREMAL.md) to arbitrary mixed triples.
It concerns exchanges inside S ∪ tS keeping the core I = S ∩ tS intact.
Write D = S ∖ I and k = |D|. No optimality assumption is needed.

## A family of bipartite graphs

Use two copies of D. The left vertex p denotes p and the right vertex
p denotes tp. Every forbidden triple contains both sides. After fixing I,
a triple through I forbids a particular left-right pair. Put that edge
into the graph. This includes diagonal edges.

For each remaining triple choose ONE of its two cross edges. Make the
choices independently, including for reflected triples. Call any resulting
graph B. A set of vertices is legal together with I exactly when it is
independent in **some** B. Indeed a legal set misses some vertex of each
triple, so choose an edge incident to a missing vertex. Conversely, a
whole triple always contains the chosen edge.

The independent choices matter. If p and tp are both kept, a triple
tp,q,r and its reflection can be avoided by keeping q and tr. Moving
both singletons back to the same side may create a triple.

## Exact criterion

There is no legal replacement keeping I with at least |S| points and
strictly higher overlap if and only if **every** B satisfies both

1. |N(X)| ≥ |X| for every subset X of left labels.
2. Equality implies N(X) = X as sets of labels.

Indeed retaining exactly X on the left permits all right labels outside
N(X). This gives k + |X| − |N(X)| points beyond I and completes precisely
the labels X ∖ N(X). Failure of either test produces an improvement.
Conversely any improvement is independent in some B, and filling the
remaining permitted right vertices cannot reduce overlap.

The first test is Hall's condition. For any perfect matching π from
left labels to right labels, draw arcs i → π⁻¹(j) for every edge ij.
A set X is tight exactly when it is closed under these arcs, since
π(X) ⊆ N(X). Test 2 says every closed X must satisfy π(X) = X.
Equivalently each i and π(i) must belong to the same strongly connected
component. Indeed apply closure to the reachable set of each i and
iterate the permutation around its finite cycle. The converse follows
since closed sets are unions of components.

Thus a single bad choice has a short witness. Universally checking the
choices could still be exponential. Counting mixed triples alone gives
no control over these choices.

## A cheaper sufficient test

Draw arcs p → q when doubling p forces q's orbit empty. Include both
directions of every core conflict, loops for forbidden doubles, and
p → r whenever tp,p,r are collinear in the union with r in D distinct
from p. The reflected triple then also forbids tr.

Suppose k ≥ 2 and after deleting any one label on both sides the arcs
admit a perfect matching. If X is a nonempty set of doubled labels,
its out-neighbours must be empty and disjoint from X. If there is a
neighbour, delete one such neighbour and match X, giving at least
|X| + 1 neighbours originally. If there is none, delete any label
other than one chosen x in X to contradict matchability. Hence no
improvement keeping I exists, regardless of how singletons flip.

Run from the repository root with the research environment:

    build/a7/research/venv/bin/python a7/research/extremal/core_test.py

Of 45 archived 73s selected as in structure.py, zero pass the sufficient
test on core conflicts alone. Two pass with directed arcs. Of the 43
undecided, 15 have a mirror point with at most one blocking secant.
These are diagnostics for the chosen involution. A failed test proves
nothing, and a successful test allows improvements that sacrifice I.

## Eliminate the edge choices for a fixed left side

For X ⊆ D retain I ∪ X. On right labels form a graph L_X. Forbid j
by a loop if tj is blocked by two points of I ∪ X. Join j and h
when tj,th are collinear with a point of X. No point of I can create
such an edge since I ∪ tD is legal. Write τ for minimum vertex cover
with loops mandatory.

The best size with left side X is |I| + |X| + k − τ(L_X). In particular
no improvement is possible exactly when for every X either

* τ(L_X) > |X|, or
* τ(L_X) = |X| and X is its unique minimum vertex cover.

Indeed a cover C of size at most |X| gives a replacement of at least
the original size, doubling X ∖ C. The only such cover avoiding any
double is C = X. X need not itself be a cover.

For |X| = 1 this has an elementary interpretation. The blockers of the
one new point in I ∪ tD are disjoint pairs. A pair through I forces
one right deletion, and every other pair gives an independent choice
of one endpoint. This recovers the one-point obstruction except when
the only blocker forces deletion of the same label via a core cell.
