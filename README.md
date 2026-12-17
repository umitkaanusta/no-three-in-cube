# 117 points in the 9 × 9 × 9 grid, no three in line

Take a 9 × 9 × 9 cube of points. Choose as many as you can so that no three lie on a straight line, in any
direction. This repository gives a choice of 117. The best we found published before it was 116.

In the notation of [OEIS A399138](https://oeis.org/A399138), **a(9) ≥ 117**.

| n | best published bound we found | this repository | symmetry of our witness | status |
|---|---|---|---|---|
| 7 | 74 | 74 | order 2 | ties the record |
| 8 | 94 | 94 | order 4 | ties the record |
| 9 | 116 | **117** | order 2 | **new, as far as we know** |
| 10 | 138 | 138 | order 6 | ties the record |
| 11 | 164 | 164 | order 12 | ties the record |
| 12 | none found | 194 | order 12 | no earlier bound to compare with |

These are lower bounds. We do not show that 117 is the most possible, and we do not know whether it is.

## Verify

    python3 verify.py witnesses/*.txt

This tests every triple of points with exact integer arithmetic. It uses only the Python standard library and shares no
code with the search. In a witness file, lines starting with `#` say where it came from, the next line is n, and each
line after that is one point `x y z`, counted from 0.

The result is also proved in Lean 4, in `lean/NoThreeInCube.lean`:

    cd lean && lean NoThreeInCube.lean

The theorem `a9_ge_117` says that there are 117 distinct points in the grid, no three of them collinear. "Collinear" is
defined in the file by a zero cross product. The proof uses no Mathlib, no `sorry` and no `native_decide`, and depends
only on Lean's standard axioms (`propext`, `Classical.choice`, `Quot.sound`). With Lean 4.24.0 it took 42 seconds and
about 8 GB of memory on an Apple M4 Pro. The other sizes are checked by `verify.py` only.

## How it was found

We required each configuration to be symmetric, so that choosing one point chooses its mirror images or rotations too.
This shrinks the search. The cube has 48 symmetries, and their subgroups fall into 33 classes; at n = 9 we
tried nine of them, mostly the small ones.

Within a class the program adds a point with its images, removes whatever now blocks it, and repeats. It sometimes
accepts a loss, so as not to get stuck. This is simulated annealing.

The 117 points have one symmetry besides the identity: the mirror that sends (x, y, z) to (x, 8 − z, 8 − y). The run
that found them took 102 seconds on one core of an Apple M4 Pro. A second run in the same class, with a different seed, stopped at 115 after
two minutes, so expect to need several tries.

## Work we relied on

The problem, the earlier records and the idea of searching by symmetry are other people's.

- **Aleksei Kudriashov** created the OEIS entry and published the bounds we measured ourselves against for n = 8 to 11,
  including 116 at n = 9: [a399138-witnesses](https://github.com/iwasborninbali/a399138-witnesses),
  [arXiv:2609.25133](https://arxiv.org/abs/2609.25133). He searched all 33 symmetry classes with an exact solver before
  we did. The layout of this repository follows his.
- **henryl-nance** also published 116 at n = 9, by a symmetric search:
  [no-three-in-line-3d](https://github.com/henryl-nance/no-three-in-line-3d).
- **Naoto Nishida**, [arXiv:2612.00585](https://arxiv.org/abs/2612.00585), gives 74 points at n = 7, found with a
  diagonal mirror symmetry. We tuned our search until it matched that result. Our 117 points have the same kind of
  symmetry. OEIS credits a(7) ≥ 74 to **Zihan Zhuang**.
- **Attila Pór and David Wood**, *No-Three-in-Line-in-3D*, Algorithmica 47 (2007), 481–488, proved that the maximum
  grows like n². We cite this from the sources above and have not read the paper itself.
- **Lee Jaewoo**, [A399138-upper-bounds](https://github.com/jaewoolee013/A399138-upper-bounds), checked point sets for
  n = 7 and 8 in Lean before we did so for n = 9.

We wrote our own code and copied no one's points.

## What we have not done

- No one outside this project has checked the result.
- We searched the web, GitHub and OEIS on 17 December 2026. Someone may have found 117 where we did not look.
- The result has not been submitted to OEIS.

## Files

- `witnesses/`: the configurations. `c05_ord2` means symmetry class 5, of order 2, in the numbering of `model.py`,
  which is not Kudriashov's numbering.
- `verify.py`: the checker.
- `lean/`: the Lean proof. `gen_lean.py` writes it from the witness file and `lean/template.lean`.
- `ls.c`, `model.py`, `run.py`: the search. `export.py` writes the witness files.

To search again: `python3 run.py 9 --classes 5 --secs 120 --seeds 8`. It needs macOS or Linux and `clang`.

## Provenance

Claude (Anthropic) wrote the code, ran the search and drafted this text, at the direction of Umit Kaan Usta.
