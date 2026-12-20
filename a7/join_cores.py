"""Greedy irreducible sets of paired projection entries at 0123."""

from collections import Counter
from pathlib import Path
from a7.check_join import choices, search
from a7.profile_check import read


def core(pts):
    levels = (0, 1, 2, 3)
    D, E = [
        Counter((y, z) for x, y, z in pts if x in t) for t in (levels[:3], levels[1:])
    ]
    # Removing a site permits the empty assignment, which dominates all others.
    entries = sorted((y, z, D[y, z], E[y, z]) for y, z in D.keys() | E.keys())

    def fits(items):
        return search(sorted([choices(levels, *e) for e in items], key=len))

    assert not fits(entries)
    for e in entries[:]:
        trial = [t for t in entries if t != e]
        if not fits(trial):
            entries = trial
    return tuple(entries)


if __name__ == "__main__":
    cores = Counter(core(s) for _, s in read(Path("a7/profile_masks.txt")))
    print(
        "distinct",
        len(cores),
        "sizes",
        sorted(Counter(len(c) for c in cores.elements()).items()),
    )
    print("smallest", min(cores, key=len))
    print("most frequent", cores.most_common(1))
