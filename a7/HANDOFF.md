# Side seven research handoff

Work on `attack-a7`. The goal is an exact value. The current interval is
**74–84**. The lower bound has a Lean proof. The upper bound comes from
one C++ search with internal cross-checks. See [README](README.md) for
the case split. Independent reproduction of the upper bound is outstanding.

## Where to start

The current target is the fractional 75 in [TRIPLES](TRIPLES.md).
Regenerate it with `.venv/bin/python -m a7.triples` from the repository
root. The arrays are local in `build/a7/triples.npz`. The separate check
is `.venv/bin/python -m a7.check_triples`. They contain moments, not a
point set. The [three-row pilot](rows.py) also needs SciPy.


## Four-row result and next strategy

Run `python -m a7.four` with SciPy after generating the triple certificate.
For x = 3 and y = 0,2,4,6 the pilot found 230,920 legal four-row patterns
in 58,071 reflection orbits. The first 4,000 columns left positive error.
Adding 1,500 columns gave numerical feasibility with maximum orbit-sum
residual 7.23e-14. A single joint distribution covers all four overlapping
row triples, including unequal gaps. This uses the rounded data.

The next experiment should target an entire x = 3 plane. All 35 row
triples would then share one distribution. Work with the eight symmetries
of the square and one constraint per orbit of squarefree monomials of
degree 0–3 (2,579 orbits). Use the same orbit-sum convention as four.py.
Start with sampled boards, solve a restricted master LP, then price
omitted columns by maximizing the dual polynomial on legal boards.
Add a batch of high-scoring boards per iteration. For infeasibility,
verify a strict separating gap with rational coefficients and account
for the correction bound in TRIPLES.md. A separator cuts this candidate
only. Reoptimize the global relaxation afterward.

    clang++ -std=c++17 -O3 a7/price.cpp -o build/a7/price
    build/a7/price build/a7/weights

The pricing prototype visits all 101,612,896 legal planar subsets in
about two seconds. Its input is a native float64 array of shape (50,50,50)
in C order. Index each monomial by its increasing cell IDs in 0–48 and
pad on the right with 49. Use identical weights for every image in an
orbit. A local pilot in ignored build/a7/plane_lp.py ended abnormally
on 28,018 sampled boards. Its tentative dual, normalized to target 1
by build/a7/price.py, scored 8.377214 on a legal board. This rules out
that separator. The last section below settles the question.

## Whole planes: resolved for the saved 75

The saved fractional 75 is excluded. For each of x = 0, 1, 2, 3 no
distribution on legal boards has its moments. Find the separators, then
check them with integer weights against all 101,612,896 boards, allowing
for the repair bound of TRIPLES.md (SciPy needed):

    python -m a7.plane 0 1 2 3
    python -m a7.check_plane 0 1 2 3

This excludes one candidate. It does not change the interval 74-84.

The remaining notes are floating point or heuristic. Scripts are local in
ignored build/a7/explore and contain absolute scratch paths.

* Put plane hulls (normals 100, 110, 111) into the full triple relaxation,
  without line slack products or semidefinite conditions. It allows 16 and
  excludes 17 at n = 3, allows 28 and excludes 29 at n = 4, allows 45 and
  excludes 46 at n = 5 (true maximum 40). It is not exact at n = 5.
* Conditioning coordinate planes on an outside cell lowers the n = 4
  cutoff from above 28.5 to below 28.2. The n = 5 run is unfinished.
* Annealing found 52, 60 and 68 points in the first 4, 5 and 6 layers.
  Tests that see only six layers therefore cannot exclude 75.
* The best sets are hollow, but forcing any single cell except the centre
  still gave 73 (centre 72). A large cost per inner point is false.
