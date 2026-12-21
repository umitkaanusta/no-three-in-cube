"""Validate fold_search.cpp: orientation lists against brute force, and whole
searches against the known optima at n = 3, 4, 5 and the saved 74.

Run from the repo root:  TIES=3 python3 -m a7.test_fold [orient|full|support|all]
Needs build/a7/fold/fold and build/a7/ties3/b{3,4,5} (see HANDOFF).
"""
import os
import sys
from pathlib import Path
from random import Random
from subprocess import run
from time import monotonic
from a7 import test_budget
from model import IDENTITY, apply, compose, cube_group
from verify import check, load

BIN = Path('build/a7/fold/fold')
INVOLUTIONS = [g for g in cube_group() if g != IDENTITY and compose(g, g) == IDENTITY]
assert len(INVOLUTIONS) == 19


def cls(g):
    """Conjugacy class name of an involution: number of -1 signs and whether it permutes axes."""
    order, signs = g
    moved = sum(order[i] != i for i in range(3))
    flips = sum(s == -1 for s in signs)
    if not moved:
        return {1: 'plane', 2: 'face-turn', 3: 'point'}[flips]
    # An involution swapping axes a,b has equal signs on them; the third sign decides.
    fixed = [i for i in range(3) if order[i] == i][0]
    return 'diag-plane' if signs[fixed] == 1 else 'edge-turn'


def problem(n, g, mode, target, core, support=()):
    order, signs = g
    out = [str(n), ' '.join(map(str, order)) + ' ' + ' '.join(map(str, signs)), f'{mode} {target}', str(len(core))]
    out += [' '.join(map(str, p)) for p in sorted(core)]
    if mode == 'orient':
        out.append(str(len(support)))
        out += [' '.join(map(str, p)) for p in sorted(support)]
    return '\n'.join(out) + '\n'


def call(inp, **env):
    e = dict(os.environ, **{k: str(v) for k, v in env.items()})
    r = run([BIN], input=inp, capture_output=True, text=True, env=e, timeout=3600)
    assert r.returncode == 0, r.stderr
    return r.stdout.splitlines()


def parse_sets(lines, tag):
    out = set()
    for line in lines:
        if line.startswith(tag + ' '):
            out.add(tuple(sorted(tuple(map(int, c)) for c in line.split()[1:])))
    return out


def fold(n, s, g):
    s = set(s)
    core = {p for p in s if apply(g, p, n) in s}
    singles = s - core
    return core, singles


def pairs(n, g):
    from itertools import product
    out = []
    for p in product(range(n), repeat=3):
        q = apply(g, p, n)
        if p < q:
            out.append(p)
    return out


