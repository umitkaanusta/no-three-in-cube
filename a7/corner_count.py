"""Agenda item 10: is 'every 6x6x6 corner holds <= K points' (K=60 is proven,
WRITEUP 'A sharp bound for dense corners') plus the axis caps and the central-plane
bound (|x=3|+|y=3|+|z=3| <= 38) contradictory at 75? CP-SAT feasibility only;
a FEASIBLE answer means the counting alone cannot exclude 75.
Usage: python3 -m a7.corner_count K [extra]   extra=1 adds 'some axis has all planes <= 13'."""
import sys
from itertools import product
from ortools.sat.python import cp_model
K = int(sys.argv[1]); extra = len(sys.argv) > 2 and sys.argv[2] == '1'
m = cp_model.CpModel(); R = range(7)
v = {p: m.NewBoolVar('') for p in product(R, R, R)}
m.Add(sum(v.values()) == 75)
for a, b in product(R, R):
    m.Add(sum(v[i, a, b] for i in R) <= 2); m.Add(sum(v[a, i, b] for i in R) <= 2); m.Add(sum(v[a, b, i] for i in R) <= 2)
for lo in product((0, 1), repeat=3):
    m.Add(sum(v[p] for p in v if all(lo[k] <= p[k] <= lo[k] + 5 for k in range(3))) <= K)
m.Add(sum(v[p] for p in v if p[0] == 3) + sum(v[p] for p in v if p[1] == 3) + sum(v[p] for p in v if p[2] == 3) <= 38)
if extra:
    ax = [m.NewBoolVar('') for _ in range(3)]; m.AddBoolOr(ax)
    for k in range(3):
        for h in R:
            m.Add(sum(v[p] for p in v if p[k] == h) <= 13).OnlyEnforceIf(ax[k])
s = cp_model.CpSolver(); s.parameters.num_workers = 4; s.parameters.max_time_in_seconds = 600
st = s.Solve(m); print('K', K, 'extra', extra, s.StatusName(st), f'{s.WallTime():.1f}s')
if st in (cp_model.OPTIMAL, cp_model.FEASIBLE):
    pts = [p for p in v if s.Value(v[p])]
    corners = [sum(all(lo[k] <= p[k] <= lo[k] + 5 for k in range(3)) for p in pts) for lo in product((0, 1), repeat=3)]
    print('corner counts', corners)
