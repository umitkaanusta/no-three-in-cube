"""Large-neighbourhood search for big no-three-in-line sets (constructive, sampling).

Usage: PYTHONPATH=. .venv/bin/python a7/lns.py n seedfile target seconds rng [out]

Start from a set (file of "x y z" lines, an optional leading n line and
# comments, or 'greedy'). Each step frees a structured region R, keeps
S - R fixed, and asks CP-SAT for the most points in R with no three
collinear together with the fixed points. Larger results are accepted;
equal ones are accepted too, using random tie-breaking weights so the
walk moves along the plateau. Every accepted set is rechecked from scratch
with verify.check. Any set of size >= target is appended to out.
"""
import random, sys, time
from ortools.sat.python import cp_model
from model import grid_lines
from verify import check
from model import cube_group, apply


def load(path, n):
    pts = []
    for t in open(path):
        f = t.split()
        if len(f) == 3 and not t.startswith('#'):
            pts.append(tuple(map(int, f)))
    assert check(n, pts) == len(pts)
    return set(pts)


def main():
    n, seed, target, seconds, rs = int(sys.argv[1]), sys.argv[2], int(sys.argv[3]), float(sys.argv[4]), int(sys.argv[5])
    out = sys.argv[6] if len(sys.argv) > 6 else None
    rng = random.Random(rs)
    cells = [(x, y, z) for x in range(n) for y in range(n) for z in range(n)]
    lines = [tuple(L) for L in grid_lines(n)]
    through = {c: [] for c in cells}
    for L in lines:
        for c in L:
            through[c].append(L)
    S = set() if seed == 'greedy' else load(seed, n)
    if seed == 'greedy':
        order = cells[:]
        rng.shuffle(order)
        for c in order:
            if all(sum(p in S for p in L) < 2 for L in through[c]):
                S.add(c)
    best = len(S)
    print(f'start {len(S)}', flush=True)

    def region():
        kind = rng.randrange(6)
        a = rng.randrange(3)
        if kind == 0:   # two adjacent planes
            h = rng.randrange(n - 1)
            return kind, {c for c in cells if c[a] in (h, h + 1)}
        if kind == 1:   # three planes, any directions
            picks = {(rng.randrange(3), rng.randrange(n)) for _ in range(3)}
            return kind, {c for c in cells if any(c[b] == h for b, h in picks)}
        if kind == 2:   # sub-box
            k = n - 2 if n > 5 else n - 1
            o = [rng.randrange(n - k + 1) for _ in range(3)]
            return kind, {c for c in cells if all(o[i] <= c[i] < o[i] + k for i in range(3))}
        if kind == 3:   # ball around a random point
            p = rng.choice(cells)
            return kind, {c for c in cells if max(abs(c[i] - p[i]) for i in range(3)) <= 2}
        if kind == 4:   # two parity classes
            ks = rng.sample(range(8), 2)
            return kind, {c for c in cells if (c[0] % 2) * 4 + (c[1] % 2) * 2 + c[2] % 2 in ks}
        # random points removed together with a random plane
        h = rng.randrange(n)
        R = {c for c in cells if c[a] == h}
        R |= set(rng.sample(sorted(S), min(len(S), 12)))
        R |= {c for p in list(R & S) for c in cells if max(abs(c[i] - p[i]) for i in range(3)) <= 1}
        return kind, R

    start = time.time()
    steps = improves = moves = proven = 0
    import os
    down = float(os.environ.get('DOWN', '0'))
    tabu = {}
    solve_time = 0.0
    # CATALOG=file: append each new symmetry class of size >= CATALOG_MIN visited.
    catalog = os.environ.get('CATALOG')
    catalog_min = int(os.environ.get('CATALOG_MIN', '73'))
    group = list(cube_group())
    seen = set()
    if catalog and os.path.exists(catalog):
        seen = {tuple(tuple(map(int, c)) for c in t.split()[1:]) for t in open(catalog)}
    while time.time() - start < seconds:
        # Tabu kick (DOWN): drop a random point and forbid it for 10 steps.
        if down and len(S) >= best - 1 and rng.random() < down:
            p = rng.choice(sorted(S))
            S = S - {p}
            tabu[p] = steps + 10
        kind, R = region()
        F = S - R
        allowed = [c for c in R if tabu.get(c, -1) < steps and all(sum(p in F for p in L) < 2 for L in through[c] if c in L)]
        m = cp_model.CpModel()
        x = {c: m.NewBoolVar('') for c in allowed}
        touched = {L for c in allowed for L in through[c]}
        for L in touched:
            f = sum(p in F for p in L)
            vs = [x[c] for c in L if c in x]
            if vs and f + len(vs) >= 3:
                m.Add(sum(vs) <= 2 - f)
        m.Maximize(sum((100000 + rng.randrange(100)) * x[c] for c in allowed))
        for c in allowed:
            m.AddHint(x[c], c in S)
        s = cp_model.CpSolver()
        s.parameters.max_time_in_seconds = 20
        s.parameters.num_workers = 1
        r = s.Solve(m)
        solve_time += s.WallTime()
        steps += 1
        proven += r == cp_model.OPTIMAL
        if r not in (cp_model.OPTIMAL, cp_model.FEASIBLE):
            continue
        T = F | {c for c in allowed if s.Value(x[c])}
        if len(T) < len(S):
            continue
        assert check(n, sorted(T)) == len(T)
        if len(T) > len(S):
            improves += 1
        elif T != S:
            moves += 1
        S = T
        if catalog and len(S) >= catalog_min:
            key = min(tuple(sorted(apply(g, p, n) for p in S)) for g in group)
            if key not in seen:
                seen.add(key)
                with open(catalog, 'a') as fh:
                    fh.write(f'{len(S)} ' + ' '.join(f'{a}{b}{c}' for a, b, c in key) + '\n')
        if len(S) > best:
            best = len(S)
            print(f'{time.time() - start:.0f}s step {steps} kind {kind} size {best}', flush=True)
        if len(S) >= target and out:
            with open(out, 'a') as fh:
                fh.write(' '.join(f'{a}{b}{c}' for a, b, c in sorted(S)) + '\n')
            print('FOUND', len(S), flush=True)
            return
    print(f'done steps {steps} improves {improves} classes {len(seen)} plateau-moves {moves} proven-optimal {proven} solver {solve_time:.0f}s best {best} final {len(S)} {time.time() - start:.0f}s', flush=True)


if __name__ == '__main__':
    main()
