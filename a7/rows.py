"""Numerical marginal consistency pilot on three equally spaced rows.

Run after generating build/a7/triples.npz. Requires NumPy and SciPy.
"""

from itertools import combinations, product

import numpy as np
from scipy.optimize import linprog
from scipy.sparse import csr_matrix

from a7.check_triples import B, K, N, WHERE


def catalogue():
    states = list(combinations(range(7), 2)) + [(i,) for i in range(7)] + [()]
    rows = np.array([[int(i in state) for i in range(7)] for state in states])
    return np.array(
        [
            np.concatenate((rows[i], rows[j], rows[k]))
            for i, j, k in product(range(29), repeat=3)
            if not any(
                a + c == 2 * b for a in states[i] for b in states[j] for c in states[k]
            )
        ]
    )


def model():
    # All tested row triples are centered. Reflecting either coordinate
    # preserves both the three rows and the proposed moments.
    sym = [
        np.arange(21).reshape(3, 7)[::u, ::v].ravel()
        for u, v in product([1, -1], repeat=2)
    ]
    terms = [
        a
        for z in range(4)
        for a in combinations(range(21), z)
        if a == min(tuple(sorted(g[list(a)])) for g in sym)
    ]
    idx = np.array([a + (21,) * (3 - len(a)) for a in terms], dtype=int)
    boards = catalogue()
    bits = 2 ** np.arange(21)
    boards = boards[
        (boards @ bits) == np.min([boards[:, g] @ bits for g in sym], axis=0)
    ]

    def values(x):
        y = np.column_stack((x, np.ones(len(x))))
        return y[:, idx[:, 0]] * y[:, idx[:, 1]] * y[:, idx[:, 2]]

    return terms, csr_matrix(sum(values(boards[:, g]) for g in sym).T / 4)


def rhs(terms, r, t, x, step):
    points = [x * 49 + 7 * y + z for y in [3 - step, 3, 3 + step] for z in range(7)]
    for a in terms:
        subset = tuple(points[i] for i in a)
        if not a:
            yield 1
        elif len(a) == 1:
            yield K / N
        elif len(a) == 2:
            yield K / N * r[subset]
        else:
            i, j, k = subset
            b, g = WHERE[i]
            yield K / N * t[b, g[j], g[k]]


def main():
    with np.load("build/a7/triples.npz", allow_pickle=False) as data:
        r, t = data["r"] / B, data["t"] / B
    terms, matrix = model()
    for x, step in product(range(4), range(1, 4)):
        target = np.array(list(rhs(terms, r, t, x, step)))
        result = linprog(
            np.zeros(matrix.shape[1]),
            A_eq=matrix,
            b_eq=target,
            method="highs",
            options={"primal_feasibility_tolerance": 1e-8},
        )
        if not result.success:
            raise RuntimeError((x, step, result.message))
        print(x, step, "max error", np.max(np.abs(matrix @ result.x - target)))


if __name__ == "__main__":
    main()
