"""Ceiling on what ANY line/colour cover bound can save in budget.cpp (DEPTH.md, Section 12). Sampling, floating point.
LP over the free cells of a search node: caps of all 21 planes, every line, and every maximal clique of the conflict graph.
By weak duality no cover by lines, planes and colour classes gives a smaller bound, so a node with LP >= R is never cut.
usage: PYTHONPATH=.:a7 .venv/bin/python a7/research/depth/cover_ceiling.py PROBES SNAPS LISTS
       PYTHONPATH=.:a7 .venv/bin/python a7/research/depth/cover_ceiling.py control N SETS   (SET lines; known sets must survive)"""
import random, sys, time
from collections import defaultdict
from global_lp import Instance, parse_lists, parse_snaps, solve, bits, EPS
from model import grid_lines


def maximal_cliques(adj):
    out = []
    def go(R, P, X):
        if not P and not X:
            if len(R) > 2: out.append(tuple(R))
            return
        u = max(bits(P | X), key=lambda j: (adj[j] & P).bit_count())
        for v in list(bits(P & ~adj[u])):
            go(R + [v], P & adj[v], X & adj[v]); P &= ~(1 << v); X |= 1 << v
    go([], (1 << len(adj)) - 1, 0)
    return out


def bound(I):
    C = maximal_cliques(I.adj)
    r = solve(I, C, False)
    return (r['opt'] if r['status'] == 'ok' else -1), max(map(len, C), default=2)


def control(n, path):
    lines = grid_lines(n); rng = random.Random(1); done = 0; tight = 99
    sets = [t.split()[1:] for t in open(path) if t.startswith('SET')]
    rng.shuffle(sets)
    for t in sets[:20]:
        T = {tuple(map(int, c)) for c in t}
        for k in range(1, n):
            xs = rng.sample(range(n), k); S = {p for p in T if p[0] in xs}
            free = [(x, y, z) for x in range(n) if x not in xs for y in range(n) for z in range(n)]
            free = [p for p in free if all(p not in L or sum(q in S for q in L) < 2 for L in lines)]
            pack = lambda A: [sum(1 << (n * y + z) for a, y, z in A if a == x) for x in range(n)]
            I = Instance(n, dict(S=pack(S), F=pack(free), goal=len(T)), [], lines)
            b, _ = bound(I); assert b >= I.R - EPS, 'known set cut'
            tight = min(tight, b - I.R); done += 1
    print(f'control n={n}: {done} prefixes of {min(20, len(sets))} known sets, none cut, smallest margin {tight:.3f}')


def main(probes, snaps, lists):
    width, count = {}, defaultdict(int)
    for t in open(probes):
        f = t.split()
        if f[0] == 'P':
            v, b = int(f[4]), int(f[5]); p = count[v, b]; count[v, b] += 1; width[p * 1000 + v * 10 + b] = float(f[6])
    samples = max(count.values())
    D = parse_snaps(snaps); L, _ = parse_lists(lists); lines = grid_lines(7)
    times = []
    for t in open(snaps):
        f = t.split()
        if f[0] == 'TIME':
            times.append((int(f[1]), int(f[2]), int(f[4]), width[int(f[3])] / samples * float(f[5]) * float(f[6])))
    cut, gap, big, t0 = {}, defaultdict(list), 0, time.time()
    for i in sorted(D):                       # parents have smaller ids
        d = D[i]; I = Instance(7, d, L[i], lines); b, w = bound(I); big = max(big, w)
        cut[i] = b < I.R - EPS; gap[d['depth']].append(b - I.R)
    dead = {}
    for i in sorted(D): dead[i] = cut[i] or dead.get(D[i]['parent'], False)
    # id < 0: the present test already rejects this node, so a new bound saves nothing there unless an ancestor is cut
    total = sum(c for *_, c in times); saved = alive = 0; bydepth = defaultdict(float)
    for i, par, dep, c in times:
        bydepth[dep] += c
        gone = dead[i] if i >= 0 else dead.get(par, False)
        if gone: saved += c
        # generous: a cut may come inside the board that creates a node, so only survivors at depth >= 2 surely cost
        elif i >= 0 and dep >= 2: alive += c
    per = ' '.join(f"d{k}: {sum(cut[i] for i in D if D[i]['depth'] == k)}/{len(gap[k])} cut, gap {min(gap[k]):.2f}..{max(gap[k]):.2f};" for k in sorted(gap))
    print(f"{probes.split('/')[-1]}: time {total:.3g}s by depth {', '.join(f'{k}:{v / total:.2f}' for k, v in sorted(bydepth.items()))} | {per} "
          f"largest clique {big} | saved {saved / total:.3f} | survivors {alive / total:.3f} | lp {time.time() - t0:.0f}s", flush=True)

if __name__ == '__main__':
    control(int(sys.argv[2]), sys.argv[3]) if sys.argv[1] == 'control' else main(*sys.argv[1:4])
