"""Construct a target-80 plan, then check it using a second enumeration."""

from collections import Counter
from itertools import combinations, combinations_with_replacement
from pathlib import Path

ROOT = Path("build/a7/yu80")
ABC = "0123456789JKLMN"
# Yu v1.0 table 1 with MLM prioritized to fit the group limit, then the three additional types.
TYPES = "MMM MLM MML MMK MKM LML MLL MMJ MJM LMK MLK MKL LLL LMJ KMK LLK KKM LJM LKL".split()
APS = [(i, d) for d in (1, 2, 3) for i in range(7 - 2 * d)]


def profiles():
    for cuts in combinations(range(17), 6):
        x = (-1, *cuts, 17)
        p = "".join(ABC[14 + a - b] for a, b in zip(x, x[1:]))
        if p <= p[::-1]:
            yield p


def make():
    rows = []
    for p in profiles():
        options = []
        for q in {p, p[::-1]}:
            for z, d in APS:
                t = q[z : z + 2 * d + 1 : d]
                if t in TYPES:
                    options.append((TYPES.index(t), d, z, q))
        index, d, z, q = min(options)
        rows.append(f"{TYPES[index]} {z} {d} {q}")
    return sorted(rows)


def verify(rows):
    # Independently distribute eleven unit deficits among seven heights.
    expected = set()
    for seq in combinations_with_replacement(range(7), 11):
        p = tuple(13 - seq.count(i) for i in range(7))
        expected.add(min(p, p[::-1]))
    assert len(expected) == 6216
    groups = Counter()
    extra = []
    for row in rows:
        t, z, d, s = row.split()
        z, d = int(z), int(d)
        p = tuple(ABC.index(v) for v in s)
        expected.remove(min(p, p[::-1]))
        assert d > 0 and z >= 0 and z + 2 * d < 7 and s[z : z + 2 * d + 1 : d] == t
        assert sum(ABC.index(v) for v in t) >= 35
        triples = {
            s[a] + s[b] + s[c]
            for a, b, c in combinations(range(7), 3)
            if a + c == 2 * b
        }
        assert ("MMM" in triples) == (t == "MMM")
        options = {q for v in triples for q in (v, v[::-1]) if q in TYPES}
        if not options.intersection(TYPES[:-3]):
            extra.append(options)
        groups[t, z, d] += 1
    assert not expected and len(extra) == 17
    print(
        "new types forced individually", sorted(q for q in TYPES[-3:] if {q} in extra)
    )
    for t in TYPES:
        gs = [(n + 127) // 128 for (u, z, d), n in groups.items() if t == u]
        assert 0 < sum(gs) <= 16
        print(t, sum(n for (u, z, d), n in groups.items() if t == u), sum(gs))


if __name__ == "__main__":
    rows = make()
    verify(rows)
    (ROOT / "p80.txt").write_text("\n".join(rows) + "\n")
