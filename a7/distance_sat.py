"""Independent CP-SAT check of a neighbourhood around the saved 74."""

from itertools import product
from ortools.sat.python import cp_model
from model import grid_lines
from verify import load, check
import sys


def solve(radius, gain, limit):
    n, pts = load("results/n7.txt")
    model = cp_model.CpModel()
    x = {p: model.new_bool_var("") for p in product(range(n), repeat=3)}
    for line in grid_lines(n):
        model.add(sum(x[p] for p in line) <= 2)
    model.add(sum(x.values()) == len(pts) + gain)
    shared = sum(x[p] for p in pts)
    model.add(shared >= len(pts) - radius)
    if not gain:
        model.add(shared < len(pts))
    s = cp_model.CpSolver()
    s.parameters.max_time_in_seconds = limit
    s.parameters.num_workers = 1
    status = s.solve(model)
    print(radius, gain, s.status_name(status), s.num_branches, s.wall_time, flush=True)
    if status in (cp_model.OPTIMAL, cp_model.FEASIBLE):
        result = [p for p in x if s.value(x[p])]
        assert check(n, result) == len(pts) + gain
        print(result)


if __name__ == "__main__":
    solve(*map(int, sys.argv[1:]))
