"""Randomized search for legal orderings. A miss is inconclusive."""

import random
from multiprocessing import Pool
from a7.projected_lift import Counter, R, Path, example, lift, sites, triples


def probe(job):
    name, t, D, sizes, limit = job
    rng = random.Random(name)
    for attempt in range(1, limit + 1):
        r, c = rng.sample(R, 7), rng.sample(R, 7)
        M = Counter({(r[i], c[j]): n for (i, j), n in D.items()})
        if lift(t, M, sizes, seconds=0.25) == "yes":
            return name, attempt, r, c
    return name, 0, [], []


def jobs():
    pts = example()
    for t in triples:
        D = Counter((y, z) for x, y, z in pts if x in t)
        sizes = tuple(sum(a == x for a, y, z in pts) for x in t)
        yield "fake" + "".join(map(str, t)), t, D, sizes, 500
    for n in range(33, 26, -1):
        for i, line in enumerate(Path(f"build/a7/weave/m{n}").read_text().splitlines()):
            D = Counter(dict(zip(sites, map(int, "".join(line.split())))))
            sizes = tuple((n + j) // 3 for j in range(3))
            yield f"m{n}-{i}", (0, 1, 2), D, sizes, 500


if __name__ == "__main__":
    with Pool(6) as pool:
        for row in pool.imap_unordered(probe, jobs()):
            print(*row, flush=True)
