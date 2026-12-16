#!/usr/bin/env python3
"""run.py N --secs S [--jobs J] [--classes 0,1,..] [--seeds K] [--temp T]
Runs the local search over symmetry classes, verifies and saves improvements."""
import argparse, os, re, resource, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
from model import subgroup_classes, reduced
from verify import check, load
ROOT = os.path.dirname(os.path.abspath(__file__))

def battery_low(limit=30):
    try:
        o = subprocess.run(["pmset", "-g", "batt"], capture_output=True, text=True).stdout
    except FileNotFoundError:
        return False
    m = re.search(r"(\d+)%", o)
    return "Battery Power" in o and bool(m) and int(m[1]) < limit

def main():
    a = argparse.ArgumentParser()
    a.add_argument("n", type=int); a.add_argument("--secs", type=float, default=20)
    a.add_argument("--jobs", type=int, default=6); a.add_argument("--classes")
    a.add_argument("--seeds", type=int, default=1); a.add_argument("--seed0", type=int, default=1)
    a.add_argument("--temp", type=float, default=0.25)
    a.add_argument("--force", action="store_true", help="ignore low battery")
    a = a.parse_args()
    exe = f"{ROOT}/build/ls"
    if not os.path.exists(exe) or os.path.getmtime(exe) < os.path.getmtime(f"{ROOT}/ls.c"):
        subprocess.run(["clang", "-O3", "-mcpu=native", "-o", exe, f"{ROOT}/ls.c", "-lm"], check=True)
    G = subgroup_classes()
    ids = [int(x) for x in a.classes.split(",")] if a.classes else range(len(G))
    P = {}
    for c in ids:
        orb, cons = reduced(a.n, G[c])
        f = f"{ROOT}/build/p{a.n}_{c}.txt"
        with open(f, "w") as h:
            print(len(orb), len(cons), file=h)
            print(*map(len, orb), file=h)
            for k in cons:
                print(len(k), *(x for e in k for x in e), file=h)
        P[c] = (f, orb)
    out = f"{ROOT}/results/n{a.n}.txt"
    best = [check(*load(out)) if os.path.exists(out) else 0]
    tally = {}
    t0 = time.time()
    def job(cs):
        c, sd = cs
        if battery_low() and not a.force:
            return c, None
        f, orb = P[c]
        # temperature scales with typical orbit size
        T = a.temp * max(1, len(G[c]) * 0.6)
        r = subprocess.run(["nice", "-n", "10", exe, f, str(a.secs), str(sd), str(T)],
                           capture_output=True, text=True, check=True).stdout.split("\n")
        pts = [p for i in r[1].split() for p in orb[int(i)]]
        return c, (check(a.n, pts), float(r[0].split()[1]), int(r[0].split()[2]), pts)
    skipped = 0
    with ThreadPoolExecutor(a.jobs) as ex:
        for c, r in ex.map(job, [(c, a.seed0 + s) for s in range(a.seeds) for c in ids]):
            if r is None:
                skipped += 1; continue
            tally.setdefault(c, []).append(r[0])
            if r[0] > best[0]:
                best[0] = r[0]
                with open(out, "w") as h:
                    print(a.n, file=h)
                    for p in sorted(r[3]): print(*p, file=h)
                print(f"NEW BEST n={a.n}: {r[0]} class={c} order={len(G[c])} at {r[1]:.0f}s", flush=True)
    for c, v in sorted(tally.items(), key=lambda t: -max(t[1])):
        print(f"class {c:2d} order {len(G[c]):2d} max {max(v)} runs {sorted(v, reverse=True)[:10]}")
    if skipped: print(f"SKIPPED {skipped} runs: battery below 30%")
    cpu = resource.getrusage(resource.RUSAGE_CHILDREN).ru_utime
    print(f"usage: wall {time.time()-t0:.0f}s, cpu {cpu/60:.1f} min")
main()
