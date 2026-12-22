# The axis graph, Latin squares and a possible 75

22 December 2026. **No contradiction for 75 was found and the interval is unchanged:** 74 ≤ a(7) ≤ 80
(80 is Yu's reported bound; our own completed bound is 84).

### Subsequent results

The original tables below record the starting bounds. Three follow-up
notes supersede parts of Sections 2, 3 and 9.

* [TRADEOFF.md](TRADEOFF.md) proves α ≥ 29 for a hypothetical 75 and
  6t ≤ N + 2A for any axis graph, where A counts adjacent branch pairs.
  A [47-point witness](axis/square47.txt) and a single exhaustive census
  give ℓ(7) = 47. Its largest legal extension has size 60, so the census
  implies α ≤ 46 for a 75.
* [TIGHT.md](TIGHT.md) sharpens the equality cases and shows that each
  of the 60 maximum partial Latin squares inside W uniquely determines W
  among legal sets of size 74.
* [SPECTRUM.md](SPECTRUM.md) proves a ceiling on the spectral method,
  bounds the number of active variables and classifies the quadratic
  forms through slack three. The value of a(7) remains open.

The axis graph of S joins two points of S that agree in two coordinates. Here S is legal (no three collinear), N = |S|,
e is the number of empty axis lines over all three directions, κ the number of components of the graph, and a branch point is a
point of degree 3. W is the saved 74.

## 1. Main results

| Result | Status |
|---|---|
| The axis graph is bipartite exactly when S is a disjoint union of two partial Latin squares | proved, all n |
| If S contains a complete Latin square of order n, the graph is bipartite and e = 0 | proved, all n |
| If the largest partial Latin square in S has n² − d points, deleting at most 3d points makes the graph bipartite | proved, all n |
| The number of complete legal Latin squares of order 3, 4, 5, 6, 7 is **0, 28, 0, 10, 0** | computer-assisted, two programs |
| ℓ(3), ℓ(4), ℓ(5), ℓ(6) = 8, 16, 23, 36 and 45 ≤ ℓ(7) ≤ 48 (ℓ defined in Section 3) | computer-assisted |
| The 64 at n = 6 is a complete legal Latin square plus 28 of the 32 cells it leaves free | computer-assisted |
| All 14 optima at n = 4 are bipartite, and 8 of them contain a complete legal Latin square | computer-assisted |
| 2N = 3n² + C − e − χ, where χ is the Euler characteristic of a surface built from S | proved, all n |
| Axis lines and all lines inside coordinate planes do **not** force adjacent branch points at 75 | proved by example |
| The axis graph of a very large legal set need not be connected | proved by example (W: 62 + 12) |

**Significance.** The solved even cubes are explained by one structure: a complete legal Latin square and a partial one fitted into the
few cells it leaves open. Side seven admits no complete legal Latin square, so that structure is unavailable there.
This describes a difference between 6 and 7. It does not bound a(7).

## 2. The dictionary with Latin squares

A *partial Latin square* is a set of cells with at most one on every axis line. It is *complete* if it has n² cells.
Cells of the cube are edges of a 3-partite 3-uniform hypergraph with n vertices per part. S has codegree at most 2, and the
z-planes are the links: bipartite graphs of maximum degree 2.

**Theorem 1 (proved).** The axis graph of S is bipartite if and only if S is a disjoint union of two partial Latin squares. The
largest partial Latin square in S has size α, the independence number of the graph.

*Proof.* A subset is independent exactly when no axis line holds two of its points. ∎

**Theorem 2 (proved).** Let A ⊆ S be a partial Latin square with n² − d points. Then S∖A spans at most 3d edges, so deleting at most
3d points makes the graph bipartite. If d = 0 then S∖A is a partial Latin square, the graph is bipartite, e = 0, and every point of S∖A has degree 3.

*Proof.* In each direction exactly d lines miss A. A line with two points of S∖A cannot also meet A, so it is one of these 3d lines.
Delete one endpoint of each such edge. For d = 0 every axis line meets A, so e = 0, and the three lines through a point of S∖A each hold a point of A. ∎

**Theorem 3 (proved).** Let t be the least number of points whose deletion makes the graph bipartite, and β = E − N + κ its cycle rank. Then
t ≤ β and α ≥ ⌈(N − t)/2⌉. For a legal 75, β = 3 + e + κ, so

    α ≥ max(25, ⌈(72 − e − κ)/2⌉).

*Proof.* Deleting a point on a cycle lowers the cycle rank by at least one, so β deletions leave a forest. The larger colour class of what remains is independent.
The graph has maximum degree 3 and no triangle, since a triangle would put three points on an axis line. By Brooks' theorem it is 3-colourable, so α ≥ 25. ∎

With e = 0 and κ = 1 a 75 is within four points of a union of two partial Latin squares, and contains a legal one of size 36.

**Vertex and edge versions agree.** t is also the least number of edges to delete. One direction deletes an endpoint of each edge. Conversely, put the deleted
points back one at a time. Each has at most three neighbours, so one side holds at most one of them, which costs at most one edge. The scripts use this.

**Where 75 enters, and why it does not help.** β = 2N − 3n² + e + κ grows with N. Smaller sets are *closer* to two Latin squares by this count.
A contradiction through Theorem 3 would need ℓ(7) ≤ 24 to cover every e and κ, or ℓ(7) ≤ 35 for e = 0 and κ = 1 alone. Legal partial Latin squares of 45 exist.

## 3. Legal Latin squares: a new parameter

Let ℓ(n) be the largest legal set in the n-cube with at most one point per axis line.

| n | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|
| n² | 9 | 16 | 25 | 36 | 49 |
| ℓ(n) | 8 | 16 | 23 | 36 | 45 to 48 |
| complete legal squares | 0 | 28 | 0 | 10 | 0 |
| a(n) | 16 | 28 | 40 | 64 | ≥ 74 |
| a(n)/2n² | 0.89 | 0.88 | 0.80 | 0.89 | ≥ 0.76 |

**Theorem 4 (computer-assisted).** The counts of complete legal squares are as shown. In particular no legal set in the 7-cube contains a complete Latin square.

*Method.* `fullsquare.cpp` places permutation boards layer by layer (1,000 legal ones at n = 7) and tracks blocked cells. Every branch at n = 7 dies by the fourth layer, in 0.4 s.
`fullsquare_check.cpp` shares no code with it: it works cell by cell, starts from the middle layer, tests explicit cross products and uses no symmetry. It gives the same five counts.
At n = 7 it visits about 220 million nodes. CP-SAT gave the exact ℓ(3) to ℓ(6). It did not decide the 49-point question at n = 7 in its time limit.

**The optima.** Each entry is the exact maximum over legal supersets.

| Complete squares | Free cells | Largest legal superset |
|---|---:|---:|
| n = 4 (10 representatives under reflections of y and z) | 28 / 20 / 20 | 28 / 26 / 24 |
| n = 6 (5 representatives) | 32 / 32 / 20 | **64** / 52 / 48 |

The 64 has 24 symmetries, and all of them preserve the split 36 + 28. Its cycle rank is 33, yet it has no odd cycle.
The other n = 4 optima split 14 + 14.

**Odd sides differ.**

* n = 3: both optima are nonbipartite (t = 3, α = 7).
* n = 5: 264 of 4,898 optima are bipartite. By type, α lies between 18 and 22, below ℓ(5) = 23.
* n = 7: W has t = 2 and α = 38. The archived 73s have t from 0 to 7 and α from 34 to 39. Two are bipartite.

**Control.** Near-bipartiteness at n = 7 is not a sign of quality. Its cycle rank is small, and other sets behave alike.

| Sets | Number | Mean rank | Mean t |
|---|---:|---:|---:|
| W | 1 | 16.0 | 2.0 |
| archived 73s | 120 | 17.7 | 3.2 |
| annealed legal 68s | 5 | 12.6 | 1.6 |
| annealed 75s obeying coordinate planes only | 5 | 17.0 | 4.0 |

**Dense squares are poor starting points at n = 7 (evidence, nine annealed samples).** Squares of 43 to 45 points leave 40 to 55 free cells, and
their largest legal supersets have exactly 61 to 63 points. That is 11 below W. Large legal sets use halves of about 38, not halves near ℓ(7).

## 4. The surface of a set

Replace each point by a disc and each edge by a band, with the bands at a disc in the fixed cyclic order x, y, z and with a half twist, so that boundary curves follow two-coloured
components. Glue a disc to each two-coloured cycle, and let C be the number of these cycles. The result is a surface with Euler characteristic χ = N − E + C.

**Theorem 5 (proved).** For every set with at most two points per axis line,

    2N = 3n² + C − e − χ.

The number of two-coloured path components, counting isolated points as paths, is 6n² − 3N − 2e. A closed surface is orientable exactly when the graph is bipartite.

*Proof.* There are 3N incidences between points and axis lines and 3n² − e nonempty lines, so E = 3N − 3n² + e. Substitute in χ = N − E + C.
For the paths, a z-plane with m points is a bipartite graph on its 2n axis lines, with the points as edges. Its cycles have as many edges as vertices and its paths one fewer, so it has 2n − m paths, counting empty
lines as paths without edges. Sum over the 3n coordinate planes and remove the 2e empty-line terms, as each axis line lies in two planes. The last claim is standard for properly 3-edge-coloured cubic graphs. ∎

For 75 this reads C = 3 + e + χ and there are 69 − 2e path components.

| Set | N | e | C | χ | Bipartite |
|---|---:|---:|---:|---:|---|
| n = 3 optimum | 16 | 3 | 9 | 1 | no |
| n = 4 optima | 28 | 0 or 2 | 6, 10 or 14 | −2, 2 or 4 | yes |
| n = 6 optimum | 64 | 0 | 6 | −14 | yes |
| W | 74 | 13 | 4 | −10 | no |

At n = 6 the only two-coloured cycles are the six full face planes, each a single cycle through 12 points.
**What it excludes: nothing by itself.** It is an identity. Since χ ≤ 2κ it bounds C from above, and N would be bounded only if χ were bounded below. The data show very negative χ.

## 5. Adjacent branch points (Question A)

CHAINS.md gives at least 5e − 60 + 3n₁ + 6n₀ adjacent pairs, so a 75 without any has e ≤ 12. For e ≥ 13 there are at least five.

**Theorem 6 (proved by example).** None of these conditions forces an adjacent pair of branch points:

* 75 points with at most two on every axis line,
* 75 points with at most two on every line inside a coordinate plane,
* 67 points with no three collinear.

The sets are in [examples.txt](axis/examples.txt) and are checked from scratch by `check.py`. The coordinate-plane example has e = 3 and 64 oblique collinear triples.

So a proof of adjacency at 75 must use lines leaving the coordinate planes. Annealing found legal 68s with two adjacent pairs and none with fewer. That is a limit of a short search.

**Data.** Every archived 73 has at least 24 adjacent pairs. One has e = 6 and the other 119 have e between 12 and 24. The plane-only 75s sampled had e from 3 to 15. It looks as if
oblique legality pushes e up, but the 73 with e = 6 shows that e ≥ 13 is not a consequence of size 73.

## 6. Incidence against labels (Question F)

Relabel the seven values on each axis by independent uniform random permutations. This keeps the axis graph. Let A₂ count triples that lie in one coordinate plane and
are distinct in the other two coordinates, and A₃ those distinct in all three.

**Theorem 7 (proved).** The expected number of collinear triples after relabelling is

    (167/3675) A₂ + (1067/385875) A₃.

*Proof.* A nonaxis collinear triple has three distinct values in each coordinate that varies. The images of a triple in different coordinates are independent uniform ordered triples of distinct values.
They are collinear exactly when the ratios (b−a):(c−a) agree. If r_k of the 210 ordered triples have ratio k, the probabilities are Σ(r_k/210)² and Σ(r_k/210)³. ∎

| Set | A₂ | A₃ | Exact mean | Sampled mean (150) | Range |
|---|---:|---:|---:|---:|---|
| W | 1,833 | 14,864 | 124.4 | 123.9 | 87 to 161 |
| plane-only 75 | 1,931 | 15,651 | 131.0 | 129.2 | 92 to 168 |

Both constants depend only on incidence. The incidence structure of W is thus not special for its size, and legality is a rare property of the labels.
The mean says nothing about the minimum, so this gives no exclusion.

## 7. Failed ideas

| Idea | Why it failed |
|---|---|
| Bound a(7) through a small ℓ(7) | ℓ(7) ≥ 45, while Theorem 3 needs at most 24 in general and at most 35 even for e = 0, κ = 1 |
| Adjacent branch points follow from planar constraints | Theorem 6 |
| Large legal sets have connected axis graphs | W has components of 62 and 12, and 60 of the 120 archived 73s are disconnected |
| W is special because it is nearly bipartite | the control in Section 3 |
| Start from the densest legal Latin square at n = 7 | samples stop at 63 |
| The surface identity bounds N | χ has no useful lower bound |

## 8. Connections

* **CHAINS.md.** Its cycle rank 3 + e + κ is the bound on t in Theorem 3. Its projective equivalence turns three blocking matchings into an axis graph off the plane of the centres. So the off-plane blocking graph is bipartite exactly when
  the points split into two classes, each with at most one point on every line through a centre.
* **WRITEUP.md, Section 5.** Linear arguments on regions cannot work. Theorems 1 to 3 are not of that type, but they do not reach 75 either.
* **ELEGANT.md.** The analogue of the two-free-cells conjecture fails at n = 5 and holds at 4 and 6. This is again an even/odd difference, with no proved link.

## 9. The strongest remaining question

**How large can a legal set be when its largest partial Latin square has a given size α?** Write g(α) for the maximum at n = 7. For a 75, α lies between 25 and 48.
W gives g(38) ≥ 74. The nine sampled squares with 43 to 45 points stop at 63, but nine samples do not determine g. Proving g(α) ≤ 74 for large α, starting with α = 48, would be the first restriction on a 75 of this kind.

The special case to try first is **a bipartite 75**: two disjoint legal partial Latin squares, with sizes (38,37) up to (48,27).

A second question is whether an odd side ever admits a complete legal Latin square. It is unproved beyond 7. The count at n = 8 was started and stopped unfinished.

## 10. Assessment

* The Latin-square view deserves further work. It is the only thing here that separates 6 from 7, and it describes the optimum at n = 6 exactly.
* Proving adjacency of branch points has low value. It needs oblique lines, and an adjacent pair is not close to a contradiction.
* The surface identity is worth keeping as a check and a language, not as a line of attack.
* None of this is near a proof that a(7) = 74.

## 11. Replay

From the repository root, with PY=build/a7/research/venv/bin/python and T a scratch directory:

    python3 -m a7.research.axis.invariants
    python3 a7/research/axis/check.py
    for n in 3 4 5 6 7 w; do python3 a7/research/axis/halves.py $n; done
    python3 a7/research/axis/closure.py
    python3 a7/research/axis/relabel_mean.py
    clang++ -std=c++17 -O3 -pthread a7/research/axis/fullsquare.cpp -o $T/fs && $T/fs 7
    clang++ -std=c++17 -O3 a7/research/axis/fullsquare_check.cpp -o $T/fsc && $T/fsc 6     # n = 7: shards $T/fsc 7 0 ... $T/fsc 7 6
    $T/fs 6 1 1 | $PY a7/research/axis/extend.py 6
    $PY a7/research/axis/latin_exact.py 6
    $PY a7/research/axis/noadj.py 75 0 20
    clang++ -std=c++17 -O3 a7/research/axis/latin.cpp -o $T/latin && $T/latin 7 45 35 1
    clang++ -std=c++17 -O3 a7/research/axis/adjfree.cpp -o $T/adjfree && $T/adjfree 75 1 40 11 .33 0

`halves.py` and `closure.py` need the existing `build/a7/budget/b3`, `b4`, `b5`. The annealers are stochastic in time, so a slower machine may need more seconds.
The annealed control sets and the nine sampled squares were not saved.

**Compute.** Every exploratory run was limited to about a minute, but the total was roughly 45 CPU-minutes by estimate. This exceeds the 15 planned.
