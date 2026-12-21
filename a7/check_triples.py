"""Check a rounded third-moment certificate, including room for exact repair.

The proof of the correction bound and the scaling conventions are in TRIPLES.md.
This checker needs NumPy and the grid geometry. It does not invoke the generator.
"""

from itertools import combinations_with_replacement, product
import numpy as np
from model import cube_group, apply, grid_lines
from a7.moments import N, min_margin

K = 75
B = 48 * 10**14
A = list(combinations_with_replacement(range(4), 3))
INDEX = {p: i for i, p in enumerate(product(range(7), repeat=3))}
ANCHORS = [INDEX[p] for p in A]
IMAGES = np.array([[INDEX[apply(g, p, 7)] for p in INDEX] for g in cube_group()])
WHERE = [
    next((ANCHORS.index(g[i]), g) for g in IMAGES if g[i] in ANCHORS) for i in range(N)
]
LINES = [[INDEX[p] for p in line] for line in grid_lines(7)]


def layer(t, i):
    a, g = WHERE[i]
    return t[a][np.ix_(g, g)]


def gram(mat, err):
    """Certify positive definiteness after subtracting err times the identity."""
    if not np.array_equal(mat, mat.T) or np.abs(mat).max() > 7 * B:
        raise ValueError("Gram input")
    # prove min eigenvalue > err, using exact integer operations
    factor = 600000000
    scale = factor**2 // B
    mat = mat.copy()
    mat[np.diag_indices(N)] -= err
    f = np.linalg.cholesky(mat / B - 0.00001 * np.eye(N))
    g = np.rint(f * factor).astype(np.int64)
    if max((g.astype(object) ** 2).sum(axis=1)) >= 2**61:
        raise ValueError("oversize Gram")
    # Cauchy-Schwarz bounds every partial dot product by 2^61.
    # The next guard keeps even the absolute row sums within int64.
    resid = mat * scale - g @ g.T
    if np.abs(resid).max() >= 2**63 // N:
        raise ValueError("Gram residual too large")
    if np.any(2 * resid.diagonal() <= np.abs(resid).sum(axis=1)):
        raise ValueError("residual")


def product_floor(mat, total, threshold):
    """Check products with the unused capacities of any two lines.

    For each first line, bound the second line's contribution by the
    largest seven positive terms. Enumerate every second line if needed.
    """
    flat = np.array([j for line in LINES for j in line])
    offsets = np.cumsum([0] + list(map(len, LINES[:-1])))
    d = mat.diagonal()
    slack = 2 * total - np.add.reduceat(d[flat], offsets)
    rows = 2 * d - np.add.reduceat(mat[flat], offsets, axis=0)
    top = np.partition(rows, -7, axis=1)[:, -7:]
    lower = 2 * slack - np.maximum(top, 0).sum(axis=1)
    selected = np.flatnonzero(lower < threshold)
    for i in range(0, len(selected), 64):
        indices = selected[i : i + 64]
        cross = np.add.reduceat(rows[indices][:, flat], offsets, axis=1)
        minimum = (2 * slack[indices, None] - cross).min()
        if minimum < threshold:
            raise ValueError(f"Line product margin {minimum} below {threshold}")


