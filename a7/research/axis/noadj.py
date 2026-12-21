"""Axis-legal (and more) sets with no two adjacent branch points.
venv/bin/python a7/research/axis/noadj.py N R SECONDS [seed]
R = 0: axis caps only; 1: + every line inside a coordinate plane;
2: + every oblique line whose direction has entries in {-1,0,1}."""
import sys
from itertools import product,combinations
from math import gcd
from ortools.sat.python import cp_model
sys.path[:0]=['.']
n=7
def glines():
    seen={}
    for d in product(range(-6,7),repeat=3):
        if d<=(0,0,0) or gcd(*d)!=1: continue
        for p in product(range(n),repeat=3):
            q=tuple(a-b for a,b in zip(p,d))
            if all(0<=x<n for x in q): continue
            l=[]; q=p
            while all(0<=x<n for x in q): l.append(q); q=tuple(a+b for a,b in zip(q,d))
            if len(l)>2: yield d,l
def run(N,R,sec,seed=0,adjmax=0,log=False):
    m=cp_model.CpModel(); P=list(product(range(n),repeat=3))
    x={p:m.NewBoolVar('') for p in P}
    dbl={}
    for d,l in glines():
        nz=sum(map(bool,d))
        if nz==1:
            i=[bool(t) for t in d].index(True); k=(i,l[0][:i]+l[0][i+1:])
            D=m.NewBoolVar(''); Z=m.NewBoolVar('')
            s=sum(x[p] for p in l); m.Add(s<=1+D); m.Add(s>=2*D); dbl[k]=D
        elif (R>=1 and nz==2) or (R>=2 and max(map(abs,d))==1): m.Add(sum(x[p] for p in l)<=2)
    m.Add(sum(x.values())==N)
    b={}
    for p in P:
        ds=[dbl[i,p[:i]+p[i+1:]] for i in range(3)]
        v=b[p]=m.NewBoolVar('')
        # branch point: occupied, all three lines doubled
        m.AddBoolOr([v,x[p].Not()]+[t.Not() for t in ds])
    for i in range(3):
        for r in product(range(n),repeat=2):
            m.Add(sum(b[r[:i]+(t,)+r[i:]] for t in range(n))<=1)
    s=cp_model.CpSolver(); s.parameters.max_time_in_seconds=sec; s.parameters.num_workers=3; s.parameters.random_seed=seed
    r=s.Solve(m); print(s.StatusName(r),round(s.WallTime(),1),flush=True)
    if r in(2,4): return [p for p in P if s.Value(x[p])]
if __name__=='__main__':
    from a7.research.axis.invariants import inv
    a=list(map(int,sys.argv[1:])); S=run(*a)
    if S: print(inv(S,7)); print(' '.join('%d%d%d'%p for p in S))
