"""Upper bound on extensions of a legal side-six corner, before checking new pairs."""

from collections import Counter, defaultdict
from itertools import combinations, product
from pathlib import Path
import sys

from model import grid_lines
from verify import check

root = Path("build/a7/six")


def read(k):
    assert 61 <= k <= 65
    for m, j in product((11, 12), range(3)):
        data = (root / f"s{k}-{m}-{j}").read_text().splitlines()
        end = data.pop().split()
        assert end[:4] == ["DONE", str(k), str(m), str(j)] and int(end[6]) == len(data)
        for row in data:
            tag, *coords = row.split()
            pts = tuple(tuple(map(int, v)) for v in coords)
            assert tag == "SET" and len(pts) == k
            yield pts


def inspect(k):
    # Put the corner in 1..6 of an 8-cube. Choose 0 or 7 independently
    # on the three axes. A coordinate permutation just permutes these choices.
    touch = defaultdict(int)
    count = 0
    for line in grid_lines(8):
        if sum(0 < min(p) and max(p) < 7 for p in line) < 2:
            continue
        if all(0 < min(p) and max(p) < 7 for p in line):
            continue
        for p in line:
            touch[p] |= 1 << count
        count += 1
    faces = list(product((0, 7), repeat=3))
    shell = {}
    for p in product(range(8), repeat=3):
        if min(p) > 0 and max(p) < 7:
            continue
        shell[p] = [
            i
            for i, face in enumerate(faces)
            if all(0 < a < 7 or a == b for a, b in zip(p, face))
        ]
    assert len(shell) == 296 and sum(map(len, shell.values())) == 8 * 127
    stats = Counter()
    best = ()
    for s in read(k):
        pts = [(x + 1, y + 1, z + 1) for x, y, z in s]
        once = twice = 0
        for p in pts:
            twice |= once & touch[p]
            once |= touch[p]
        free = [[] for _ in faces]
        for p, indices in shell.items():
            if not (touch[p] & twice):
                for i in indices:
                    free[i].append(p)
        for i, options in enumerate(free):
            stats[len(options)] += 1
            for size in range(len(options), len(best) - k, -1):
                if size < 0:
                    break
                for extra in combinations(options, size):
                    result = [
                        tuple(a - int(b == 7) for a, b in zip(p, faces[i]))
                        for p in pts + list(extra)
                    ]
                    try:
                        check(7, result)
                    except ValueError:
                        continue
                    best = result
                    break
                if len(best) >= k + size:
                    break
    print(
        k,
        "roots",
        sum(stats.values()) // 8,
        "free",
        sorted(stats.items()),
        "maximum",
        len(best),
        flush=True,
    )
    if best:
        (root / f"extended{k}.txt").write_text(
            "7\n" + "".join("%d %d %d\n" % p for p in best)
        )
    return stats


if __name__ == "__main__":
    for arg in sys.argv[1:]:
        inspect(int(arg))
