"""Writes and checks the order-5 proof of MULTIPLICATIVE.md, Section 7. usage: order5.py > order5_proof.txt
Digits 0..4. Table entry (x,y) is the height z of the point over (x,y). Row y reads x = 0..4, column x reads y = 0..4."""
from itertools import combinations, permutations
N = range(5)
legal = [s for s in permutations(N) if not any((b - a) * (s[c] - s[a]) == (c - a) * (s[b] - s[a]) for a, b, c in combinations(N, 3))]
assert len(legal) == 56
centre = [s for s in legal if s[2] == 2]
P = (1, 4, 2, 3, 0)
sym = set()
for s in (P, tuple(P.index(i) for i in N)):
    for t in (s, s[::-1]): sym |= {t, tuple(4 - v for v in t)}
assert sym == set(centre) and len(centre) == 8
lines = [('row', i) for i in N] + [('column', i) for i in N]
cells = lambda l: [(k, l[1]) if l[0] == 'row' else (l[1], k) for k in N]
txt = lambda s: ''.join(map(str, s))
count = 0


def options(T, l):
    cs = cells(l); out = []
    for s in legal:
        if all(T[c] == v if c in T else not any(T.get((x, c[1])) == v or T.get((c[0], y)) == v for x in N for y in N)
               for c, v in zip(cs, s)): out.append(s)
    return out


def go(T, pad):
    global count
    opts = {l: options(T, l) for l in lines if any(c not in T for c in cells(l))}
    assert opts, 'a complete table exists'
    l = min(opts, key=lambda l: len(opts[l]))
    if not opts[l]:
        count += 1; print(f'{pad}{l[0]} {l[1]} {"".join(str(T.get(c, ".")) for c in cells(l))}: no option'); return
    print(f'{pad}{l[0]} {l[1]} {"".join(str(T.get(c, ".")) for c in cells(l))}: {", ".join(map(txt, opts[l]))}')
    for s in opts[l]:
        print(f'{pad}  {txt(s)}'); go({**T, **dict(zip(cells(l), s))}, pad + '    ')


print('Legal layers (permutations of 0..4 with no three collinear points), 56 in all:')
for i in range(0, 56, 14): print('  ' + ' '.join(map(txt, legal[i:i + 14])))
for c in (2, 3, 4):
    print(f'\nCase {c}. The entry {c} sits at (x,y) = 01, 14, 22, 33, 40.')
    go({(x, P[x]): c for x in N}, '  ')
print(f'\n{count} dead ends. No table exists.')
