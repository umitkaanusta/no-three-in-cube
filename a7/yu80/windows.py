"""Classify dense triples of heights in all possible 75-point profiles."""

from collections import Counter
from itertools import combinations, combinations_with_replacement, permutations
from math import gcd


def profiles(total, n):
    if n == 1:
        if 0 <= total <= 14:
            yield (total,)
        return
    for x in range(max(0, total - 14 * (n - 1)), min(14, total) + 1):
        for p in profiles(total - x, n - 1):
            yield (x,) + p


def main():
    triples = sorted(
        ((k - i) // gcd(j - i, k - j), i, j, k) for i, j, k in combinations(range(7), 3)
    )
    counts = Counter()
    exceptions = set()
    for p in profiles(75, 7):
        if p > p[::-1]:
            continue
        assert max(p[i] + p[j] + p[k] for span, i, j, k in triples if span == 2) >= 33
        best = next(
            span
            for span, i, j, k in triples
            if min(p[i], p[j], p[k]) >= 10 and p[i] + p[j] + p[k] >= 33
        )
        counts[max(p), best] += 1
        if best > 2:
            exceptions.add(p)
    for m in range(11, 15):
        print(m, [counts[m, s] for s in range(2, 7)])
    # Independent enumeration by sorted sizes and distinct orderings.
    other = set()
    labelled = 0
    for sizes in combinations_with_replacement(range(15), 7):
        if sum(sizes) != 75:
            continue
        for q in set(permutations(sizes)):
            labelled += 1
            good = False
            for a, c in combinations(range(7), 2):
                if (a + c) % 2:
                    continue
                t = q[a], q[(a + c) // 2], q[c]
                if min(t) >= 10 and sum(t) >= 33:
                    good = True
                    break
            if not good:
                assert sum(sizes[-3:]) >= 36 and sizes[-3] >= 10
                other.add(min(q, q[::-1]))
    assert labelled == 453999 and other == exceptions
    print("profiles", sum(counts.values()), "exceptions", len(other))
    print(
        "top three totals", sorted(Counter(sum(sorted(q)[-3:]) for q in other).items())
    )
    capped = [q for q in other if max(q) <= 13]
    top = Counter(tuple(sorted(q, reverse=True)[:3]) for q in capped)
    assert len(capped) == 1110 and min(t[-1] for t in top) == 11
    print("ceiling 13 exceptions", sorted(top.items()))
    # Prefer the smallest reduced span, reflecting the heights if needed.
    ratios = Counter()
    for q in capped:
        if q.count(13) < 3:
            continue
        spans = []
        for i, j, k in combinations([i for i, n in enumerate(q) if n == 13], 3):
            a, b = sorted((j - i, k - j))
            g = gcd(a, b)
            spans.append(((a + b) // g, a // g, b // g))
        _, a, b = min(spans)
        ratios[a, b] += 1
    assert sum(ratios.values()) == 471 and (1, 1) not in ratios
    print("13-board gap ratios", sorted(ratios.items()))
    print("tight example", min(q for q in other if max(q) == 12))


if __name__ == "__main__":
    main()
