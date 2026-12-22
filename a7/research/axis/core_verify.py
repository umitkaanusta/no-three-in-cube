"""Cross-check with CP-SAT and direct cross products, no symmetry reduction."""
from itertools import combinations,product
from ortools.sat.python import cp_model as cp
from verify import collinear,check

with open('a7/research/shared/archive7.txt') as f:
    W={tuple(map(int,w)) for w in next(f).split()[3:]}
assert check(7,W)==74
def run(model):
    solver=cp.CpSolver()
    solver.parameters.num_workers=1
    solver.parameters.max_time_in_seconds=30
    status=solver.Solve(model)
    assert status in (cp.OPTIMAL,cp.INFEASIBLE),solver.StatusName(status)
    return solver if status==cp.OPTIMAL else None
# Count independent sets by their size with a vertex elimination order.
from a7.research.axis.cores import maximum_sets
from itertools import product
E=[(p,q) for p,q in combinations(W,2) if sum(i==j for i,j in zip(p,q))==2]
base=2**75
f=[((p,),{(0,):1,(1,):base}) for p in W]
f.extend(((p,q),{(a,b):1-a*b for a,b in product((0,1),repeat=2)}) for p,q in E)
from math import prod
left=set(W)
while left:
    def neighbors(p):
        return set().union(*(v for v,d in f if p in v))-{p}
    p=min(left,key=lambda p:len(neighbors(p)))
    scope=tuple(neighbors(p))
    left.remove(p)
    use=[(v,d) for v,d in f if p in v]
    f=[(v,d) for v,d in f if p not in v]
    m={}
    for a in product((0,1),repeat=len(scope)):
        x=dict(zip(scope,a))
        m[a]=0
        for b in (0,1):
            x[p]=b
            m[a]+=prod(d[tuple(x[i] for i in v)] for v,d in use)
    f.append((scope,m))
assert prod(d[()] for v,d in f)//base**38==60
cores=set(maximum_sets(frozenset(W)))
assert all(len(C)==38 and not any(a in C and b in C for a,b in E) for C in cores)
assert len(cores)==60
common=frozenset.intersection(*cores)
print('cores',len(cores),'common',len(common),flush=True)
free=[p for p in product(range(7),repeat=3) if p not in common and
      not any(collinear(p,a,b) for a,b in combinations(common,2))]
m=cp.CpModel()
x={p:m.NewBoolVar('') for p in free}
for p,q in combinations(free,2):
    if any(collinear(p,q,r) for r in common):m.Add(x[p]+x[q]<=1)
for a,b,c in combinations(free,3):
    if collinear(a,b,c):m.Add(x[a]+x[b]+x[c]<=2)
m.Add(sum(x.values())>=74-len(common))
m.Add(sum(x[p] for p in free if p not in W)>=1)
selectors=[]
for C in cores:
    y=m.NewBoolVar('')
    selectors.append(y)
    for p in C-common:m.Add(x[p]>=y)
m.Add(sum(selectors)>=1)
assert run(m) is None
print('no alternative completion')
