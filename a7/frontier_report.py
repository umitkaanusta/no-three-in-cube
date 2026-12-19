"""Sum Knuth estimates (budget mode) over J and strata; average seeds."""
import glob, re, sys
from collections import defaultdict

def est(path):
    lines = open(path).read().splitlines()
    if not lines or not lines[-1].startswith('PROBE'):
        return None
    g = defaultdict(list)
    for l in lines[:-1]:
        t = l.split()
        if t[0] != 'P':
            continue
        w = int(t[6]); r = [float(x) * w for x in t[7:]]
        g[t[4], t[5]].append(r)
    nodes = sum(sum(r[2] for r in v) / len(v) for v in g.values())
    secs = sum(sum(r[3] for r in v) / len(v) for v in g.values())
    top = max((r[3] / len(v) for v in g.values() for r in v), default=0)
    return nodes, secs, top

d = sys.argv[1] if len(sys.argv) > 1 else 'build/a7/frontier'
tab = defaultdict(lambda: defaultdict(list))
for p in glob.glob(d + '/p-*'):
    if p.endswith('.err'):
        continue
    g, m, j, s = map(int, re.findall(r'p-(\d+)-(\d+)-(\d+)-(\d+)$', p)[0])
    e = est(p)
    if e:
        tab[g, m][s].append((j, e))
Y = 3.156e7
print('goal M  J-runs  CPU-years(seed a, seed b)  worst-probe-share')
tot = defaultdict(lambda: defaultdict(float))
for (g, m) in sorted(tab, key=lambda k: (-k[0], k[1])):
    row = []
    share = 0
    for s, lst in sorted(tab[g, m].items()):
        sec = sum(e[1] for _, e in lst)
        row.append(sec / Y)
        tot[g][s] += sec / Y
        share = max(share, max((e[2] / sec if sec else 0) for _, e in lst))
    print(g, m, len(lst), ' '.join(f'{x:.3g}' for x in row), f'{share:.2f}')
print('\nTotals by goal (sum over M, J), per seed:')
for g in sorted(tot, reverse=True):
    print(g, ' '.join(f'{v:.3g}' for v in tot[g].values()))
