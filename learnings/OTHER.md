# Smaller reusable tools

Each entry says what is known already. None is claimed as a paper.

## 1. A local form of the triangle-free eigenvalue bound

Let M be the random walk of a finite weighted graph without isolated vertices, π its stationary distribution, and
suppose all eigenvalues of M are at least −c with 0 < c < 1. Let x be a vertex whose neighbourhood N is independent. Put p = π(x), q = π(N). Then

    p(1 − (1+c)q)² ≤ q(c − (1+c)p)(c − (1+c)q).

*Proof.* M fixes constants and is at least −c on their complement, so ⟨f,Mf⟩ + c‖f‖² ≥ (1+c)(Σπf)² for all f. Take f = t·1_x + u·1_N.
Since ⟨1_x,M1_N⟩ = p and ⟨1_N,M1_N⟩ = 0, the form in (t,u) has diagonal entries cp − (1+c)p² and cq − (1+c)q² and off-diagonal entry p − (1+c)pq.
Its determinant is nonnegative. Divide by p. ∎

* For c = 1/2 this gives p ≤ 1/27 ([DEPTH.md](../a7/research/DEPTH.md), Theorem 3).
* Dropping p leaves q ≤ c/(1+c), which is Hoffman's bound for N. In a k-regular graph this gives the known λ₁ + λₙ ≤ (3 − 2√2)n for triangle-free graphs. Better constants
  are known (Balogh, Clemen, Lidický, Norin, Volec, arXiv 2204.00093).
* What it adds is the weight of a single vertex, in weighted graphs, using only that one neighbourhood is independent.

## 2. Proving "no set of size m+1" from the sets of size m

For any property kept by subsets. If S has size m+1, then its subsets T with P ⊂ T ⊂ S, |P| = j, |T| = m, satisfy with s = m − j

    Σ_T (s·XXᵀ − diag X) = s(s−1)·J ⪰ 0,    X = indicator of T∖P on S∖P.

So matrices A_P ⪰ 0 whose total score Σ_{P⊂T} ⟨A_P, s·XXᵀ − diag X⟩ is negative for every T of size m prove that no S exists.
The tests become easier to pass as j grows, by Oppenheim's trickling-down argument for the least eigenvalue
([DEPTH.md](../a7/research/DEPTH.md), Theorems 1 and 2). Candidates for use: caps, codes, Turán-type problems.

*Known relatives:* semidefinite hierarchies, and spectral bounds on links of simplicial complexes. *Limit:* where we proved it exact, it only restates the question.

## 3. When averaging over subsets cannot work

Suppose a cap on a statistic of r-subsets is proved for sets of size m and carried to size m+1 by averaging. Then the cap at m+1 is at least
X(W)·C(m+1,r)/C(m,r) for every example W of size m. So **one good example tests a whole family of proofs**
([OBLIQUE.md](../a7/research/OBLIQUE.md), Theorem 9). The averaging is standard. The habit of checking the example first saved us the most time.

## 4. Do not claim these as new

* At most 3·max Q variables are active in an integer quadratic form in signs ([SPECTRUM.md](../a7/research/SPECTRUM.md)): close to the Edwards and Poljak–Turzík bounds for max-cut. From memory, not checked.
* |A+B| ≥ 3(|A|+|B|)/2 − 3 for planar sets with no three collinear points ([OBLIQUE.md](../a7/research/OBLIQUE.md)): results of Freiman and Stanchescu are stronger, at least for A = B. From memory, not checked.
