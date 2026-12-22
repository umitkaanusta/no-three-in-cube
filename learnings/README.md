# Learnings: results that are useful outside a(7)

Theory that came out of the work on the 7×7×7 cube and stands without it.

| Folder | Result | Status |
|---|---|---|
| [sums](sums/main.tex) | In a set A with no three-term progression, join x and y when x + y is one of 3 given sums. Every component has at most one cycle, so there are at most \|A\| pairs. For k ≥ 3 sums the best constant is between (k+1)/4 + (k−3)/(2^(k+1)−4) and k/3. For 4 sums that is 9/7 to 4/3, and exactly 9/7 in F₃ⁿ. Symmetric sets never beat (k+1)/4 | hand proofs. The bound for 3 sums is checked in Lean ([ThreeSums.lean](sums/ThreeSums.lean), run `sh learnings/sums/check.sh`). The F₃ⁿ result uses a finite check ([check_ternary.py](sums/check_ternary.py), about a second) |
| [latin](latin/main.tex) | A partial Latin square over F_q with no three collinear points has at most q² − q points, sharp for every prime power q ≥ 3, unique for odd q ≥ 149. On the integer grid the maximum is n² − O(n^1.525) | hand proofs. Even q, uniqueness and the bound for general n rely on published theorems |
| [OTHER.md](OTHER.md) | Smaller reusable tools, with what is already known | notes |

## Novelty

"New" means not found in web searches on 22 December 2026. No expert has been asked.

* **sums**: the bound 3\|A\|/4 for 2 sums follows from Dvořák, Mohar and Šámal (arXiv 1011.3376), and the examples come from the ternary set in Erdős and Turán (1936). Both were read and are cited. The theorem on 3 sums was not found, also not in a literature search by ChatGPT. It is short, so it could still be folklore.
* **latin**: the parts are classical (Bose 1947, elliptic quadrics, Cooper–Solymosi 2005), and the paper says so. The statements themselves were not found.

## Before depositing on Hexagon

Rules read at [hexagonmath.org/about](https://hexagonmath.org/about) on 22 December 2026.

* pdfLaTeX sources only. Lean code is not accepted in the deposit. The site names mathlib, Palomar, prove2.me and TauCeti as places to link formalizations from.
* There is no peer review. You must believe that the work is correct, of interest, and cites what it should.
* An AI system cannot be a contributor. A new account can make one deposit a day.

To do:

1. Read both proofs yourself. The heart of `sums` is Proposition 5, about half a page.
2. Check that the AI disclosure at the end of each paper says what you want.
3. Check Hirschfeld's book, Chapters 16 and 18, for `latin`. It was cited through the Hirschfeld–Thas survey and not read directly.
4. Push this folder, because both papers link to the repository.
5. Build with `pdflatex main.tex`, twice. So far they were only compiled with Tectonic, which uses a different engine.
