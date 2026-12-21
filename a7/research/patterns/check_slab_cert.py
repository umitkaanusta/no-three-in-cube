"""Independent check of slab_tstar.py certificates.

usage: python3 check_slab_cert.py H cert_file

A certificate lists weights and legal subsets S of the slab R (z in H).
Checks, in exact rationals:
  * each S lies in R and has at most two points on every line of the cube
    (lines from model.grid_lines, not from slab_tstar.lines_in);
  * averaging the weighted sets over every cube symmetry that maps R to
    itself (derived here from all 48, not taken from slab_tstar) gives
    marginal >= 75/343 at every cell of R.
Then (75/343) 1_R lies in conv(legal subsets of R), because that hull is
down-closed. Prints PASS or raises.
"""
import itertools, os, sys
from fractions import Fraction

sys.path.insert(0, os.path.abspath(__file__).rsplit("/", 4)[0])
from model import grid_lines

N = 7


def cube_symmetries():
    for perm in itertools.permutations(range(3)):
        for flips in itertools.product((0, 1), repeat=3):
            def g(p, perm=perm, flips=flips):
                q = [p[perm[i]] for i in range(3)]
                return tuple(N - 1 - q[i] if flips[i] else q[i] for i in range(3))
            yield g


def main():
    H = [int(c) for c in sys.argv[1]]
    R = {(x, y, z) for x in range(N) for y in range(N) for z in H}
    G = [g for g in cube_symmetries() if {g(p) for p in R} == R]
    lines = [[tuple(int(c) for c in q) for q in L] for L in grid_lines(N)]
    rows = []
    for line in open(sys.argv[2]):
        f = line.split()
        w = Fraction(f[0])
        S = [tuple(int(c) for c in t) for t in f[1:]]
        assert w > 0 and S and set(S) <= R and len(set(S)) == len(S)
        Ss = set(S)
        for L in lines:
            assert sum(p in Ss for p in L) <= 2, ("collinear triple", S)
        rows.append((w, S))
    tot = sum(w for w, _ in rows)
    marg = {p: Fraction(0) for p in R}
    for w, S in rows:
        for g in G:
            for p in S:
                marg[g(p)] += w / tot / len(G)
    mn = min(marg.values())
    target = Fraction(75, 343)
    assert mn >= target, (float(mn), mn)
    print(f"PASS H={sys.argv[1]} |G|={len(G)} sets={len(rows)} min marginal {mn} = {float(mn):.6f} >= 75/343")


if __name__ == "__main__":
    main()
