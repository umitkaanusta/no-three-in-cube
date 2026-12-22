# When do slanted lines matter?

22 December 2026. **a(7) is still open and no bound changes.** A line is *slanted* if all three coordinates vary along it. A set is *plane-legal* if no line inside a coordinate plane holds three
of its points. Let π(n) be the largest plane-legal set in the n-cube, so π(n) ≥ a(n).

| n | a(n) | π(n) | Status of π(n) |
|---|---:|---:|---|
| 3 | 16 | **16** | hand proof below |
| 4 | 28 | **28** | one solver run (CP-SAT, optimal), not confirmed independently |
| 5 | 40 | ≥ 42 | explicit set, checked from scratch, 3 slanted triples |
| 7 | ≥ 74 | ≥ 76 | explicit set, checked from scratch, 44 slanted triples |

So slanted lines are irrelevant at sides 3 and 4 and first matter at side 5. The sets are in [planes_only.txt](axis/planes_only.txt).
A solver run also reported a plane-legal 79 at side 7, but that set was not saved, so it is not claimed here. a7/HANDOFF.md lists earlier search results of the same kind.

## A hand proof of a(3) ≤ 16 from planes in one direction

**Theorem 1.** Let 17 points be given in the 3-cube. Then some vertical line or some horizontal layer contains three collinear points.

*Proof.* Suppose not. A layer has at most 6 points, so the three layers hold 6, 6 and 5.

*Full layers.* A layer with 6 points has exactly one empty cell in each row and column, and an empty cell on each diagonal. Of the six ways to choose one cell per row and column, only the two diagonals of the square meet
both diagonals. So its empty cells are one of the two diagonals, and in particular its centre is empty.

*Vertical lines.* There are 10 empty cells and each of the 9 vertical lines has at least one. So one line has two and all others have one. The line through the layer centres has an empty cell in both full layers, so
it is that line, and every other line has exactly one empty cell. Then the two full layers have different empty corners, so one misses one diagonal and the other misses the other. Together they use up the empty cells of the centre
line and of all four corner lines.

*The third layer* therefore contains its centre and all four corners, and its diagonal has three points. Contradiction. ∎

This is shorter than the proof in [LOCAL.md](LOCAL.md) and uses only vertical lines and the lines of the horizontal layers.

## Consequence for a 75

* A proof for 75 cannot stop at coordinate planes, since 76 points are plane-legal.
* Sides 3 and 4 cannot show how slanted lines act. Side 5 is the first place to look. There, earlier searches with only the in-plane directions of step at most 2 and the space diagonals (1,1,1) found nothing above 40 (a7/HANDOFF.md,
  sampling), so the space diagonals may be the only slanted lines needed.
* At side 7 this is not so. The same notes record 75 points that respect all in-plane lines, (1,1,1) and (1,1,2). So a proof must also use (1,2,2) or steeper slanted lines, together with every in-plane class. The obstruction is spread
  over many directions.

Side 5 could thus have a proof with one slanted direction, and that proof would still not transfer to side 7.

Replay: `python3 a7/research/axis/planes_only.py`.
