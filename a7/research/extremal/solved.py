"""Extremal pairs (S, t) in the solved cubes n = 3, 4, 5, against the lemmas of ../EXTREMAL.md.

    python3 a7/research/extremal/solved.py        # from the repository root, under a minute
"""
import sys
from collections import Counter
from itertools import product
sys.path[:0] = ['.', 'a7/research/elegant']
from model import IDENTITY, apply, compose, conjugate, cube_group, grid_lines, inverses  # noqa: E402
from nearsym import optima  # noqa: E402

G, INV = cube_group(), inverses()
INVOL = [g for g in G if g != IDENTITY and compose(g, g) == IDENTITY]
REPS = {'inversion': ((0, 1, 2), (-1, -1, -1)), 'face half-turn': ((0, 1, 2), (-1, -1, 1)),
        'coordinate mirror': ((0, 1, 2), (-1, 1, 1)), 'edge half-turn': ((0, 2, 1), (-1, 1, 1)),
        'diagonal mirror': ((1, 0, 2), (1, 1, 1))}


def kind(t):
    return next(k for k, r in REPS.items() if any(compose(compose(g, r), INV[g]) == t for g in G))


def records(S, t, n, lines):
    """For p in D: the secants of S through tp, as (points in D, points in I)."""
    tm = {p: apply(t, p, n) for p in product(range(n), repeat=3)}
    D = {p for p in S if tm[p] not in S}
    out = {p: [] for p in D}
    cells = {tm[p]: p for p in D}
    for l in lines:
        pair = [x for x in l if x in S]
        if len(pair) == 2:
            for x in l:
                if x in cells:
                    out[cells[x]].append((tuple(q for q in pair if q in D), tuple(q for q in pair if q not in D)))
    return D, tm, out


def main():
    for n, m in [(3, 16), (4, 28), (5, 40)]:
        sets, lines = [frozenset(s) for s in optima(n, m)], grid_lines(n)
        for name, t in REPS.items():
            tm = {p: apply(t, p, n) for p in product(range(n), repeat=3)}
            rho = {S: sum(tm[p] not in S for p in S) for S in sets}
            k = min(rho.values())
            best = [S for S in sets if rho[S] == k]
            line = f'n={n} {name}: least k {k} on {len(best)} optima'
            if k >= 1:
                stat, least = Counter(), 99
                for S in best:
                    D, _, rec = records(S, t, n, lines)
                    for p, r in rec.items():
                        assert all(d for d, c in r)              # every secant through tp meets D
                        least = min(least, len(r))
                        for d, c in r:
                            stat['core, p itself' if d == (p,) else 'core' if len(d) == 1 else 'two in D'] += 1
                line += f' | min b(tp) {least} | secant types {dict(stat)}'
            print(line, flush=True)
    # climbing: S -> S' inside S | tS with larger overlap for t, changing t freely
    n, m = 5, 40
    index = {p: i for i, p in enumerate(product(range(n), repeat=3))}
    mask = lambda s: sum(1 << index[p] for p in s)
    M = [mask(s) for s in sets]
    canon = {s: min(tuple(sorted(apply(g, p, n) for p in s)) for g in G) for s in sets}
    reps = sorted(set(canon.values()))
    up, stuck, need = {}, Counter(), Counter()
    img = {t: [mask([apply(t, p, n) for p in s]) for s in sets] for t in INVOL}
    over = {t: [(a & b).bit_count() for a, b in zip(M, img[t])] for t in INVOL}
    where = {s: i for i, s in enumerate(sets)}
    for c in reps:
        i = where[frozenset(c)]
        up[c] = set()
        for t in INVOL:
            if over[t][i] == m:
                continue
            union = M[i] | img[t][i]
            better = [j for j, x in enumerate(M) if x & ~union == 0 and over[t][j] > over[t][i]]
            up[c] |= {canon[sets[j]] for j in better}
            stuck[kind(t), bool(better)] += 1
            if better:
                need[min((M[j] & ~M[i]).bit_count() for j in better)] += 1
    print('pairs (class, t) by whether S | tS contains a better optimum:')
    for key, v in sorted(stuck.items()):
        print('  ', key, v)
    print('points inserted by the smallest improvement', dict(sorted(need.items())))
    sym = {c for c in reps if any(over[t][where[frozenset(c)]] == m for t in G if t in over)}
    good = set(sym)
    while True:
        new = {c for c in reps if c not in good and up[c] & good}
        if not new:
            break
        good |= new
    lone = [c for c in reps if c not in good]
    print('classes', len(reps), 'with an involution', len(sym), 'climbing to one', len(good) - len(sym), 'stuck', len(lone))
    for c in lone:
        i = where[frozenset(c)]
        print('   stuck class: overlaps by involution', sorted((over[t][i] for t in INVOL), reverse=True)[:6], 'improvements to', len(up[c]), 'classes')


if __name__ == '__main__':
    main()
