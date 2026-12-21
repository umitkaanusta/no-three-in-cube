# How many different sets would a 75 force?

Assume S is a legal 75 and use [the symmetry exclusion](../WRITEUP.md#31-no-symmetric-75)
as the only computational premise. Thus the 48 signed coordinate
permutations about the cube centre act on S with trivial stabilizer.
All equivalences below are under this group G.

For each nonidentity g put D(g) = S ∖ g⁻¹S. This nonempty set records
the points that g sends outside S. If g maps S ∖ A onto S ∖ B then

    D(g) ⊆ A,    D(g⁻¹) ⊆ B.

In fact the first inclusion suffices for *some* B of the same size,
and then B is unique.

## Deleting one point

A nonidentity g can therefore map just one card (a one-point deletion)
to a card, if any. An involution can only map a card to itself, since
otherwise it would also map the second card back to the first.

There are 19 involutions. Seven are nontrivial sign flips. For each of
three coordinate transpositions the exchanged signs must agree and the
third sign is free, giving 12 more. So at most 28 directed coincidences
between different cards are possible, hence at most 14 unordered pairs.
A class of size m costs m(m−1)/2 pairs and reduces the count by m−1.
Thus **at least 61 inequivalent 74s** occur.

## Deleting two points

For each nonidentity g, at most 74 deletion pairs contain D(g). The
identity accounts for all N = 75 choose 2 = 2775 pairs. If the class
sizes among these deletions are m₁,…,mₖ, counting ordered equivalences
including self-equivalences gives

    Σ mᵢ² ≤ N + 47·74 = 6253.

Multiple maps between the same two sets only increase the right-hand
count. Cauchy–Schwarz gives **k ≥ ceil(N²/6253) = 1232**.

## A common set of safe deletions

Pick one point of D(g) for each nonidentity g. Their union has at most
47 points. Take any 28 of the remaining points as T. For every A ⊆ T,
no nonidentity g sends S ∖ A even into S, since the chosen point for g
survives. Thus **all 378 pairs from T give asymmetric, inequivalent 73s**,
each unique even among all 2775 deletions. The same holds for the 28
single deletions and for every other deletion size inside T.

In particular, fix p in T. The 27 sets S ∖ {p,q} for q in T ∖ {p}
are distinct classes that all extend to the same asymmetric 74, S ∖ {p}.
Each also extends to S ∖ {q}. These two extensions are inequivalent.
This gives a local diagnostic for a 73. List all points lying on no
secant of the 73 and group the resulting one-point extensions by cube
symmetry. At least 378 distinct asymmetric 73 classes would have to
admit two inequivalent asymmetric extensions. Testing whether two free
points can be added together requires checking their joining line
against the 73 as well.

## Limits

The argument applies to any set with trivial stabilizer. It gives no
estimate of how often a search would reach these classes. A census of
local optima can systematically miss them because they are extendible.
