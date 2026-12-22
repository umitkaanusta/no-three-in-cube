# What equality forces in the layer argument

Use the notation of TRADEOFF.md. These first two results use only the
axis caps. Set N = 75 and let r = 75 − 2α.

## No simultaneous equality

If α ≤ 31 each direction has at least 2r edges. In fact **at least
one has more**. Here is a hand proof.

Suppose all three edge counts equal 2r. Drop direction x and choose
one alternating colour class in each path or cycle of the remaining
graph, independently and uniformly. An isolated vertex is selected
with probability one half too. Delete one endpoint of each x-edge
selected twice. These edges form a matching, so the expected size is
75/2 − 2r/4 = α. Every choice must attain α, regardless of which
endpoint we discard.

There is no isolated vertex after dropping x. If there were one, omit
it and leave its possible x-neighbour unselected by choosing the
colour in the other layer. The vertex could then be added to a maximum
independent set. Applying this in every direction gives minimum degree two.

For any path endpoint p in the dropped-x graph, its neighbour q on
that path has no x-neighbour. Otherwise choose q and its x-neighbour,
while omitting p and its possible x-neighbour. This is consistent:
the two x-neighbours, if in the same x-layer, are adjacent there
because p and q differ in just one other coordinate. Resolve the
double selection by discarding q. Now p can be added, impossible.

Consequently every degree-two vertex has both neighbours of degree
two. For either neighbour, drop the direction of the other incident
edge and apply the endpoint argument. Hence the graph splits into a
cubic part on b = 12r − 150 vertices and disjoint cycles on 75 − b.
On the cubic part the original random cut deletes at most floor(b/4)
vertices. Each odd cycle needs one deletion and has length at least
seven. Therefore

    r ≤ t ≤ floor(b/4) + floor((75−b)/7).

For α = 29,30,31 the pairs (r,b) are (17,54),(15,30),(13,6), and
the upper bounds are 16,13,10 respectively, a contradiction.

Thus e ≥ 25,13,1 respectively. Substituting in TRADEOFF.md gives
at least 65,18,2 adjacent branch pairs respectively. In particular
e = 0 forces α ≥ 32, without a connectedness assumption.

## Keeping the imbalance of the chosen class

Fix a dropped direction with m edges. Label the remaining components
by i, and fix alternating signs σ_p on each. Keep p when σ_p s_i = 1.
Let d_i be the sum of σ on component i, v_i the sum restricted to
vertices with a dropped edge, and w_ij the sum of σ_p σ_q on dropped
edges between i and j. After discarding one point per double selection,
the exact retained size F satisfies

    4F = 150 − m + Q(s)
    Q(s) = Σ (2d_i − v_i) s_i − Σ w_ij s_i s_j.

This follows by expanding the selection indicators (1+σ_p s_i)/2.
Attach a reference sign s_0 to each linear term. Global sign reversal
lets us set s_0 = 1. Write c_ij for the resulting edge coefficients.
Then Q ≤ m − 2r. If m = 2r all coefficients vanish by taking
expectations against one monomial at a time.

If m = 2r + 1 there is a sharper conclusion. Weight uniform random
signs by the nonnegative factor 1 − Q of mean one. The new expectation
of s_i s_j is −c_ij, so each nonzero coefficient is ±1 and forces a
deterministic relative sign. Hence each connected component of the
nonzero coefficients is a clique with signs switchable to all −1.
There can be just one nontrivial clique since each contributes at
least one to max Q. A clique of size h contributes floor(h/2) by
squaring the sum of its signs. Thus h is two or three. Two would
give Q = ±1, impossible since 4F fixes Q modulo four. The only
possibility is a single triangle with all other coefficients zero.

## Checks around the known 74 (computer-assisted)

Run from the root:

    python3 -m a7.research.axis.signs
    python3 -m a7.research.axis.cores
    build/a7/research/venv/bin/python -m a7.research.axis.core_verify

The basic layer bound, optimized cut and optimized F give 31,36,38 on
W. The last reaches the true independence number. On 120 archived 73s
it attains α in 71 cases and misses by 1,2,3 in 36,11,2 respectively.

W contains 60 independent 38-subsets. Each has W as its unique legal
74-point completion. In particular no 75 contains any cube image of
any of them. This is a local statement about W. A new 75 could avoid
all of them.

The first checker enumerates maximum independent sets by branching
on including or excluding a vertex and splitting components. For
each set it removes points already forbidden by secants, then packs
the candidates into cliques of incompatible points. Each such clique
supplies at most one addition. The recursion chooses the last used
clique and its selected point, adding new conflicts as secants form.
For 55 of the 60 sets even ignoring triples entirely outside the core
rules out 75. The other five pass that relaxation. All 60 fail to
reach 74 with an outside point when all triples are enforced.

The second checker counts independent sets by evaluating their
generating polynomial at 2^75 using variable elimination. No coefficient
can carry. This confirms that the 60 distinct checked sets exhaust
the size-38 sets and no larger one exists. It reuses those sets,
then builds a separate cross-product model over cells outside their
28 common points. CP-SAT excludes a 74 or larger containing any of
the 60 and at least one point outside W.
