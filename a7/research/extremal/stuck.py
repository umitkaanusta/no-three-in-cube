"""The two side-five classes that no exchange inside S | tS improves, and the weight of the one-point lemma.

    python3 a7/research/extremal/stuck.py        # from the repository root, under a minute
"""
import sys
from collections import Counter
from itertools import combinations, product
sys.path[:0] = ['.', 'a7/research/elegant', 'a7/research/extremal']
from model import apply, cube_group, grid_lines  # noqa: E402
from nearsym import optima  # noqa: E402
from solved import INVOL, kind  # noqa: E402

n, G, lines = 5, cube_group(), grid_lines(5)
P = list(product(range(n), repeat=3))
bit = {p: 1 << i for i, p in enumerate(P)}
mask = lambda s: sum(bit[p] for p in s)
sets = sorted(optima(5, 40))
M = [mask(s) for s in sets]
over = {t: [(m & mask([apply(t, p, n) for p in s])).bit_count() for s, m in zip(sets, M)] for t in INVOL}
top = [max(over[t][i] for t in INVOL) for i in range(len(sets))]
canon = [min(tuple(sorted(apply(g, p, n) for p in s)) for g in G) for s in sets]
reps = {}
for i, c in enumerate(canon):
    if sets[i] == c:
        reps[c] = i
L = [mask(l) for l in lines]
power = Counter()
for c, i in reps.items():
    free = True
    for t in INVOL:
        if over[t][i] == 40:
            free = False
            continue
        image = [apply(t, p, n) for p in c]
        union = M[i] | mask(image)
        better = any(x & ~union == 0 and over[t][j] > over[t][i] for j, x in enumerate(M))
        least = min(sum(bool(l & bit[q]) and (l & M[i]).bit_count() == 2 for l in L) for q in image if not M[i] & bit[q])
        assert better or least >= 2                      # the mirror blocking lemma
        power['b >= 2 everywhere' if least >= 2 else 'some b <= 1', 'improvable' if better else 'not improvable'] += 1
        free &= not better
    if free:
        print('STUCK class, largest overlap', top[i], 'least exchange distance to an optimum with larger largest overlap',
              min((M[i] & ~x).bit_count() for j, x in enumerate(M) if top[j] > top[i]))
        print('   ', ' '.join('%d%d%d' % p for p in c))
        for t in INVOL:                                  # no overlap equality either?
            image = [apply(t, p, n) for p in c]
            union = M[i] | mask(image)
            same = sum(1 for j, x in enumerate(M) if x & ~union == 0 and over[t][j] == over[t][i])
            if same != 2:
                print('    ', kind(t), 'optima inside S | tS with equal overlap', same)
print(dict(power))
