"""Independent cross-check of neigh.py with exchange.cpp + check_exchange.py.

    .venv/bin/python a7/research/patterns/neigh_check.py KMAX first last
Uses the secant relaxation (a7/exchange.cpp) and exhaustive residual tests
(a7/check_exchange.run), which share no search code with distance.cpp.
"""
import sys
import tempfile
import time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "a7/research/shared"))
from a7.check_exchange import run  # noqa: E402
from archive import load_archive  # noqa: E402

if __name__ == "__main__":
    kmax, lo, hi = map(int, sys.argv[1:4])
    arch = list(load_archive().items())
    exe = str(ROOT / "build/a7/research/patterns/exchanges")
    for i in range(lo, hi):
        w, line = arch[i]
        with tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False) as f:
            f.write("7\n" + "".join("%d %d %d\n" % p for p in w))
        for k in range(1, kmax + 1):
            t = time.time()
            res = run(f.name, k, 1, exe)
            print(f"CHECK class {i} ov {line.split()[1]} k {k} solutions {len(res)} t {time.time()-t:.1f}", flush=True)
