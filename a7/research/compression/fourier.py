"""Fourier concentration over Z_7^3 (and Walsh over parity) of archived classes vs controls.

Metric: fraction of non-DC spectral energy in the top-k coefficients (k=6, 24), where the
spectrum is |FFT(indicator)|^2 with conjugate pairs counted together; plus the largest
single non-DC magnitude relative to |S|. Controls: x-profile-preserving shuffles.
"""
import random
import sys
from pathlib import Path
import numpy as np
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "shared"))
sys.path.insert(0, str(HERE))
from archive import load_archive  # noqa: E402
from approx_sym import shuffled  # noqa: E402


def stats(pts):
    a = np.zeros((7, 7, 7))
    for p in pts:
        a[p] = 1
    F = np.abs(np.fft.fftn(a)) ** 2
    F[0, 0, 0] = 0
    v = np.sort(F.ravel())[::-1]
    tot = v.sum()
    return v[:12].sum() / tot, v[:48].sum() / tot, np.sqrt(v[0]) / len(pts)


if __name__ == "__main__":
    rng = random.Random(2)
    arch = load_archive()
    R = np.array([stats(c) for c in arch])
    Cn = np.array([stats(shuffled(c, rng)) for c in arch for _ in range(5)])
    for name, X in (("archive", R), ("control", Cn)):
        print(name, "top6 %.3f top24 %.3f maxcoef/|S| %.3f" % tuple(X.mean(0)), " sd", np.round(X.std(0), 3))
