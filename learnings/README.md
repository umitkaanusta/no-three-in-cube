# Learnings: results that are useful outside a(7)

Theory that came out of the work on the 7×7×7 cube and stands without it.

| Folder | Result | Status |
|---|---|---|
| [sums](sums/main.tex) | In a set with no three-term progression, 2 sums account for at most 3\|A\|/4 pairs and 3 sums for at most \|A\|, both sharp. For k ≥ 3 sums the best constant is between (k+1)/4 + (k−3)/(2^(k+1)−4) and k/3, so 9/7 ≤ f(4) ≤ 4/3. Symmetric sets never beat (k+1)/4 | hand proofs. The case of 3 sums is checked in Lean ([ThreeSums.lean](sums/ThreeSums.lean), run `sh learnings/sums/check.sh`) |
| [latin](latin/main.tex) | A partial Latin square over F_q with no three collinear points has at most q² − q points, sharp for every prime power q ≥ 3, unique for odd q ≥ 149. On the integer grid the maximum is n² − O(n^1.525) | hand proofs. Even q, uniqueness and the bound for general n rely on published theorems |
| [OTHER.md](OTHER.md) | Smaller reusable tools, with what is already known | notes |

## Novelty

"New" means not found in web searches on 22 December 2026. No expert has been asked.

* **sums**: no version of the question was found. The proofs are short, so it could be folklore.
* **latin**: the parts are classical (Bose 1947, elliptic quadrics, Cooper–Solymosi 2005), and the paper says so. The statements themselves were not found.

## Before depositing on Hexagon

Rules read at [hexagonmath.org/about](https://hexagonmath.org/about) on 22 December 2026.

* pdfLaTeX sources only. Lean code is not accepted in the deposit. The site names mathlib, Palomar, prove2.me and TauCeti as places to link formalizations from.
* There is no peer review. You must believe that the work is correct, of interest, and cites what it should.
* An AI system cannot be a contributor. A new account can make one deposit a day.

To do:

1. Read both proofs yourself. The heart of `sums` is Theorem 3, about half a page.
2. Check that the AI disclosure at the end of each paper says what you want.
3. Check Hirschfeld's book, Chapters 16 and 18, for `latin`. It was cited through the Hirschfeld–Thas survey and not read directly.
4. Push this folder, because both papers link to the repository.
5. Build with `pdflatex main.tex`, twice. So far they were only compiled with Tectonic, which uses a different engine.
