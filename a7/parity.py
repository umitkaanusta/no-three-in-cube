"""Rule out extensions of four color classes of the saved 74-point witness.

Run from the repository root with python -m a7.parity (requires OR-Tools).
"""
from itertools import combinations, product

from ortools.sat.python import cp_model

from model import grid_lines
from verify import check, load


def color(p):
    x, y, z = p
    return 4 * (x % 2) + 2 * (y % 2) + z % 2


def reflect(p):
    x, y, z = p
    return x, 6 - z, 6 - y


def extension(fixed, lines):
    """Decide if a legal set of at least 75 contains fixed. All other cells are optional."""
    free = set(product(range(7), repeat=3)) - fixed
    for line in lines:
        if len(fixed.intersection(line)) == 2:
            free.difference_update(line)

    model = cp_model.CpModel()
    take = {p: model.new_bool_var("") for p in sorted(free)}
    for line in lines:
        available = [take[p] for p in line if p in take]
        room = 2 - len(fixed.intersection(line))
        if len(available) > room:
            if room == 1:
                model.add_at_most_one(available)
            else:
                model.add(sum(available) <= room)
    model.add(sum(take.values()) >= 75 - len(fixed))
    solver = cp_model.CpSolver()
    solver.parameters.num_workers = 1
    status = solver.solve(model)
    if status == cp_model.INFEASIBLE:
        return None
    if status not in (cp_model.FEASIBLE, cp_model.OPTIMAL):
        raise RuntimeError(solver.status_name(status))
    result = fixed | {p for p, var in take.items() if solver.value(var)}
    if check(7, result) < 75:
        raise RuntimeError("Invalid extension")
    return sorted(result)


def main():
    n, witness = load("witnesses/n7_74_c05_ord2_ls.txt")
    if n != 7 or check(n, witness) != 74 or set(map(reflect, witness)) != set(witness):
        raise ValueError("Expected the reflection-symmetric 74-point witness")
    lines = grid_lines(7)
    if any(len(set(map(color, line))) != 2 for line in lines):
        raise ValueError("Unexpected line coloring")

    solved = set()
    cases = 0
    for classes in combinations(range(8), 4):
        fixed = frozenset(p for p in witness if color(p) in classes)
        cases += 1
        if frozenset(map(reflect, fixed)) in solved:
            continue
        points = extension(fixed, lines)
        if points is not None:
            print(points)
            raise SystemExit("Found a larger set")
        solved.add(fixed)
    print(f"{len(solved)} infeasible, {cases - len(solved)} by reflection.")
    print("Any set of 75 must omit witness points in at least five parity classes.")


if __name__ == "__main__":
    main()
