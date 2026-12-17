#!/usr/bin/env python3
"""Search for large sets with no three in line, one kind of symmetry at a time.

    python3 run.py N [--secs S] [--classes 5,18] [--seeds K] [--jobs J]

Every set found is checked. The best for each N is kept in results/nN.txt.
"""
import argparse
import os
import re
import resource
import subprocess
import time
from concurrent.futures import ThreadPoolExecutor

from model import reduced_problem, subgroup_classes
from verify import check, load

ROOT = os.path.dirname(os.path.abspath(__file__))
SOURCE = f"{ROOT}/ls.c"
PROGRAM = f"{ROOT}/build/ls"
MIN_BATTERY_PERCENT = 30


def parse_args():
    p = argparse.ArgumentParser(description=__doc__,
                                formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("n", type=int, help="side of the cube")
    p.add_argument("--secs", type=float, default=20, help="seconds per run")
    p.add_argument("--jobs", type=int, default=6, help="runs at the same time")
    p.add_argument("--classes", help="symmetry class numbers, e.g. 5,18 (default: all 33)")
    p.add_argument("--seeds", type=int, default=1, help="runs per class")
    p.add_argument("--seed0", type=int, default=1, help="first seed")
    p.add_argument("--temp", type=float, default=0.55,
                   help="how readily the search accepts a loss")
    p.add_argument("--force", action="store_true", help="run even on low battery")
    return p.parse_args()


def battery_low():
    """True on a Mac that is unplugged and nearly empty."""
    try:
        status = subprocess.run(["pmset", "-g", "batt"], capture_output=True, text=True).stdout
    except FileNotFoundError:
        return False
    percent = re.search(r"(\d+)%", status)
    return ("Battery Power" in status and percent is not None
            and int(percent[1]) < MIN_BATTERY_PERCENT)


def compile_search():
    os.makedirs(f"{ROOT}/build", exist_ok=True)
    if not os.path.exists(PROGRAM) or os.path.getmtime(PROGRAM) < os.path.getmtime(SOURCE):
        subprocess.run(["clang", "-O3", "-mcpu=native", "-o", PROGRAM, SOURCE, "-lm"], check=True)


def write_problem(path, orbits, constraints):
    """Write the reduced problem in the format described at the top of ls.c."""
    with open(path, "w") as f:
        print(len(orbits), len(constraints), file=f)
        print(*(len(orbit) for orbit in orbits), file=f)
        for constraint in constraints:
            print(len(constraint), *(x for pair in constraint for x in pair), file=f)


def write_points(path, n, points):
    with open(path, "w") as f:
        print(n, file=f)
        for point in sorted(points):
            print(*point, file=f)


def search(problem_path, orbits, seconds, seed, temperature):
    """Run the C program once. Returns (points, seconds taken to reach them)."""
    command = ["nice", "-n", "10", PROGRAM, problem_path, str(seconds), str(seed), str(temperature)]
    output = subprocess.run(command, capture_output=True, text=True, check=True).stdout
    summary, chosen = output.split("\n")[:2]
    points = [point for o in chosen.split() for point in orbits[int(o)]]
    return points, float(summary.split()[1])


def main():
    args = parse_args()
    started = time.time()
    compile_search()

    groups = subgroup_classes()
    classes = [int(c) for c in args.classes.split(",")] if args.classes else range(len(groups))

    problems = {}
    for c in classes:
        orbits, constraints = reduced_problem(args.n, groups[c])
        path = f"{ROOT}/build/p{args.n}_{c}.txt"
        write_problem(path, orbits, constraints)
        problems[c] = path, orbits

    def run_one(job):
        c, seed = job
        if battery_low() and not args.force:
            return c, None
        path, orbits = problems[c]
        # Bigger groups have bigger orbits, so a typical loss is bigger too.
        temperature = args.temp * max(1, len(groups[c]) * 0.6)
        points, seconds = search(path, orbits, args.secs, seed, temperature)
        check(args.n, points)
        return c, (points, seconds)

    os.makedirs(f"{ROOT}/results", exist_ok=True)
    best_path = f"{ROOT}/results/n{args.n}.txt"
    best = check(*load(best_path)) if os.path.exists(best_path) else 0
    sizes, skipped = {}, 0
    jobs = [(c, args.seed0 + i) for i in range(args.seeds) for c in classes]

    with ThreadPoolExecutor(args.jobs) as pool:
        for c, result in pool.map(run_one, jobs):
            if result is None:
                skipped += 1
                continue
            points, seconds = result
            sizes.setdefault(c, []).append(len(points))
            if len(points) > best:
                best = len(points)
                write_points(best_path, args.n, points)
                print(f"NEW BEST n={args.n}: {best} class={c} order={len(groups[c])} "
                      f"at {seconds:.0f}s", flush=True)

    for c, found in sorted(sizes.items(), key=lambda item: -max(item[1])):
        print(f"class {c:2d} order {len(groups[c]):2d} max {max(found)} "
              f"runs {sorted(found, reverse=True)[:10]}")
    if skipped:
        print(f"SKIPPED {skipped} runs: battery below {MIN_BATTERY_PERCENT}%")
    cpu_minutes = resource.getrusage(resource.RUSAGE_CHILDREN).ru_utime / 60
    print(f"usage: wall {time.time() - started:.0f}s, cpu {cpu_minutes:.1f} min")


if __name__ == "__main__":
    main()
