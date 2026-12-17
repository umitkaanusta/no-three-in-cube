# No three in line in cubic grids of side 9, 10 and 11

## Summary

**117 points in the 9 × 9 × 9 grid (previously 116).** Our [configuration](witnesses/n9_117_c05_ord2_ls.txt)
has no three points on a straight line. To our knowledge, it improves the best known
lower bound by one point over [Kudriashov’s construction](https://github.com/iwasborninbali/a399138-witnesses).
Whether 118 fit remains open.

**We also improved the upper bounds at sides 9, 10 and 11.** Counting which parallel
layers can be full brings the bounds down from 162 to 158, 200 to 198 and 242 to 239,
respectively. At sides 10 and 11 our constructions match the best known lower bounds.

Let $a(n)$ be the maximum number of such points in an $n \times n \times n$ grid.
Lean verifies all six bounds.

$$117 \le a(9) \le 158, \qquad 138 \le a(10) \le 198, \qquad 164 \le a(11) \le 239.$$

The upper bounds for [side 9](lean/UpperNine.lean) and [sides 10 and 11](lean/UpperLarge.lean)
apply to every placement, including those with no symmetry.

### Comparison with earlier work · 17 December 2026

| Side | Earlier construction | Our construction | Our upper bound |
| ---: | ---: | ---: | ---: |
| 7 | 74 | [74](witnesses/n7_74_c05_ord2_ls.txt) | — |
| 8 | 94 | [94](witnesses/n8_94_c12_ord4_ls.txt) | — |
| **9** | **116** | **[117](witnesses/n9_117_c05_ord2_ls.txt)** | **[158](lean/UpperNine.lean)** |
| 10 | 138 | [138](witnesses/n10_138_c18_ord6_ls.txt) | [198](lean/UpperLarge.lean) |
| 11 | 164 | [164](witnesses/n11_164_c26_ord12_ls.txt) | [239](lean/UpperLarge.lean) |

[OEIS A399138](https://oeis.org/A399138) credits Zihan Zhuang for 74 and Aleksei
Kudriashov for the other four earlier constructions. In the papers and public
repositories we checked, we found no earlier upper bounds below $2n^2$ for
unrestricted sets at sides 9, 10 or 11.

## Problem

Choose points with integer coordinates from 0 through $n-1$ on each axis. Every straight
line counts, and the three points need not be equally spaced. For example, choosing
$(0,0,0)$ and $(2,1,1)$ rules out $(6,3,3)$.

There are $n^2$ rows parallel to the $x$-axis, each with room for at most two
points. This gives $a(n) \le 2n^2$, or 162 at side nine. To bring that number
down we have to use lines in other directions too.

The exact values for sides 1 through 6 are 1, 8, 16, 28, 40 and 64.

## Solution

Here are all 117 points. Each block fixes $x$. Read $y$ down the page and $z$ from
left to right, starting at zero. A filled circle marks a chosen point.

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

The layers contain 17, 15, 14, 12, 8, 10, 14, 14 and 13 points. The reflection
$(x,y,z) \mapsto (x,8-z,8-y)$ pairs 104 of the points and fixes the other 13.

### Why at most 158 fit

Call a layer **full** if it contains 18 points, two in each row. The key step is a
restriction on the heights of full layers.

> Three equally spaced layers cannot all be full.

To see what has to be checked, take two full layers at $x=0$ and $x=4$.
Every pair of points, one from each layer, has a midpoint at $x=2$.
Whenever that midpoint has integer coordinates, the middle layer must leave it empty.
The same test works at any three equally spaced heights.

Lean enumerates the possible full layers and checks that every choice of two outer
layers rules out every full middle layer. Among nine heights, any six include three
in arithmetic progression. That leaves room for at most five full layers, giving

$$5 \cdot 18 + 4 \cdot 17 = 158.$$

### What changes at sides 10 and 11

Here the useful restriction is that **four equally spaced layers cannot all be full**.
If they were, the first three and the last three would each pass the midpoint test,
and the two triples would agree on the two layers they share. Lean checks every
possible match and finds none.

- At side 10, each of the disjoint blocks 0–3 and 4–7 must have a layer with
  at most 19 points. This gives $8 \cdot 20 + 2 \cdot 19 = 198$.
- At side 11, two nonfull layers could meet all eight consecutive blocks of four
  only at heights 3 and 7. That would leave 0, 2, 4 and 6 full, which is also
  forbidden. At least three layers must fall short, giving $8 \cdot 22 + 3 \cdot 21 = 239$.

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

For both bounds at nine, run the first command. For the full table, run the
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

## How we found the 117 points

The reflection divides the 729 cells into 81 fixed cells and 324 pairs. That
leaves 405 choices. We take both points of a pair or leave both out.

Each move adds a fixed point or a pair. If that would put three points on a
line, we remove a blocking point and its reflection as part of the same move.
Every completed move leaves a legal set.
Simulated annealing sometimes accepts a smaller set so the next few moves can
reach a different arrangement. We tuned how often to accept a loss on the
7 × 7 × 7 grid, where a 74-point example was already known.

Kudriashov had already searched all 33 symmetry classes at side nine.
His [CP-SAT run for this reflection](https://github.com/iwasborninbali/a399138-witnesses/blob/main/strata/n9_results.json)
found 114 points before the time limit. His two examples of size 116 have
more symmetry. The same reflection appears as `c04_ord2` in his numbering and
class 5 in [ours](model.py).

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
covers the point sets and text.