def orient_tests(n, sets, rng, count):
    """Compare propagation + backtracking orientation lists with direct enumeration."""
    t = monotonic()
    done = mism = 0
    sets = sorted(sets)
    for _ in range(count):
        s = rng.choice(sets)
        g = rng.choice(INVOLUTIONS)
        core, singles = fold(n, s, g)
        if not singles:
            continue
        sup = sorted(singles)
        if rng.random() < 0.5:
            # wrong branch: replace a random part of the support by random non-core pairs
            avail = [p for p in pairs(n, g) if p not in core and apply(g, p, n) not in core]
            k = rng.randint(1, max(1, len(sup) // 2))
            rng.shuffle(sup)
            sup = sup[k:] + rng.sample(avail, k)
            # one cell per orbit
            seen, sup2 = set(), []
            for p in sup:
                key = min(p, apply(g, p, n))
                if key not in seen:
                    seen.add(key)
                    sup2.append(p)
            sup = sup2
        if len(sup) > 18:
            sup = sup[:18]
        for eager in (1, 0):
            out = call(problem(n, g, 'orient', 0, core, sup), EAGER=eager, CHECK=1)
            prop, brute = parse_sets(out, 'SET'), parse_sets(out, 'BRUTE')
            if prop != brute:
                mism += 1
                print('MISMATCH', n, g, len(core), len(sup), len(prop), len(brute), flush=True)
        done += 1
    print(f'orient n={n} instances {done} mismatches {mism} secs {monotonic()-t:.1f}', flush=True)
    assert mism == 0


def expand(n, sols, g):
    return sols | {tuple(sorted(apply(g, p, n) for p in s)) for s in sols}


def full_tests(n, best, sets):
    reps = {}
    for g in INVOLUTIONS:
        reps.setdefault(cls(g), g)
    for name, g in sorted(reps.items()):
        row = [n, name]
        for eager in (1, 0):
            out = call(problem(n, g, 'full', best, []), EAGER=eager, PRINT=1, CHECK=1)
            sols = expand(n, parse_sets(out, 'SET'), g)
            assert sols == sets, (n, name, eager, len(sols), len(sets))
            out1 = call(problem(n, g, 'full', best + 1, []), EAGER=eager, CHECK=1)
            assert ' solutions 0 ' in out1[0], out1[0]
            st, st1 = out[-3].split(), out1[0].split()
            row += [eager, st[st.index('nodes') + 1], st[st.index('secs') + 1], st1[st1.index('nodes') + 1], st1[st1.index('secs') + 1]]
        print('full', *row, 'OK', flush=True)


def support_tests(n, best, sets, limit=None):
    """For each representative set and each involution: exact-core support search at
    target best recovers exactly the known sets with that core, and best+1 has none."""
    t = monotonic()
    remaining = set(sets)
    reps = []
    while remaining:
        s = min(remaining)
        reps.append(s)
        remaining -= {tuple(sorted(x)) for x in test_budget.images(n, s)}
    if limit:
        reps = reps[:limit]
    tot = {1: [0, 0.0], 0: [0, 0.0]}
    runs = 0
    for s in reps:
        for g in INVOLUTIONS:
            core, singles = fold(n, s, g)
            if not singles:
                continue
            want = {x for x in sets if fold(n, x, g)[0] == core}
            for eager in (1, 0):
                out = call(problem(n, g, 'support', best, core), EAGER=eager, PRINT=1, CHECK=1)
                got = expand(n, parse_sets(out, 'SET'), g)
                assert got == want, (s, g, eager, len(got), len(want))
                out1 = call(problem(n, g, 'support', best + 1, core), EAGER=eager)
                assert ' solutions 0 ' in out1[0]
                for o in (out[-3], out1[0]):
                    w = o.split()
                    tot[eager][0] += int(w[w.index('nodes') + 1])
                    tot[eager][1] += float(w[w.index('secs') + 1])
            runs += 1
    print(f'support n={n} reps {len(reps)} (rep,g) runs {runs} eager nodes {tot[1][0]} secs {tot[1][1]:.1f}'
          f' deferred nodes {tot[0][0]} secs {tot[0][1]:.1f} elapsed {monotonic()-t:.1f}', flush=True)


if __name__ == '__main__':
    what = sys.argv[1] if len(sys.argv) > 1 else 'all'
    test_budget.root = Path('build/a7/ties3')
    rng = Random(5)
    ref = {}
    for n, k, num in [(3, 16, 2), (4, 28, 14), (5, 40, 4898)]:
        assert not test_budget.solve(n, k + 1)
        sets = test_budget.solve(n, k)
        assert len(sets) == num
        ref[n] = (k, sets)
    if what in ('orient', 'all'):
        for n in (3, 4, 5):
            orient_tests(n, ref[n][1], rng, 300)
        n7, s7 = load('results/n7.txt')
        assert check(n7, s7) == 74
        orient_tests(7, {tuple(sorted(s7))}, rng, 60)
    if what in ('full', 'all'):
        for n in (3, 4):
            full_tests(n, *ref[n])
    if what in ('support', 'all'):
        for n in (3, 4, 5):
            support_tests(n, *ref[n])
