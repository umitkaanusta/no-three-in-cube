"""Exact exchange neighbourhoods of archived classes with distance.cpp.

    python3 a7/research/patterns/neigh.py KMAX GAIN [first last]
    python3 a7/research/patterns/neigh.py KMAX GAIN new [part parts]   # classes not yet swept

For archive classes first..last (line indices of archive7.txt), test every
exchange deleting k old points and adding k+GAIN new ones, k=1..KMAX.
A HIT is reconstructed and checked with verify.py before it is reported.
Log: build/a7/research/patterns/neigh-GAIN.log (one line per class and k).
"""
import sys
import time
from itertools import product, combinations
from pathlib import Path
from subprocess import run
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "a7/research/shared"))
from model import grid_lines  # noqa: E402
from verify import check, collinear  # noqa: E402
from archive import load_archive  # noqa: E402

N = 7
B = ROOT / "build/a7/research/patterns"
LINES = grid_lines(N)


def problem(w):
    pts = list(w) + sorted(set(product(range(N), repeat=3)) - set(w))
    idx = {p: i for i, p in enumerate(pts)}
    rows = [[len(w), len(pts) - len(w), len(LINES)]]
    rows.extend([len(line), *(idx[p] for p in line)] for line in LINES)
    return pts, "".join(" ".join(map(str, r)) + "\n" for r in rows)


def repair(w, new):
    """Largest subset of w legal together with new (brute force over conflicting old points)."""
    w = list(w)
    bad = set()
    allp = w + new
    for a, b, c in combinations(allp, 3):
        if collinear(a, b, c) and any(x in new for x in (a, b, c)):
            bad.update(x for x in (a, b, c) if x not in new)
    bad = sorted(bad)
    keep0 = [p for p in w if p not in bad]
    for r in range(len(bad) + 1):
        for drop in combinations(bad, r):
            cand = keep0 + [p for p in bad if p not in drop] + new
            try:
                check(N, cand)
                return cand
            except ValueError:
                pass


if __name__ == "__main__":
    kmax, gain = int(sys.argv[1]), int(sys.argv[2])
    arch = list(load_archive().items())
    import os
    if os.environ.get("SEEDS"):  # archive-format file of other seed classes; SIZE= filters by size
        arch = []
        for line in open(os.environ["SEEDS"]):
            t = line.split()
            if os.environ.get("SIZE") and t[0] != os.environ["SIZE"]:
                continue
            arch.append((tuple(tuple(int(c) for c in x) for x in t[3:]), line.rstrip("\n")))
    tag = os.environ.get("TAG", "")
    if len(sys.argv) > 3 and sys.argv[3] == "new":
        # classes not yet swept to kmax: keyed by canonical point string in the done file
        done_path = B / f"neigh-done-{gain}-{kmax}{tag}.txt"
        done = set(open(done_path).read().split("\n")) if done_path.exists() else set()
        todo = [i for i, (w, _) in enumerate(arch) if " ".join(f"{a}{b}{c}" for a, b, c in w) not in done]
        part, parts = (int(sys.argv[4]), int(sys.argv[5])) if len(sys.argv) > 5 else (0, 1)
        idx = todo[part::parts]
    else:
        lo, hi = (int(sys.argv[3]), int(sys.argv[4])) if len(sys.argv) > 4 else (0, len(arch))
        idx = range(lo, min(hi, len(arch)))
        done_path = None
    log = open(B / f"neigh-{gain}{tag}.log", "a")
    for i in idx:
        w, line = arch[i]
        pts, prob = problem(w)
        for k in range(1, kmax + 1):
            t = time.time()
            out = run([str(B / "distance"), str(k), str(gain)], input=prob, capture_output=True, text=True).stdout
            dt = time.time() - t
            last = out.strip().splitlines()[-1]
            msg = f"class {i} size {len(w)} ov {line.split()[1]} k {k} gain {gain} {last} t {dt:.1f}"
            for h in out.splitlines():
                if h.startswith("HIT"):
                    new = [pts[len(w) + int(x)] for x in h.split()[1:]]
                    s = repair(w, new)
                    msg += f" VERIFIED {len(s)} " + " ".join(f"{a}{b}{c}" for a, b, c in sorted(s))
            print(msg, flush=True)
            log.write(msg + "\n"); log.flush()
            if "VERIFIED" in msg:
                break
        if done_path is not None:
            with open(done_path, "a") as f:
                f.write(" ".join(f"{a}{b}{c}" for a, b, c in w) + "\n")
