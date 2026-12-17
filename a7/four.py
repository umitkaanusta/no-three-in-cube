"""Check whether four entire rows can realize the saved triple moments."""

from itertools import combinations, product
import numpy as np
from scipy.optimize import linprog
from scipy.sparse import csc_matrix, eye, hstack
from a7.check_triples import B, K, N, WHERE

STATES = [()] + [(i,) for i in range(7)] + list(combinations(range(7), 2))


def boards(heights):
    """Enumerate four legal row states and quotient by the two reflections."""
    assert all(a + b == 6 for a, b in zip(heights, heights[::-1]))
    mirror = np.array([STATES.index(tuple(6 - z for z in s[::-1])) for s in STATES])
    rows = np.indices((29,) * 4, dtype=np.int32).reshape(4, -1)
    for i, j, k in combinations(range(4), 3):
        a, b, c = heights[i], heights[j], heights[k]
        valid = np.array(
            [
                not any(
                    (c - a) * (y - x) == (b - a) * (z - x)
                    for x, y, z in product(u, v, w)
                )
                for u, v, w in product(STATES, repeat=3)
            ]
        ).reshape((29,) * 3)
        rows = rows[:, valid[rows[i], rows[j], rows[k]]]
    total = rows.shape[1]
    weights = 29 ** np.arange(4)
    ids = weights @ rows
    images = [weights @ m for m in (rows[::-1], mirror[rows], mirror[rows[::-1]])]
    rows = rows[:, ids <= np.minimum.reduce(images)]
    print(heights, total, "boards", rows.shape[1], "orbits", flush=True)
    for states in rows.T:
        yield tuple(7 * i + z for i, s in enumerate(states) for z in STATES[s])


def model(heights):
    # One column per orbit. Each coefficient is the number of monomials
    # from the corresponding orbit present on this board.
    group = [
        np.arange(28).reshape(4, 7)[::u, ::v].ravel().tolist()
        for u, v in product((1, -1), repeat=2)
    ]
    mapping = {}
    terms = []
    for n in range(4):
        for cells in combinations(range(28), n):
            if cells in mapping:
                continue
            orbit = {tuple(sorted(g[i] for i in cells)) for g in group}
            mapping.update((item, len(terms)) for item in orbit)
            terms.append(orbit)
    offsets = [0]
    from array import array

    indices = array("i")
    for points in boards(heights):
        for n in range(4):
            indices.extend(map(mapping.__getitem__, combinations(points, n)))
        offsets.append(len(indices))
    matrix = csc_matrix(
        (np.ones(len(indices)), np.asarray(indices), np.asarray(offsets)),
        shape=(len(terms), len(offsets) - 1),
    )
    matrix.sum_duplicates()
    return matrix, terms


def target(heights, x, terms, r, t):
    cells = [49 * x + 7 * y + z for y in heights for z in range(7)]

    def value(term):
        pts = tuple(cells[i] for i in term)
        if len(pts) == 0:
            return 1.0
        if len(pts) == 1:
            return K / N
        if len(pts) == 2:
            return K / N * r[pts]
        i, j, k = pts
        a, g = WHERE[i]
        return K / N * t[a, g[j], g[k]]

    return np.array([sum(value(term) for term in orbit) for orbit in terms])


def solve(matrix, b):
    # Phase I with a small initial subset of boards. A positive residual
    # only separates the target once all omitted columns have been priced.
    n, m = matrix.shape
    ids = np.random.default_rng(42).choice(m, min(4000, m), replace=False)
    for iteration in range(80):
        a = hstack((matrix[:, ids], eye(n), -eye(n)), format="csc")
        sol = linprog(
            np.r_[np.zeros(len(ids)), np.ones(2 * n)],
            A_eq=a,
            b_eq=b,
            method="highs",
            options={"primal_feasibility_tolerance": 1e-8},
        )
        if not sol.success:
            raise RuntimeError(sol.message)
        y = sol.eqlin.marginals
        scores = matrix.T @ y
        print(
            "iteration",
            iteration,
            "columns",
            len(ids),
            "error",
            sol.fun,
            "pricing",
            scores.max(),
            flush=True,
        )
        if sol.fun < 1e-7:
            residual = matrix[:, ids] @ sol.x[: len(ids)] - b
            print("max residual", abs(residual).max(), flush=True)
            return
        scores[ids] = -np.inf
        add = np.flatnonzero(scores > 1e-7)
        if not len(add):
            print("separating candidate", b @ y, flush=True)
            np.save("build/a7/separator.npy", y)
            return
        ids = np.r_[ids, add[np.argsort(scores[add])[-1500:]]]
    raise RuntimeError("iteration limit")


if __name__ == "__main__":
    with np.load("build/a7/triples.npz", allow_pickle=False) as data:
        r, t = data["r"] / B, data["t"] / B
    heights = (0, 2, 4, 6)
    matrix, terms = model(heights)
    solve(matrix, target(heights, 3, terms, r, t))
