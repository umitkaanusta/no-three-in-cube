"""Pivot pilot: cost of the exact-core support search at n=7 as a function of
core size (Knuth estimates, sampling only).  Cores come from the saved 74:
S & gS for the 18 non-stabilising involutions, and synthetic larger cores
from its stabiliser g0 with j double pairs removed."""
import sys
from random import Random
from a7.test_fold import INVOLUTIONS, cls, fold, problem, call
from model import apply
from verify import load

n, s = load('results/n7.txt')
s = set(map(tuple, s))
probes = int(sys.argv[1]) if len(sys.argv) > 1 else 1000
rng = Random(3)

def est(g, core, t):
    row = []
    for e in (1, 0):
        w = call(problem(n, g, 'support', t, core), EAGER=e, PROBES=probes, SEED=7)[0].split()
        row.append((float(w[2]), float(w[4]), float(w[6]), float(w[-1])))
    return row

def show(tag, g, core, t):
    (en, ese, el, es), (dn, dse, dl, ds) = est(g, core, t)
    # time per node from the probes themselves
    print(f'{tag:28s} core {len(core):3d} need {t-len(core):3d} t {t}  eager {en:.3g}±{ese:.2g} '
          f'leaves {el:.3g}  deferred {dn:.3g}±{dse:.2g} leaves {dl:.3g}  ratio {dn/max(en,1):.2f}', flush=True)

g0 = next(g for g in INVOLUTIONS if {apply(g, p, n) for p in s} == s)
dbl = sorted(p for p in s if apply(g0, p, n) != p and p < apply(g0, p, n))
for j in (1, 2, 3, 5, 8, 12):
    for rep in range(2):
        drop = rng.sample(dbl, j)
        core = s - set(drop) - {apply(g0, p, n) for p in drop}
        show(f'g0 drop {j} doubles #{rep}', g0, core, 75)
for g in INVOLUTIONS:
    core, singles = fold(n, s, g)
    if singles:
        show(f'{cls(g)} {g}', g, core, 75)
