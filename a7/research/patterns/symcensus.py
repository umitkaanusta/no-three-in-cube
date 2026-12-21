"""Heuristic census of large g-invariant legal sets (seeds for near-symmetric 75 search).

    build/a7/research/venv/bin/python a7/research/patterns/symcensus.py CASE MINSIZE SECONDS SEED OUT

CASE 1..6 are the representatives of the six symmetry cases (a7/test_dense.py order).
Repeated CP-SAT solves on the orbit-reduced problem (model.reduced_problem) with random
tie-break weights and a size floor. Every solution of size >= MINSIZE is expanded to
points, checked with verify.check and appended to OUT as a '#'-line of point indices.
"""
import random
import sys
import time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from model import reduced_problem, generated_by  # noqa: E402
from verify import check  # noqa: E402
from ortools.sat.python import cp_model  # noqa: E402

REPS = [((0, 1, 2), (-1, -1, -1)), ((0, 1, 2), (-1, -1, 1)), ((0, 1, 2), (-1, 1, 1)),
        ((0, 2, 1), (-1, 1, 1)), ((1, 0, 2), (1, 1, 1)), ((1, 2, 0), (1, 1, 1))]
N = 7

if __name__ == "__main__":
    case, minsize, secs, seed, out = int(sys.argv[1]), int(sys.argv[2]), float(sys.argv[3]), int(sys.argv[4]), sys.argv[5]
    group = generated_by([REPS[case - 1]])
    orbits, cons = reduced_problem(N, group)
    rng = random.Random(seed)
    seen = set()
    t0 = time.time()
    while time.time() - t0 < secs:
        m = cp_model.CpModel()
        x = [m.NewBoolVar(f"o{i}") for i in range(len(orbits))]
        for c in cons:
            m.Add(sum(k * x[o] for o, k in c) <= 2)
        size = sum(len(orbits[i]) * x[i] for i in range(len(orbits)))
        m.Add(size >= minsize)
        # random objective: size dominates, random weights diversify
        m.Maximize(sum((1000 * len(orbits[i]) + rng.randrange(400)) * x[i] for i in range(len(orbits))))
        # forbid previously found solutions (no-good on the exact orbit set)
        for s in list(seen)[-200:]:
            m.AddBoolOr([x[i].Not() for i in s] + [x[i] for i in range(len(orbits)) if i not in s])
        solver = cp_model.CpSolver()
        solver.parameters.max_time_in_seconds = min(60.0, secs - (time.time() - t0) + 1)
        solver.parameters.num_workers = 1
        solver.parameters.random_seed = rng.randrange(1 << 30)
        st = solver.Solve(m)
        if st not in (cp_model.OPTIMAL, cp_model.FEASIBLE):
            print(f"case {case}: no solution >= {minsize} found in this round ({solver.StatusName(st)})", flush=True)
            continue
        sol = frozenset(i for i in range(len(orbits)) if solver.Value(x[i]))
        seen.add(sol)
        pts = sorted(p for i in sol for p in orbits[i])
        check(N, pts)
        with open(out, "a") as f:
            f.write("# " + " ".join(str(a * 49 + b * 7 + c) for a, b, c in pts) + "\n")
        print(f"case {case} size {len(pts)} t {time.time() - t0:.0f}", flush=True)
