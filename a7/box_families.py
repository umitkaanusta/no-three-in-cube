"""Five good triples under box ceiling nine: test families A and B on one axis.

Family A = {01k : k=2..6}, family B = {012,013,023,123,456} (x levels).
All 30 other triples are bad, so for each bad triple t the slab inequality
sum_y w_t(h_y,q_y) <= b_t holds. A y-plane is a bipartite x-z graph of
maximum degree two. For fixed x labels its cost over the bad triples depends
only on the x-degree vector d and the multigraph P of x pairs sharing a z:
h_t = sum of d over t, q_t = edges of P inside t. Realizable iff
deg_P(x) <= d_x and sum(d) - |P| <= 7 (distinct z columns).

Usage: python3 -m a7.box_families [weights]   (weights: recur | nb | file)
"""
import sys
from itertools import combinations, product, permutations
from a7.test_box_many import types, triples

RECUR = [-8927,-16441,-8927,-8284,-8136,-4576,-3983,-424,3136,169,3729,7288,5805,7881,12627,15000]
NB = [-12266,-25000,-15381,-9919,-9919,-5493,-5443,-469,5176,-21,5450,10449,8186,11419,15000,15000]
CERT = {'recur': (RECUR, 0), 'nb': (NB, 1)}

FAMILIES = {
    'A': [(0,1,k) for k in range(2,7)],
    'B': [(0,1,2),(0,1,3),(0,2,3),(1,2,3),(4,5,6)],
}
PAIRS = list(combinations(range(7),2))

def bad(fam):
    good = set(FAMILIES[fam])
    return [t for t in triples if t not in good]

def multigraphs(d):
    """All multisets of x-pairs (multiplicity <=2) with degrees <= d and z count <= 7."""
    cand = [p for p in PAIRS if d[p[0]] and d[p[1]]]
    out = []
    deg = [0]*7
    total = sum(d)
    def rec(i, edges):
        out.append(tuple(edges))
        for j in range(i, len(cand)):
            a, b = cand[j]
            if deg[a] < d[a] and deg[b] < d[b] and total - len(edges) - 1 >= 0:
                deg[a] += 1; deg[b] += 1
                edges.append((a,b))
                rec(j, edges)
                edges.pop()
                deg[a] -= 1; deg[b] -= 1
    rec(0, [])
    return [e for e in out if total - len(e) <= 7]

def plane_costs(tri_w):
    """tri_w: list of (triple, weight dict). Returns min cost per degree vector."""
    best = {}
    for d in product(range(3), repeat=7):
        hs = [(t, sum(d[x] for x in t), w) for t, w in tri_w]
        m = None
        for P in multigraphs(d):
            c = 0
            for t, h, w in hs:
                q = sum(1 for a, b in P if a in t and b in t)
                c += w[h, q]
            if m is None or c < m:
                m = c
        best[d] = m
    return best

def plane_costs_graphs(tri_w):
    """Independent check: relabel every unlabeled graph from box_planes by all x permutations."""
    from a7.box_planes import graphs
    best = {}
    for g in graphs(7):
        for p in set(permutations(range(7))):
            e = [(p[x], z) for x, z in g]
            d = [0]*7
            for x, _ in e: d[x] += 1
            c = 0
            for t, w in tri_w:
                ends = [z for x, z in e if x in t]
                c += w[len(ends), len(ends)-len(set(ends))]
            d = tuple(d)
            if d not in best or c < best[d]:
                best[d] = c
    return best

def master(best, fam, bound, target=75):
    """Exact integer minimum over seven planes (CP-SAT, integer coefficients)."""
    from ortools.sat.python import cp_model
    m = cp_model.CpModel()
    keys = list(best)
    n = {d: m.NewIntVar(0, 7, '') for d in keys}
    m.Add(sum(n.values()) == 7)
    m.Add(sum(n[d]*sum(d) for d in keys) == target)
    for x in range(7):
        s = sum(n[d]*d[x] for d in keys)
        m.Add(s <= 14)
        if fam == 'A' and x < 2:
            m.Add(s >= 11)
    obj = sum(n[d]*best[d] for d in keys)
    m.Minimize(obj)
    s = cp_model.CpSolver()
    s.parameters.num_workers = 8
    r = s.Solve(m)
    assert r == cp_model.OPTIMAL, s.StatusName(r)
    planes = [d for d in keys for _ in range(s.Value(n[d]))]
    return int(s.ObjectiveValue()), planes

if __name__ == '__main__':
    name = sys.argv[1] if len(sys.argv) > 1 else 'recur'
    wts, b = CERT[name]
    w = dict(zip(types, wts))
    for fam in 'AB':
        T = bad(fam)
        assert len(T) == 30
        best = plane_costs([(t, w) for t in T])
        val, planes = master(best, fam, b*30)
        sizes = [sum(d[x] for d in planes) for x in range(7)]
        print(fam, 'weights', name, 'min', val, 'bound', b*30,
              'EXCLUDED' if val > b*30 else 'survives', 'x sizes', sizes)
        for d in planes: print('   plane', d, best[d])
