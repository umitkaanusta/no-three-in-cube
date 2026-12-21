"""Value of hypothetical geometric exclusions for the ceiling-11 cover.

T(X): no ceiling-11 75 has all its qualifying placements, over all three
axis pairs, inside the placement set X. Only T({p}) for six single p is
proven (the sole-placement results). Given T(X), omitting O from the cover
is sound when every trimmed table whose hit mask lies inside O also lies
inside X. If a real union outside X exists, its trimmed table hits the
cover, by the argument in "A 40-placement cover". Short masks (≤3) give
the optimization; each optimum is then checked on all 107,577,600 tables.

Usage: python3 -m a7.cover_payoff [structured]
"""
from subprocess import run
from a7.test_cover import locations, full

root = 'build/a7/rank'
costs = [int(l.split()[3]) for l in open('build/a7/cover/weights7')]
masks = [int(l.split()[0]) for l in open('build/a7/cover/masks')]
bit = lambda p: 1 << locations.index(p)
E = [(0, 0, 1), (2, 0, 2), (2, 0, 4), (2, 1, 2), (2, 1, 4), (2, 2, 4)]


def best(X):
    clauses = [m for m in masks if m & ~X]
    allowed = [0]
    for b in range(48):
        req = [s ^ (1 << b) for s in clauses if s.bit_length() == b + 1]
        allowed.extend([m | 1 << b for m in allowed if not any(m & s == s for s in req)])
    drop = max(allowed, key=lambda m: sum(w for i, w in enumerate(costs) if m >> i & 1))
    keep = full ^ drop
    out = run([f'{root}/cover', hex(keep), hex(1 << 63)], capture_output=True, text=True).stdout
    bad = [l for l in out.splitlines() if l.startswith('exception') and int(l.split()[1], 16) & ~X]
    cost = sum(w for i, w in enumerate(costs) if keep >> i & 1)
    return keep, cost, len(allowed), not bad


total = sum(costs)
XE = sum(map(bit, E))
def show(label, X):
    keep, cost, n, ok = best(X)
    print(f'{label:40s} keep {keep.bit_count():2d} cost {cost / total:.4f} omissions {n} verified {ok}', flush=True)
    return cost

def structured():
    print('structured families X (all unproven):')
    for i in range(4):
        show(f'every placement with single height {i}', sum(bit(p) for p in locations if p[0] == i))
    for j, k in [(0, 1), (0, 6), (1, 5), (2, 4), (0, 2), (1, 2), (2, 3)]:
        show(f'every placement with pair ({j},{k})', sum(bit(p) for p in locations if p[1:] == (j, k)))
    show('pairs with j+k=6 (reversal-invariant)', sum(bit(p) for p in locations if p[1] + p[2] == 6))
    show('E plus all i=0', XE | sum(bit(p) for p in locations if p[0] == 0))


def singles():
    show('nothing', 0)
    show('T({(2,2,4)}) (current, proven)', bit((2, 2, 4)))
    for p in E:
        show(f'T({{{p}}}) alone (proven)', bit(p))
        base = show('T(E): mixtures of the six (unproven)', XE)
    rows = []
    for p in locations:
        if p in E:
            continue
        c = best(XE | bit(p))[1]
        rows.append((c, p))
    rows.sort()
    print('next placement to add to E, by resulting cost fraction:')
    for c, p in rows[:12]:
        print('  ', p, f'{c / total:.4f}', f'(single T({{{p}}}) gives {best(bit(p))[1] / total:.4f})')



if __name__ == '__main__':
    import sys
    (structured if sys.argv[1:] == ['structured'] else singles)()