def cert(r, t):
    if not __debug__:
        raise RuntimeError("The verifier requires Python assertions enabled")
    assert r.shape == (N, N) and t.shape == (len(ANCHORS), N, N)
    assert r.dtype == t.dtype == np.int64
    assert len(LINES) == 4429 and len(ANCHORS) == 20
    assert B % K == 0 and B % 10000 == 0 and 600000000**2 % B == 0
    assert 0 < r.min() and r.max() <= B
    assert (
        np.all(r.diagonal() == B)
        and np.all(r > 0)
        and (r - np.diag(r.diagonal())).max() < B // 2
    )
    assert np.all(r.sum(axis=1) == K * B) and np.array_equal(r, r.T)
    for g in IMAGES:
        assert np.array_equal(r[np.ix_(g, g)], r)
    assert t.min() >= 0 and t.max() <= B
    assert min_margin(r, K, B) >= 0
    # The ordered sum counts each pair twice. Its correction gadget
    # changes any triple by at most one third of the unordered error.
    residual = 0
    for i in range(N):
        m = layer(t, i)
        assert np.array_equal(m, m.T) and np.array_equal(m.diagonal(), r[i])
        assert np.array_equal(m[i], r[i])
        residual += sum(abs(int(e)) for e in m.sum(1) - K * r[i])
    bound = (residual + 5) // 6
    print(f"Maximum adjustment per normalized triple {bound}/{B}")
    assert bound < 10**8
    for j, i in enumerate(ANCHORS):
        # Verify equivariance and symmetry under swapping the first two
        # indices. Symmetry in the last two was checked above.
        assert np.array_equal(t[j], layer(t, i))
        for g in IMAGES:
            a, h = WHERE[g[i]]
            assert np.array_equal(t[j], t[a][np.ix_(h[g], h[g])])
        for b in range(N):
            a, g = WHERE[b]
            assert np.array_equal(t[j, b], t[a, g[i], g])
        valid = np.ones((N, N), bool)
        valid[i] = False
        valid[:, i] = False
        np.fill_diagonal(valid, False)
        for line in LINES:
            if i not in line:
                continue
            others = [v for v in line if v != i]
            assert t[j][np.ix_(others, others)].sum() == r[i, others].sum()
            valid[np.ix_(others, others)] = False
        assert np.min(t[j][valid]) >= bound and np.min((r - t[j])[valid]) >= bound
        # The repaired matrices have one known null direction apiece.
        # Add a rank-one term along it and test with a perturbation margin.
        w = np.full(N, -1, dtype=np.int64)
        w[i] += K
        gram(t[j] + np.outer(w, w) * (B // 10000), N * bound)
        e = r - t[j]
        e[i, i] += B
        gram(e, N * bound)
        product_floor(t[j], B, 49 * bound)
        product_floor(r - t[j], (N - K) * B // K, 49 * bound)
    print("Checked 20 cell orbits, including both values of the anchor.")
    nlines = 0
    for line in LINES:
        if line != min(sorted(g[line]) for g in IMAGES):
            continue
        nlines += 1
        m = len(line)
        s = 2 * r
        for i in line:
            s -= layer(t, i)
        # s is the moment matrix weighted by 2 - number of points on line.
        gram(s, N * m * bound)
        product_floor(s, (2 * N - K * m) * B // K, 49 * m * bound)
        s0 = s.diagonal()
        out = np.ones(N, dtype=bool)
        out[line] = False
        # Products with two cell literals. On the line itself the
        # distinct off-diagonal entries are identically zero.
        mask = out[:, None] | out[None, :]
        np.fill_diagonal(mask, False)
        assert s[mask].min() >= m * bound
        assert (s0[:, None] - s)[mask].min() >= m * bound
        assert (
            (2 * N - m * K) * B - K * (s0[:, None] + s0[None, :] - s)
        ).min() >= K * m * bound
        # The indicator of an empty line is quadratic on legal sets.
        # Check its products with an outside cell and its complement.
        vacant = np.full(N, B, dtype=np.int64) - r[:, line].sum(axis=1)
        full = (N - m * K) * B
        for j, i in enumerate(line):
            for b in line[:j]:
                a, g = WHERE[i]
                vacant += t[a, g[b], g]
                full += K * r[i, b]
        assert (
            vacant[out].min() >= 21 * bound
            and (full - K * vacant[out]).min() >= 21 * K * bound
        )
    assert nlines == 143
    print("Checked 143 line orbits. Fractional triple model feasible at 75.")


if __name__ == "__main__":
    with np.load("build/a7/triples.npz", allow_pickle=False) as data:
        cert(data["r"], data["t"])
