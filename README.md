# Improved bounds for the no-three-in-line problem in three-dimensional grids: a(9), a(10) and a(11)

[![Paper](https://img.shields.io/badge/hexagon-2612.03406-b31b1b.svg)](https://hexagonmath.org/2612.03406v1)
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25362645.svg)](https://doi.org/10.5281/zenodo.25362645)
[![PDF](https://img.shields.io/badge/PDF-in_repo-red.svg)](paper/2612.03406v1.pdf)
[![Lean](https://img.shields.io/badge/Lean-4.24.0-blue.svg)](lean/README.md)
[![Code: MIT](https://img.shields.io/badge/code-MIT-green.svg)](LICENSE)
[![Text: CC BY 4.0](https://img.shields.io/badge/text_%26_data-CC_BY_4.0-lightgrey.svg)](LICENSE-CC-BY-4.0)

## Summary

We fit **117 points** in a 9 × 9 × 9 grid with no three on a line, one more than
[Kudriashov’s 116](https://github.com/iwasborninbali/a399138-witnesses).
We also lowered the upper bounds for all three grid sizes.

| Grid | Lower bound | Upper bound |
| :--- | :--- | :--- |
| 9 × 9 × 9 | 116 → [**117**](witnesses/n9_117_c05_ord2_ls.txt) | 162 → [**158**](lean/UpperNine.lean) |
| 10 × 10 × 10 | [138](witnesses/n10_138_c18_ord6_ls.txt) (matched) | 200 → [**198**](lean/UpperLarge.lean) |
| 11 × 11 × 11 | [164](witnesses/n11_164_c26_ord12_ls.txt) (matched) | 242 → [**239**](lean/UpperLarge.lean) |

We [verified all six bounds in Lean](lean/README.md) without `sorry` or Mathlib.
The upper bounds apply to every arrangement, with or without symmetry.

The earlier bounds are the best we found in [OEIS A399138](https://oeis.org/A399138)
and the [sources below](#work-we-relied-on) as of 17 December 2026.

## Problem

Imagine a cube built from a stack of square grids. How many dots can you draw
on the grid points before three of them line up?

A line can cut through the cube at any angle. The gaps between dots can be
different, too. For instance, going from $(0,0,0)$ to $(2,1,1)$ takes one step
of $(2,1,1)$. Two more steps in the same direction land on $(6,3,3)$, so we
can't pick all three.

Formally, let $G_n=\{0,\ldots,n-1\}^3$. We want

$$a(n)=\max\{|S| : S\subseteq G_n,\ \text{no three distinct points of } S \text{ are collinear in }\mathbb{R}^3\}.$$

[Kudriashov](https://arxiv.org/abs/2609.25133) determined the exact answers for
the first six cubes. In order, $a(1)$ through $a(6)$ are **1, 8, 16, 28, 40 and 64**.

## Solution

Here’s our [117-point arrangement](witnesses/n9_117_c05_ord2_ls.txt) sliced from front to back.

    x = 0       x = 1       x = 2
    ··●·····●   ····●····   ··●··●···
    ·●···●···   ··●···●··   ●·●······
    ···●·●···   ··●····●·   ·········
    ······●●·   ●········   ●·······●
    ·●·●·····   ········●   ·········
    ····●·●··   ·●·●·····   ·●·●·····
    ●·······●   ······●●·   ·······●●
    ····●··●·   ●··●·····   ·●·●·····
    ··●······   ·●···●···   ·····●·●·

    x = 3       x = 4       x = 5
    ·●·●·····   ·····●●··   ·●·······
    ······●●·   ●········   ·········
    ·······●·   ········●   ●●·······
    ·····●···   ········●   ·····●···
    ·········   ·········   ●···●····
    ········●   ·········   ·········
    ●········   ··●······   ·········
    ●·······●   ·········   ······●·●
    ·●●······   ●······●·   ····●·●··

    x = 6       x = 7       x = 8
    ···●·····   ····●····   ······●··
    ···●·●···   ·●·····●·   ···●●····
    ●●·······   ·········   ······●·●
    ·······●·   ·●●······   ·●··●····
    ●········   ········●   ·····●·●·
    ·······●●   ●·●······   ··●····●·
    ·●·······   ···●·●···   ···●·····
    ··●···●··   ·····●·●·   ·····●···
    ····●·●··   ●··●·····   ·········

## How we found the 117 points

Look at the top row of the first slice. The dot in the top right corner sits
on the fold. The other dot, two places in from the left, pairs up with the dot
two places up from the bottom of the right edge.

In coordinates, we count rows ($y$) down and columns ($z$) across, starting at zero.
The fold sends $(x,y,z)$ to $(x,8-z,8-y)$. In that first slice it gives us

$$ (0,0,2) \longleftrightarrow (0,6,8) \qquad (0,0,8) \longleftrightarrow (0,0,8). $$

We asked the search to keep this symmetry at every step. That turns 729 individual
choices into 405, one for each of the 324 pairs and 81 points on the fold.
Our final set has 52 pairs and 13 points on the fold, giving $2\cdot52+13=117$.

### Why simulated annealing helped

Suppose adding two dots forces us to remove four. If we insist on getting
better with every move, we have to turn that trade down. But those four dots
might be blocking several other moves we'd like to make.

Simulated annealing lets us take that trade occasionally. We start out willing
to lose a few points, then get pickier as the search cools. We tuned this on the
7 × 7 × 7 cube, where we knew 74 was possible, and kept the same setting for
the larger cubes. Every move ends with a legal arrangement.

Kudriashov had already searched all 33 symmetry classes at side nine.
His [CP-SAT run for this reflection](https://github.com/iwasborninbali/a399138-witnesses/blob/main/strata/n9_results.json)
found 114 points before the time limit. His two examples of size 116 have
more symmetry. The same reflection appears as `c04_ord2` in his numbering and
class 5 in [ours](model.py).

## How we proved the upper bounds

There are $n^2$ rows running from the front of the cube to the back. Each
holds at most two dots. That gives $2n^2$ straight away, or 162 at side nine.
To get all 162, though, every slice would have to hold 18 dots.

### Why at most 158 fit

Call a slice with 18 dots **full**. What happens if we try to fill slices
0, 2 and 4 at the same time?

Suppose we put dots at $(0,0,2)$ and $(4,6,8)$. Halfway between them is
$(2,3,5)$, so that spot in slice 2 has to stay empty.

    Slice 0          Slice 2          Slice 4
    (0,0,2)          (2,3,5)          (4,6,8)
       ● ────────────── × ────────────── ●

Now do that for every pair with one dot in each outer slice, skipping midpoints
that fall between grid points. Could we still fit 18 dots in the middle?

Lean checks every possible pair of full outer slices. In every case, each
possible full middle slice hits at least one forbidden spot. The same argument
works for any three equally spaced slices.

Any six heights chosen from 0 through 8 include three in arithmetic progression.
So at most five slices can be full. The other four hold at most 17 dots each.

$$5 \cdot 18 + 4 \cdot 17 = 158.$$

### What changes at sides 10 and 11

Here some triples pass the midpoint test. So we tried **four equally spaced
slices**. If all four were full, the first three and the last three would both
pass the test, with exactly the same two slices in the middle. Lean checks
every possible match and finds none.

- **Side 10.** At least one slice in 0–3 and one in 4–7 must fall short of 20.
  That gives $8 \cdot 20 + 2 \cdot 19 = 198$.
- **Side 11.** There are eight runs of four consecutive slices. If just two slices
  fell short of 22, each would have to cover four runs without overlap. Only
  slices 3 and 7 do that. But then 0, 2, 4 and 6 would all be full. So at least
  three slices fall short, giving $8 \cdot 22 + 3 \cdot 21 = 239$.

## Verification and how to reproduce

### Check the points

From the repository root, run

    python3 verify.py witnesses/*.txt

The verifier checks the coordinates, rejects duplicates and tests every triple
using integer cross products. It shares no code with the search.

### Check the proofs

We use Lean 4.24.0 without Mathlib. To check just the 117-point construction,
run

    (cd lean && lean NoThreeInCube.lean)

For both bounds at nine, run the first command. For all proofs, run the
second. The combined enumeration for sides 10 and 11 took about 15 minutes on
an Apple M4 Pro.

    sh lean/check.sh
    sh lean/check.sh all

The [proof guide](lean/README.md) lists the theorems and their dependencies.

- **Lower bounds.** Lean's kernel checks the point lists with `decide +kernel`.
- **Upper bounds.** Lean proves that the enumeration covers every full layer
  and that the midpoint test suffices. The large finite computations use
  `native_decide`, which also requires trusting the Lean compiler.
  The script prints the axioms used by each result.

### Run the search

The search uses Python 3 and Clang. We ran it on an Apple M4 Pro.

    python3 run.py 9 --classes 5 --secs 20 --seeds 80 --seed0 1000 --jobs 8

Seven of 80 runs reached 117. None reached 118. The temperature changes with elapsed
time, so a seed alone does not determine the outcome. The saved points let you
check the result without repeating the search.

## Work we relied on

- [Aleksei Kudriashov](https://arxiv.org/abs/2609.25133) established the exact values through
  side six. His [witnesses and search code](https://github.com/iwasborninbali/a399138-witnesses)
  provided the main comparison for our constructions.
- [Lee Jaewoo](https://github.com/jaewoolee013/A399138-upper-bounds) used full and nearly
  full layers to study sides seven and eight. His work and
  [Kudriashov's layer counts](https://github.com/iwasborninbali/oeis-A399138#upper-bound-for-a7)
  motivated our upper-bound argument.
- [Naoto Nishida](https://arxiv.org/abs/2612.00585) gave a 74-point construction at
  side seven with the same type of reflection. We used that result to tune the search.
- [henryl-nance](https://github.com/henryl-nance/no-three-in-line-3d) and
  [conjecture-lab](https://github.com/RyGuy108/conjecture-lab/blob/main/problems/cube_no_three_in_line/RESULT.md)
  also report 116 points at side nine.
- [Attila Pór and David R. Wood](https://users.monash.edu.au/~davidwo/papers/PorWood-No3InLine3D-Algo07.pdf)
  proved that $a(n)$ grows on the order of $n^2$.

Umit Kaan Usta directed the project and suggested trying simulated annealing.
We give him one point for that.

Claude (Anthropic) wrote and ran the original
search and prepared the 117-point proof. Codex (OpenAI) developed the layer proofs,
checked the other constructions in Lean and revised the documentation.

## License

[MIT](LICENSE) covers the code and Lean proofs. [CC BY 4.0](LICENSE-CC-BY-4.0)
covers the point sets, text and [paper](paper/2612.03406v1.pdf).
