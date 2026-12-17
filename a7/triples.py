"""Generate the fractional k=75 triple certificate. Run python -m a7.triples."""

import ctypes as ct
from pathlib import Path
import subprocess

import numpy as np

from a7 import moments
from a7.check_triples import ANCHORS, B, IMAGES, INDEX, K, LINES, N, WHERE, cert


def setup(r):
    """Build the orbit lookup and linear constraints in a fresh library."""
    output = Path("build/a7")
    output.mkdir(exist_ok=True, parents=True)
    binary = output / "project.so"
    subprocess.run(
        [
            "clang++",
            "-O3",
            "-std=c++17",
            "-shared",
            "-fPIC",
            "a7/project.cpp",
            "-o",
            str(binary),
        ],
        check=True,
    )
    helper = ct.CDLL(str(binary.resolve()))
    ints = np.ctypeslib.ndpointer(dtype=np.int32, flags="C_CONTIGUOUS")
    floats = np.ctypeslib.ndpointer(dtype=np.float64, flags="C_CONTIGUOUS")
    helper.prepare.argtypes = [ct.c_int, ints, ints, floats, ints]
    helper.project.argtypes = [floats, ct.c_int, ct.c_int]
    helper.project.restype = None
    for fn in (helper.point_lines, helper.triples_of_lines):
        fn.argtypes = [ct.c_int, ints]
        fn.restype = None
    labels = np.zeros((len(ANCHORS), N, N), dtype=np.int32)
    lines = np.array([v for line in LINES for v in (len(line), *line)], dtype=np.int32)
    size = helper.prepare(len(LINES), lines, IMAGES.astype(np.int32), r, labels)
    if size != 143404 or labels.min() != 0 or labels.max() != size - 1:
        raise ArithmeticError("Unexpected triple orbits")
    x = np.zeros(size)
    helper.project(x, 140, 1)
    return helper, labels, x


def matrices(x, labels, r):
    t = x[labels]
    for h, i in enumerate(ANCHORS):
        np.fill_diagonal(t[h], r[i])
        t[h, i] = t[h, :, i] = r[i]
    return t


def generate(r):
    helper, labels, x = setup(r)
    # Count each anchored matrix as often as its orbit occurs in the full cube.
    mult = np.bincount([a for a, g in WHERE])
    counts = np.bincount(
        labels.ravel(),
        weights=np.broadcast_to(mult[:, None, None], labels.shape).ravel(),
    )
    # At an occupied anchor, the covariance has known null vectors 1 and e_i.
    # Lift them out of the way before searching for negative eigenvalues.
    mu = r[ANCHORS]
    shift = -mu[:, :, None] * mu[:, None, :]
    for j, i in enumerate(ANCHORS):
        v = np.ones(N)
        v[i] = 0
        shift[j] += 0.0005 * np.outer(v, v) / (N - 1)
        shift[j, i, i] += 0.0005
    long_lines = []
    for line in LINES:
        if len(line) < 6:
            continue
        orbit = {tuple(sorted(g[line])) for g in IMAGES}
        if tuple(line) == min(orbit):
            long_lines.append((line, len(orbit)))
    # The short lines and empty-anchor tests already have ample numerical
    # slack in this construction. The verifier always checks all of them.
    orders = np.array(sorted(range(len(LINES)), key=lambda i: -len(LINES[i])))
    U = np.zeros((len(LINES), N))
    for row, i in enumerate(orders):
        U[row, LINES[i]] = 1
    V = U[: sum(len(line) >= 4 for line in LINES)]

    def violated(t, active):
        cuts = []
        for j, anchor in enumerate(ANCHORS):
            m = t[j]
            z = 2 * m.diagonal() - V @ m
            h = 2 * (2 - V @ m.diagonal())[:, None] - z @ V.T
            u, v = np.where(np.triu(h < 0, 1))
            cuts.extend((anchor, int(orders[a]), int(orders[b])) for a, b in zip(u, v))
            a = np.flatnonzero(U[:, anchor])
            z = 2 * m.diagonal() - U[a] @ m
            h = 2 * (2 - U[a] @ m.diagonal())[:, None] - z @ U.T
            u, v = np.where(h < 0)
            cuts.extend(
                (anchor, int(orders[a[b]]), int(orders[c])) for b, c in zip(u, v)
            )
        new = set(cuts) - active
        if new:
            data = np.array(sorted(new), dtype=np.int32)
            helper.point_lines(len(data), data)
            active.update(new)
        return bool(cuts)

    active3 = set()

    def violated3(t):
        cuts = []
        for ids, _ in long_lines:
            first = LINES.index(ids)
            h = 2 * r
            for j in ids:
                a, g = WHERE[j]
                h -= t[a][np.ix_(g, g)]
            d = 2 * V @ h.diagonal()
            margin = 4 * (2 * N / K - len(ids)) - d[:, None] - d[None, :] + V @ h @ V.T
            u, v = np.where(np.triu(margin < 0, 1))
            cuts.extend((first, int(orders[a]), int(orders[b])) for a, b in zip(u, v))
        new = set(cuts) - active3
        if new:
            data = np.array(sorted(new), dtype=np.int32)
            helper.triples_of_lines(len(data), data)
            active3.update(new)
        return bool(cuts)

    active = set()
    for phase in ("cells", "lines", "products"):
        for iteration in range(100):
            t = matrices(x, labels, r)
            step = np.zeros_like(t)
            vals, basis = np.linalg.eigh(t + shift)
            smallest = vals.min()
            for a, weight in enumerate(mult):
                bad = vals[a] < 0.0002
                vectors = basis[a][:, bad]
                step[a] = weight * (vectors * (0.00025 - vals[a, bad])) @ vectors.T
            if phase != "cells":
                for line, weight in long_lines:
                    h = 2 * r
                    for i in line:
                        a, g = WHERE[i]
                        h -= t[a][np.ix_(g, g)]
                    d, u = np.linalg.eigh(h)
                    smallest = min(smallest, d[0])
                    bad = d < 0.0002
                    if bad.any():
                        correction = (u[:, bad] * (0.00025 - d[bad])) @ u[:, bad].T
                        for i in line:
                            a, g = WHERE[i]
                            z = np.argsort(g)
                            step[a] -= (0.45 * weight / len(line)) * correction[
                                np.ix_(z, z)
                            ]
            if phase == "products" and (iteration % 10 == 0 or smallest > 0.00005):
                if violated(t, active) | violated3(t):
                    smallest = 0
            if smallest > 0.00005:
                break
            x += 2.4 * np.bincount(labels.ravel(), weights=step.ravel()) / counts
            x[0] = 0
            helper.project(x, 10, 0)
        else:
            raise ArithmeticError("Projection did not converge")
        helper.project(x, 160, 0)
        print(phase, iteration, "updates", flush=True)
    return np.rint(x * B).astype(np.int64), labels


def main():
    seed = moments.propose(LINES, K, 5, triple_search=True)
    pair = moments.round_rows(seed, INDEX, K)
    r = sum(pair[np.ix_(g, g)] for g in IMAGES) * 100
    values, labels = generate(r / B)
    t = matrices(values, labels, r)
    cert(r, t)
    np.savez_compressed("build/a7/triples.npz", r=r, t=t)


if __name__ == "__main__":
    main()
