"""Largest legal superset of each set on stdin (one per line, cells as digit triples).
.../fullsquare 6 1 | venv/bin/python a7/research/axis/extend.py 6     (from the repository root)"""
import sys; sys.path[:0]=['.','a7/research/elegant']
from collections import Counter
from math import gcd
from ortools.sat.python import cp_model
from a7.research.axis.closure import free
def extend(A,n,sec=8):
    F=free(A,n); X=F|set(A); m=cp_model.CpModel(); x={p:m.NewBoolVar('') for p in F}; seen=set()
    for p in F:
        for q in X:
            if p==q: continue
            d=tuple(b-a for a,b in zip(p,q)); g=gcd(*d); d=tuple(t//g for t in d)
            if d<(0,0,0): d=tuple(-t for t in d)
            r=p
            while all(0<=t-s<n for t,s in zip(r,d)): r=tuple(t-s for t,s in zip(r,d))
            if (r,d) in seen: continue
            seen.add((r,d)); l=[]
            while all(0<=t<n for t in r): l.append(r); r=tuple(t+s for t,s in zip(r,d))
            k=sum(t in A for t in l); f=[x[t] for t in l if t in x]
            if len(f)+k>2: m.Add(sum(f)<=2-k)
    m.Maximize(sum(x.values())); s=cp_model.CpSolver(); s.parameters.num_workers=1; s.parameters.max_time_in_seconds=sec
    r=s.Solve(m); return len(F),len(A)+round(s.ObjectiveValue()),len(A)+int(s.BestObjectiveBound()+1e-6)
if __name__=='__main__':
    n=int(sys.argv[1]); R=Counter()
    for l in sys.stdin:
        A={tuple(map(int,w)) for w in l.split() if w.isdigit()}
        if A: R[(len(A),)+extend(A,n)]+=1
    print('(size, free cells, best superset found, upper bound): count'); [print(k,v) for k,v in sorted(R.items())]
