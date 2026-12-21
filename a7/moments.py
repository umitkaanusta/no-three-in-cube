"""Exact feasibility test for a particular pair relaxation of the 7-cube.

Run with python -m a7.moments. NumPy proposes a matrix and a Gram factor.
The final checks use integers only. See README.md for the inequalities.
"""

from itertools import permutations, product

import numpy as np

from model import grid_lines

N = 343
D = 10**12


def propose(lines, k, slack, *, triple_search=False):
    length = np.full((N, N), 2)
    for line in lines:
        length[np.ix_(line, line)] = len(line)
    free = length <= 4
    np.fill_diagonal(free, False)
    # Adding u[i]+u[j] on free pairs changes row sums by this linear map.
    inverse = np.linalg.inv(np.diag(free.sum(axis=1)) + free)
    limit = 1 / (length - 1)
    limit[length == 7] = (1 - slack / k) / 6
    if triple_search:
        # Leave interior room for subsequent third-moment projections.
        limit[length == 6] = 0.1998
    floor, threshold, lift = (
        (0.115, 0.12, 0.124) if triple_search else (1e-5, 2e-5, 0.001)
    )
    np.fill_diagonal(limit, 1)
    r = np.minimum(limit, (k - 1) / (N - 1))
    np.fill_diagonal(r, 1)
    for _ in range(500):
        u = inverse @ (k - r.sum(axis=1))
        r += free * (u[:, None] + u[None, :])
        values, basis = np.linalg.eigh(r - k / N)
        if values[1] > floor and values[0] > -1e-9:
            return r
        # Leave the constant vector in the nullspace.
        bad = values < threshold
        bad[np.argmin(np.abs(values))] = False
        r += (basis[:, bad] * (lift - values[bad])) @ basis[:, bad].T
        r = np.where(free, r, np.minimum(r, limit))
        np.fill_diagonal(r, 1)
    raise ArithmeticError("Projection did not converge")


def round_rows(r, index, k):
    # Floor so that tight upper bounds on long lines survive rounding.
    matrix = np.floor(D * (r + r.T) / 2).astype(np.int64)
    np.fill_diagonal(matrix, D)
    missing = k * D - matrix.sum(axis=1)
    # Correct all row sums on one odd cycle of short pairs. Step by
    # (1,2,3) mod 7 within each of 49 orbits, then join the orbits.
    cycle = [
        index[i, (y + 2 * i) % 7, (z + 3 * i) % 7]
        for y, z in product(range(7), repeat=2)
        for i in range(7)
    ]
    assert len(set(cycle)) == N
    error = sum(int(missing[p]) * (-1) ** i for i, p in enumerate(cycle))
    if error % 2:
        raise ArithmeticError("Odd total residual")
    last = error // 2
    for i, p in enumerate(cycle):
        q = cycle[(i + 1) % N]
        last = int(missing[p]) - last
        matrix[p, q] += last
        matrix[q, p] += last
    return matrix


def check(matrix, lines, k):
    # Bounds below use int64. Every line has at most seven entries and
    # all products and sums are below 7*N*D or N*k*D in magnitude.
    if (
        np.any(matrix < 0)
        or np.any(matrix > D)
        or not np.array_equal(matrix, matrix.T)
        or np.any(matrix.diagonal() != D)
        or np.any(matrix.sum(axis=1) != k * D)
    ):
        raise ValueError("Invalid pair moments")
    for line in lines:
        mass = matrix[:, line].sum(axis=1)
        if np.any(mass > 2 * D) or np.any(k * (len(line) * D - mass) > 2 * (N - k) * D):
            raise ValueError("Conditional line capacity exceeded")
        # Twice the probability of two on the line, scaled by N*D.
        twice = k * (mass[line].sum() - len(line) * D)
        if 2 * (N - k * len(line)) * D + twice < 0:
            raise ValueError("Negative probability of an empty line")

    # T = N*R - (k-1)*J is positive definite iff the covariance is
    # positive definite on the constant vector's orthogonal complement.
    # Certify T = positive Gram matrix + strictly diagonally dominant
    # residual. Use arbitrary-precision integers for the large products.
    t = N * matrix - (k - 1) * D
    scale = 10**10
    factor = np.linalg.cholesky(t / D - 0.0001 * np.eye(N))
    g = np.rint(factor * scale).astype(np.int64).astype(object)
    residual = t.astype(object) * (scale**2 // D) - g @ g.T
    if np.any(2 * residual.diagonal() <= np.abs(residual).sum(axis=1)):
        raise ValueError("Gram residual failed the diagonal dominance test")


def min_margin(matrix, k, denominator=D):
    """Test signed sums of parallel rows in each plane, and of parallel planes.

    For any odd h, (total - h)^2 + number of singleton lines >= 1.
    For fixed weights only the nearest odd h to the mean needs testing.
    At the default scale N*D with k <= 88 even the largest
    intermediate product 2*89*343*k*D fits in a signed 64-bit integer.
    """
    weights = np.array(list(product((-1, 0, 1), repeat=7)), dtype=np.int64)

    if denominator != D:
        matrix = matrix.astype(object)
        weights = weights.astype(object)

    def margin(groups):
        # Each of seven disjoint groups contains one or seven rows.
        g = groups.reshape(7, -1)
        width = g.shape[1]
        sub = matrix[np.ix_(g.ravel(), g.ravel())].reshape(7, width, 7, width)
        cross = sub.sum(axis=(1, 3))
        lines = groups.reshape(-1, 7)
        single = 2 * width * denominator - np.array(
            [matrix[np.ix_(row, row)].sum() for row in lines]
        ).reshape(7, -1).sum(axis=1)
        mean_num = weights.sum(axis=1) * width * k
        h = 2 * (mean_num // (2 * N)) + 1
        second = ((weights @ cross) * weights).sum(axis=1)
        return min(
            k * (second + abs(weights) @ single)
            - 2 * h * mean_num * denominator
            + (h * h - 1) * N * denominator
        )

    grid = np.arange(N).reshape(7, 7, 7)
    margins = []
    for axes in permutations(range(3)):
        ordered = grid.transpose(axes)
        margins.append(margin(ordered))
        margins.extend(margin(layer) for layer in ordered)
    return min(margins)


def main():
    index = {p: i for i, p in enumerate(product(range(7), repeat=3))}
    lines = [[index[p] for p in line] for line in grid_lines(7)]
    for k, slack in ((88, 0), (75, 6.5), (80, 6.5)):
        matrix = round_rows(propose(lines, k, slack), index, k)
        check(matrix, lines, k)
        margin = min_margin(matrix, k)
        print(f"k={k} passes pair checks. Worst signed parity margin {margin}/{N * D}.")
        if (k == 88) != (margin < 0):
            raise ArithmeticError("Unexpected sign of the minimum margin")


if __name__ == "__main__":
    main()
