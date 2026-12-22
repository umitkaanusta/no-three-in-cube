# Layer patterns of a legal 80

22 December 2026. **No new bound.** This looks for theory that shortens the unfinished exclusion of 80 in [README.md](README.md). Layer letters: J, K, L, M = 10, 11, 12, 13 points.
A *type* is the sizes of three equally spaced layers. 2,938 patterns of seven sizes remain, up to reversal.

## 1. Line counting excludes no pattern (hand proof)

**Proposition.** Let s₁,…,s₇ ≤ 14 have sum 80. Weight s_i/49 on every cell of layer i has layer totals s_i and at most 2 on every line.

*Proof.* A line inside layer i has at most 7 cells and weight at most s_i/7 ≤ 2. Any other line meets each layer at most once, so its weight is at most 80/49 < 2. ∎

So a hand proof that a pattern is impossible has to use more than line capacities.

## 2. The three-direction lemma (hand proof)

**Lemma.** Let 𝒯 be a set of types such that no legal 80 with all sizes ≤ 13 in some direction has a type of 𝒯 in that direction, and suppose no legal 80 has a layer of 14. Let R be the patterns containing no type of 𝒯.
Then every legal 80 has a pattern of R **in each of its three directions**.

*Proof.* All sizes are at most 13 in every direction, and the exclusion of 𝒯 holds for each direction since the cube group permutes them. ∎

The existing plan uses one direction only. The lemma lets the last, most expensive patterns be searched with the restriction on all three. Types can also be ordered so that R is tiny:

| Types excluded so far, cheapest first | Patterns left |
|---|---:|
| MMM, MML, MLM | 2,938 |
| + MMK, MKM, LML, MLL, MMJ, MJM | 768 |
| + MLK, LMK, LLL, MKL, KMK, LMJ | 57 |
| + LKL | 21 |
| + MJL | 9 |
| + MKK | 3: LLKJKLL, KLLJLLK, KKLLJLL |

## 3. What it saves (sampled estimates)

`budget.cpp` with the restriction to R in all three directions ([constrain.py](patterns/constrain.py)), target 80, CPU-years. Two seeds for largest layer 12, one for 13.

| Patterns allowed | Largest layer 12 | Largest layer 13 |
|---|---:|---:|
| all | 8.8, 10.0 | 0.88 |
| 57 left | 8.4, 10.2 | 0.73 |
| 21 left | 0.82, 1.17 | 0.23 |
| 9 left | 0.83, 1.22 | 0.14 |
| 3 left | 0.85, 1.17 | – |

So the restriction is worth about 9x **once R is small**, but reaching a small R costs nearly as much. With Yu's program on this machine (10 threads, three samples of 4,096 pairs per type):

| Step | Days |
|---|---:|
| the cheap types | about 20 |
| LJM, LKL, KKM, LLK with the patterns of the existing plan | 9, 13, 36, 92 |
| **existing plan, total** | **about 170** |
| LKL if it must also take the patterns now given to LLK | about 104 |

* Best use found: replace KKM by the three-direction search. It is needed for 6 patterns, and 36 days become about 5. **Total about 140 days, a gain of about 1.2x.**
* Dropping LLK as well does not pay. LKL then rises from 13 to about 104 days.
* The type LJL occurs twice in each of the last three patterns and is absent from the plan. It costs about 530 days, so it does not help.

The earlier figure of 468 days in README.md came from much smaller samples and its thread count was not recorded.

## 4. Checks

* The 2,938 patterns were enumerated twice with separate code.
* [control.py](patterns/control.py): at sides 4 and 5 the restricted search returned exactly the sets obtained by filtering full enumerations. Runs with a layer of 10 at side 5 were skipped.
* Types with a layer below 10 cannot be tested with Yu's program, whose catalogue starts at 10. A first run with them returned zeros and was discarded.

## 5. Verdict

The lemma is correct and new to this notebook, but it saves less than 2x. Excluding 80 stays at several months on this machine. Nothing here bears on 75.

    python3 a7/yu80/patterns/menu.py MMK,MKM,LML,MLL,MMJ,MJM,MLK,LMK,LLL,MKL,KMK,LMJ,LKL,MJL,MKK /tmp/p80.txt
