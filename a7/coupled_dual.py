"""For a fixed D try to prove all choices of plane graphs fail.
A nonnegative integer combination of the 60 inequalities must have
nonpositive residual. Minimize that combination exactly per plane."""
from functools import lru_cache
import numpy as np
from a7.box_families import multigraphs,PAIRS
from a7.coupled_boxes import certs,orbits,triples

@lru_cache(None)
def patterns(d):
    pairs=multigraphs(d)
    P=np.array([[p.count(e) for e in PAIRS] for p in pairs],dtype=np.int8)
    incidence=np.array([[int(a in t and b in t) for t in triples] for a,b in PAIRS],dtype=np.int8)
    Q=P@incidence
    cost=np.empty((len(pairs),35,2),dtype=np.int32)
    for j,t in enumerate(triples):
        h=sum(d[i] for i in t)
        for i,(w,b) in enumerate(certs):
            cost[:,j,i]=np.array([w[h,q]-b for q in range(h//2+1)])[Q[:,j]]
    return cost

@lru_cache(256)
def plane(d,f):
    order=sorted(range(7),key=d.__getitem__)
    idx=[triples.index(tuple(sorted(order.index(i) for i in t))) for group in orbits(f) for t in group]
    return np.ascontiguousarray(patterns(tuple(sorted(d)))[:,idx,:].reshape(-1,60))

def reject(D,f,steps=40):
    planes=[plane(d,f) for d in zip(*D)]
    lam=np.ones(60,dtype=np.int64)
    cumulative=np.zeros(60,dtype=np.int64)
    for i in range(steps):
        best=sum(P[(P@lam).argmin()] for P in planes)
        if best@lam>0:return True
        cumulative+=best
        lam=cumulative.clip(0)
        if not lam.any():break
    return False

def separate(D,f):
    """Find multipliers by LP. Accept only an integer-checked rejection."""
    from ortools.linear_solver import pywraplp
    planes=[plane(d,f) for d in zip(*D)]
    lp=pywraplp.Solver.CreateSolver('GLOP')
    x=[lp.NumVar(0,1,'') for _ in range(60)]
    lp.Add(sum(x)==1)
    z=[lp.NumVar(-25001,15001,'') for _ in range(7)]
    lp.Maximize(sum(z))
    for _ in range(100):
        if lp.Solve()!=lp.OPTIMAL or lp.Objective().Value()<=1e-6:return False
        a=np.array([v.solution_value() for v in x])
        lam=np.rint(10000000*a).astype(np.int64)
        rows=[P[(P@lam).argmin()] for P in planes]
        if sum(r@lam for r in rows)>0:return True
        for var,r,current in zip(z,rows,[v.solution_value() for v in z]):
            if r@a<current-1e-7:
                ct=lp.Constraint(-lp.infinity(),0)
                ct.SetCoefficient(var,1)
                for v,k in zip(x,r):ct.SetCoefficient(v,-int(k))
    return False
