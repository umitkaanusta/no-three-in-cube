# 117 points in the 9 × 9 × 9 grid, no three in line

## Summary

*As of 17 December 2026.*

**We found 117 points in the 9 × 9 × 9 grid with no three on a line. The best published result we could find was 116.**
In the notation of [OEIS A399138](https://oeis.org/A399138), a(9) ≥ 117. The result is proved in Lean 4.

Compared with the OEIS entry (revision 60, 15 December 2026):

| n | lower bound in OEIS A399138 | credited there to | ours | |
|---|---|---|---|---|
| 7 | 74 | Zihan Zhuang | 74 | tie |
| 8 | 94 | Aleksei Kudriashov | 94 | tie |
| **9** | **116** | Aleksei Kudriashov | **117** | **one more** |
| 10 | 138 | Aleksei Kudriashov | 138 | tie |
| 11 | 164 | Aleksei Kudriashov | 164 | tie |
| 12 | none | | 194 | nothing to compare with |

For n = 1 to 6 the entry gives exact values. We reran n = 4, 5 and 6 as a test and got the same: 28, 40, 64.

Three cautions:

- These are lower bounds. We do not know whether 118 is possible.
- We searched the web, GitHub and OEIS. Someone may have found 117 where we did not look.
- No one outside this project has checked the result, and it has not been submitted to OEIS.

## Problem

Take an n × n × n cube of points. Choose as many as you can so that no three lie on a straight line. Every direction
counts, not only rows and diagonals.

The exact answer is known only up to n = 6: 1, 8, 16, 28, 40, 64. Beyond that there are only bounds. To raise a lower
bound, you need only show one larger set of points.

## Solution

These are the 117 points. Each block is one layer of the cube, with y running down and z running across.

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

The set is its own mirror image: swapping (x, y, z) with (x, 8 − z, 8 − y) leaves it unchanged. It has no other
symmetry.

The coordinates are in [`witnesses/n9_117_c05_ord2_ls.txt`](witnesses/n9_117_c05_ord2_ls.txt). The sets for the other
sizes are in the same folder.

## Verification and how to reproduce

**Check the points.** This needs only Python 3:

    python3 verify.py witnesses/*.txt

It tests every triple of points with exact integers, and shares no code with the search.

**Check the proof.** This needs Lean 4.24.0:

    cd lean && lean NoThreeInCube.lean

The theorem `a9_ge_117` says that the grid holds 117 distinct points, no three collinear. The proof uses no `sorry`,
no `native_decide` and no Mathlib, and depends only on Lean's standard axioms. It took 42 seconds and about 8 GB of
memory on an Apple M4 Pro. Only n = 9 is proved in Lean; the other sizes are checked by `verify.py`.

**Run the search again.** This needs `clang`, on an ARM Mac:

    python3 run.py 9 --classes 5 --secs 20 --seeds 80 --seed0 1000 --jobs 8

This took about three and a half minutes on an Apple M4 Pro. Of the 80 runs, 7 reached 117 and none went higher. The
search depends on timing, so the same seed may not give the same result.

## How it was found, and what it did differently

We looked only at symmetric sets, so that choosing one point also chooses its mirror images or rotations. This makes
the search much smaller. The idea is not ours: Aleksei Kudriashov had already searched all 33 kinds of cube symmetry
at n = 9.

The difference is the search method. He gave each symmetry to an exact solver (CP-SAT), which can prove that a result
is the best possible, if it has time to finish. We used simulated annealing, which proves nothing but
moves fast. It adds a point with its mirror images, removes whatever now blocks it, and repeats. Now and then it
accepts a loss, so as not to get stuck.

This mattered most where there is little symmetry and so more to search. For the mirror symmetry of our 117 points:

| | method | time | best |
|---|---|---|---|
| Kudriashov, [`c04_ord2`](https://github.com/iwasborninbali/a399138-witnesses/blob/main/strata/n9_results.json) | CP-SAT | 40 minutes | 114 |
| this repository, class 5 | annealing | 102 seconds, one core | 117 |

His solver reached its time limit on this symmetry. It had found 114 and shown that 161 could not be beaten, so the two
results agree. Where there was more symmetry it did finish, and proved its answers best of their kind, which our method
cannot do. The machines differ, so this is not a fair race. His 116 came from sets with more symmetry.

One setting mattered a great deal: how often the search accepts a loss. At first it stuck at 73 for n = 7, where 74 was
known. We raised the setting until it found 74 every time, then used that value for the larger cubes.

## Work we relied on

- **Aleksei Kudriashov** created the OEIS entry and published the bounds for n = 8 to 11 that we compare with,
  including 116 at n = 9: [a399138-witnesses](https://github.com/iwasborninbali/a399138-witnesses),
  [arXiv:2609.25133](https://arxiv.org/abs/2609.25133). Our witness files follow the style of his.
- **henryl-nance** also published 116 at n = 9, by a symmetric search:
  [no-three-in-line-3d](https://github.com/henryl-nance/no-three-in-line-3d).
- **Naoto Nishida**, [arXiv:2612.00585](https://arxiv.org/abs/2612.00585), gives 74 points at n = 7, found with the same
  kind of mirror symmetry as our 117. We tuned our search against that result. OEIS credits a(7) ≥ 74 to
  **Zihan Zhuang**.
- **Lee Jaewoo**, [A399138-upper-bounds](https://github.com/jaewoolee013/A399138-upper-bounds), checked point sets for
  n = 7 and 8 in Lean before we did so for n = 9.
- **Attila Pór and David Wood**, *No-Three-in-Line-in-3D*, Algorithmica 47 (2007), 481–488, proved that the maximum
  grows like n². We know this paper through the sources above and have not read it.

We wrote our own code and copied no one's points.

Claude (Anthropic) wrote the code, ran the search and drafted this text, at the direction of Umit Kaan Usta.

## License

Code, including the Lean proof: [MIT](LICENSE). Point sets and text: [CC BY 4.0](LICENSE-CC-BY-4.0).
