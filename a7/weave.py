"""Separate the rigid seven-triple cases by matching row AND column histograms.

The LP proposes weights. Integer verification is done by check_weave.
Run after generating m27..m33 with weave_slabs.cpp in build/a7/weave.
"""
from collections import Counter
from itertools import combinations
from pathlib import Path
from time import monotonic
import json
from ortools.linear_solver import pywraplp
from ortools.sat.python import cp_model

root=Path('build/a7/weave')
pairs=list(combinations(range(7),2))
sites=pairs+[(i,) for i in range(7)]
triples=list(combinations(range(7),3))
A=[(0,1,k) for k in range(2,7)]+[(0,2,3),(1,2,3)]
NF=[(0,1,5),(0,1,6),(0,5,6),(1,2,3),(1,2,4),(1,3,4),(2,3,4)]
profiles=[(12,12,12,12,9,9,9),(13,13,10,10,9,10,10),
          (13,13,11,11,9,9,9),(13,14,10,11,9,9,9),(10,12,11,11,11,10,10)]
def bad(p):
    return [t for t in triples if t not in (NF if p==profiles[-1] else A)]

def solutions(p,cap=5):
    from a7.box_pair_budget import caps
    Q=caps()
    md=cp_model.CpModel()
    e={ij:md.NewIntVar(0,cap,'') for ij in pairs}
    for i in range(7):md.Add(sum(v for ij,v in e.items() if i in ij)<=p[i])
    for t in bad(p):md.Add(sum(e[ij] for ij in combinations(t,2))<=Q[sum(p[i] for i in t)])
    md.Add(sum(e.values())>=26)
    out=[]
    class Collect(cp_model.CpSolverSolutionCallback):
        def on_solution_callback(self):
            out.append([self.Value(v) for v in e.values()])
    s=cp_model.CpSolver()
    s.parameters.enumerate_all_solutions=True
    s.parameters.num_workers=1
    status=s.Solve(md,Collect())
    assert status==cp_model.OPTIMAL
    print('edges',p,len(out),s.NumBranches(),flush=True)
    return sorted(out)

def catalogue():
    bykey={}
    for n in range(27,34):
        key=n,35-n+(n==27)
        opts=set()
        for line in (root/f'm{n}').read_text().splitlines():
            m=[list(map(int,row)) for row in line.split()]
            assert (sum(map(sum,m)),sum(r.count(2) for r in m))==key
            opts.add(tuple(sorted(10*sum(r)+r.count(2) for r in m+list(zip(*m)))))
        bykey[key]=sorted(opts)
    return bykey

def inventory(p,e):
    single=[p[i]-sum(a for ij,a in zip(pairs,e) if i in ij) for i in range(7)]
    return e+single+[sum(e)-26]

def options(p,e,cat):
    out={}
    for t in bad(p):
        key=sum(p[i] for i in t),sum(e[pairs.index(ij)] for ij in combinations(t,2))
        if key in cat:out[t]=cat[key]
    return out

def planes(stock,opts):
    # A perpendicular plane is seven sites, each bearing 0, 1 or 2 heights.
    # For any tracked triple its contribution is a row type (h,q).
    allowed=[{x for a in lst for x in a} for lst in opts.values()]
    look=[(t,[pairs.index(ij) for ij in combinations(t,2)]) for t in opts]
    cells=sites+[()]
    available=[i for i,v in enumerate(stock) if v]
    d=[0]*7
    cnt=[0]*len(stock)
    def rec(j,k):
        if k==7:
            codes=[]
            for choices,((a,b,c),(i,l,m)) in zip(allowed,look):
                v=10*(d[a]+d[b]+d[c])+cnt[i]+cnt[l]+cnt[m]
                if v not in choices:return
                codes.append(v)
            yield tuple(cnt),tuple(codes)
            return
        for pos in range(j,len(available)):
            i=available[pos]
            if cnt[i]>=stock[i] or any(d[x]>=2 for x in cells[i]):continue
            cnt[i]+=1
            for x in cells[i]:d[x]+=1
            yield from rec(pos,k+1)
            for x in cells[i]:d[x]-=1
            cnt[i]-=1
    yield from rec(0,0)

def certify(p,e,cat):
    stock=inventory(p,e)
    opts=options(p,e,cat)
    assert min(stock)>=0 and sum(stock)==49
    lp=pywraplp.Solver.CreateSolver('GLOP')
    site=[lp.NumVar(-1,1,'') for _ in stock]
    row=[{v:lp.NumVar(-1,1,'') for v in sorted(set(x for a in lst for x in a))}
         for lst in opts.values()]
    top=[lp.NumVar(-14,14,'') for _ in row]
    for z,ws,lst in zip(top,row,opts.values()):
        for a in lst:lp.Add(z>=sum(ws[x] for x in a))
    low=lp.NumVar(-42,42,'')
    count=0
    for inv,code in planes(stock,opts):
        count+=1
        c=lp.Constraint(0,lp.infinity())
        c.SetCoefficient(low,-1)
        for v,n in zip(site,inv):
            if n:c.SetCoefficient(v,n)
        for ws,x in zip(row,code):c.SetCoefficient(ws[x],1)
    lp.Maximize(14*low-2*sum(n*v for n,v in zip(stock,site))-sum(top))
    assert lp.Solve()==lp.OPTIMAL
    if lp.Objective().Value()<1e-6:return count,None
    def rnd(x):return round(x.solution_value()*1000000)
    return count,[list(map(rnd,site)),[{x:rnd(v) for x,v in ws.items()} for ws in row]]

if __name__=='__main__':
    start=monotonic()
    cat=catalogue()
    for i,p in enumerate(profiles):
        total=0
        with (root/f'proof{i}.jsonl').open('w') as f:
            for e in solutions(p):
                n,proof=certify(p,e,cat)
                if proof is None:print('OPEN',e)
                total+=n
                print(json.dumps([e,proof]),file=f,flush=True)
        print('plane candidates',total,'seconds',monotonic()-start,flush=True)
