"""Exact l(n) by CP-SAT; with a second argument, only ask whether that size is attained.
venv/bin/python a7/research/axis/latin_exact.py n [size]"""
import sys; from itertools import product; from math import gcd; from ortools.sat.python import cp_model
n=int(sys.argv[1]);m=cp_model.CpModel();x={p:m.NewBoolVar('') for p in product(range(n),repeat=3)}
for d in product(range(-n+1,n),repeat=3):
    if d<=(0,0,0) or gcd(*d)!=1: continue
    ax=sum(map(bool,d))==1
    for p in x:
        if tuple(a-b for a,b in zip(p,d)) in x: continue
        l=[];q=p
        while q in x: l.append(x[q]);q=tuple(a+b for a,b in zip(q,d))
        if len(l)>2 or ax and len(l)>1: m.Add(sum(l)<=(1 if ax else 2))
if len(sys.argv)>2: m.Add(sum(x.values())==int(sys.argv[2]))
else: m.Maximize(sum(x.values()))
s=cp_model.CpSolver();s.parameters.max_time_in_seconds=40;s.parameters.num_workers=4
r=s.Solve(m);print(n,s.StatusName(r),s.ObjectiveValue(),s.BestObjectiveBound())
