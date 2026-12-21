"""Shared archive of verified large sets at n=7, one canonical class per line.

    python3 a7/research/shared/archive.py add SOURCE FILE...   # FOUND/'#' logs or xyz-digit lines
    python3 a7/research/shared/archive.py stats

Archive: a7/research/shared/archive7.txt, lines 'size overlap74 source xyz xyz ...' in
canonical form (lexicographically least image under the 48 symmetries). Every set
is re-checked with verify.check before it is stored.
"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from canon import canon, images, max_overlap, ROOT  # noqa: E402
from sets import parse, points  # noqa: E402
from verify import check, load  # noqa: E402

N = 7
ARCH = HERE / "archive7.txt"


def read_any(path):
    out = []
    for line in open(path):
        t = line.split()
        if t and len(t) > 5 and all(len(x) == 3 and x.isdigit() for x in t[1:]):
            out.append([tuple(int(c) for c in x) for x in t[1:]])
    if out:
        return out
    got = [points(N, ids) for ids in parse(path)]
    if got:
        return got
    n, pts = load(path)
    assert n == N
    return [pts]


def load_archive():
    arch = {}
    if ARCH.exists():
        for line in open(ARCH):
            t = line.split()
            pts = tuple(tuple(int(c) for c in x) for x in t[3:])
            arch[pts] = line.rstrip("\n")
    return arch


def fmt(pts):
    return " ".join(f"{a}{b}{c}" for a, b, c in pts)


if __name__ == "__main__":
    cmd = sys.argv[1]
    arch = load_archive()
    if cmd == "add":
        src = sys.argv[2]
        _, w = load(str(ROOT / "results/n7.txt"))
        wim = images(N, w)
        new = 0
        for f in sys.argv[3:]:
            for pts in read_any(f):
                check(N, pts)
                c = canon(N, pts)
                if c not in arch:
                    arch[c] = f"{len(c)} {max_overlap(N, c, wim)} {src} {fmt(c)}"
                    new += 1
        with open(ARCH, "w") as fo:
            for c, line in sorted(arch.items(), key=lambda t: (-len(t[0]), t[0])):
                fo.write(line + "\n")
        print(f"added {new} new classes; archive has {len(arch)}")
    elif cmd == "stats":
        from collections import Counter
        print(Counter((len(c), line.split()[2]) for c, line in arch.items()))
