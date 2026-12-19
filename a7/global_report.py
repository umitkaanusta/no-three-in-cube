"""Weighted report for the global-shortage pilot (sampling only).

Usage: python3 a7/global_report.py PROBES SNAPS LPLOG
Probe weight = stratum width / samples (from the P lines) times the Knuth
weight inside the probe. Child work = weight x fanout. A cut saves the
cut node's branch time plus that of every sampled descendant. Only the
topmost cut on a path counts, so ancestors and descendants are not both
counted. LP time is the Python/GLOP time, charged at every snapshot.
"""
import sys
from collections import defaultdict

probes, snaps, lplog = sys.argv[1:4]
width = {}
count = defaultdict(int)
for t in open(probes):
    f = t.split()
    if f[0] == 'P':
        v, b = int(f[4]), int(f[5])
        p = count[v, b]
        count[v, b] += 1
        width[p * 1000 + v * 10 + b] = float(f[6])
samples = max(count.values())
scale = lambda probe: width[probe] / samples

snap, times = {}, []
for t in open(snaps):
    f = t.split()
    if f[0] == 'SNAP':
        snap[int(f[1])] = dict(parent=int(f[2]), probe=int(f[3]), depth=int(f[4]), fanout=int(f[5]), w=float(f[11]))
    elif f[0] == 'TIME':
        times.append((int(f[1]), int(f[2]), int(f[3]), int(f[4]), float(f[5]), float(f[6])))
lp = {}
for t in open(lplog):
    f = t.split()
    a = dict(zip(f[::2], f[1::2]))
    if 'cut' in a:
        lp[int(a['NODE'])] = (a['cut'], float(a['lp'][:-1]))
models = ['M1', 'M2', 'M13', 'M123']
total_time = sum(scale(pr) * w * dt for _, _, pr, _, w, dt in times)
own = {i: scale(pr) * w * dt for i, _, pr, _, w, dt in times if i >= 0}
children = defaultdict(list)
for i, par, pr, _, w, dt in times:
    if par >= 0:
        children[par].append(scale(pr) * w * dt if i < 0 else i)


def subtree(i):
    s = own.get(i, 0)
    for c in children[i]:
        s += subtree(c) if isinstance(c, int) else c
    return s


def cut(i, m):
    return i in lp and lp[i][0][m] == '1'


def topmost(i, m):
    p = snap[i]['parent']
    while p >= 0:
        if cut(p, m):
            return False
        p = snap[p]['parent']
    return True


work = defaultdict(float)
nodes = defaultdict(int)
for i, s in snap.items():
    work[s['depth']] += scale(s['probe']) * s['w'] * s['fanout']
    nodes[s['depth']] += 1
lp_time = sum(scale(snap[i]['probe']) * snap[i]['w'] * t for i, (_, t) in lp.items())
print(f'{probes}: snapshots {len(snap)} evaluated {len(lp)} total branch time {total_time:.3g}s '
      f'LP time {lp_time:.3g}s ({lp_time / total_time:.1f}x branch)')
for m, name in enumerate(models):
    cw = defaultdict(float)
    cn = defaultdict(int)
    saved = 0
    for i, s in snap.items():
        if cut(i, m) and topmost(i, m):
            cw[s['depth']] += scale(s['probe']) * s['w'] * s['fanout']
            cn[s['depth']] += 1
            saved += subtree(i)
    allw = sum(work.values())
    per = ' '.join(f'd{k}:{cn[k]}/{nodes[k]} {cw[k] / work[k]:.3f}' for k in sorted(work))
    print(f'  {name}: weighted children cut {sum(cw.values()) / allw:.3f} [{per}] '
          f'branch time saved {saved / total_time:.3f}')
need = sum(1 for c, _ in lp.values() if c[3] == '1' and c[1] == '0' and c[2] == '0')
print(f'  cuts needing both cliques and distributions: {need}')
