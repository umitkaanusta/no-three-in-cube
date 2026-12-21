"""Audit coverage of the local runs. Does not verify the search trees."""

import re
import sys
from pathlib import Path

root = Path("build/a7/upper84")


def result(file, prefix):
    if not file.exists() or not file.stat().st_size:
        return None
    line = file.read_text().strip()
    match = re.fullmatch(prefix + r" ([0-9]+) nodes 0 hits [0-9.]+s", line)
    if not match:
        raise ValueError((file, line[:200]))
    return int(match[1])


def audit():
    complete = True
    for m, label in [(14, "full"), (13, "thirteen")]:
        counts = [
            result(root / f"{label}{j}.log", f"DONE 84 {m} {j}") for j in range(4)
        ]
        print("M", m, counts)
        complete &= None not in counts
    expected = dict(
        tuple(map(int, line.split()))
        for line in (root / "expected").read_text().splitlines()
    )
    if sorted(expected) != list(range(200)) or sum(expected.values()) != 508462161:
        raise ValueError("unexpected root tally")
    finished = []
    for i, n in expected.items():
        stem = root / "uniform" / str(i)
        if not stem.with_suffix(".log").exists():
            continue
        row = stem.with_suffix(".log").read_text().strip()
        if not row:
            continue
        m = re.fullmatch(
            rf"DONE 7 12 shard {i}/200 canonical 59287 roots {n} nodes (\d+) hits 0 time [0-9.]+",
            row,
        )
        if not m:
            raise ValueError((i, row[:200]))
        depths = [
            line.split() for line in stem.with_suffix(".err").read_text().splitlines()
        ]
        if [r[:3] for r in depths] != [
            ["open", str(d), "nodes"] for d in range(6, -1, -1)
        ]:
            raise ValueError(("missing depths", i))
        if int(depths[0][3]) != n or sum(int(r[3]) for r in depths) != int(m[1]):
            raise ValueError(("bad node counts", i))
        finished.append((n, int(m[1])))
    print(
        "M 12",
        len(finished),
        "of 200 shards",
        sum(r for r, _ in finished),
        "roots",
        sum(k for _, k in finished),
        "nodes",
    )
    return complete and len(finished) == 200


if __name__ == "__main__":
    if not audit():
        print("Incomplete")
        sys.exit(1)
    print("Complete coverage in the supplied logs")
