"""Lower certificates for nonidentity overlap via small subgroup orbits."""
from collections import Counter,defaultdict
from itertools import product,combinations
from fractions import Fraction
from math import ceil
from time import monotonic
from ortools.linear_solver import pywraplp
from model import cube_group,apply,compose,IDENTITY
from verify import collinear

G=cube_group()
I=[g for g in G if g!=IDENTITY and compose(g,g)==IDENTITY]
H=[g for g in G if g[0][2]==2]
def kind(g):
    p,s=g
    if p==(0,1,2):return s.count(-1)-1
    fixed=next(i for i in range(3) if p[i]==i)
    assert compose(g,g)==IDENTITY
    return 3+(s[fixed]<0)

def orbits(n,group):
    left=set(product(range(n),repeat=3))
    while left:
        p=min(left)
        part=sorted({apply(g,p,n) for g in group})
        left.difference_update(part)
        yield part

def average(n,k):
    costs=sorted(48*(2*i+1)//len(o) for o in orbits(n,G) for i in range(len(o)))
    return Fraction(sum(costs[:k])-k,47)

def tables(n):
    # H fixes the third axis as a direction, and contains 11 involutions.
    gs=[[g for g in H if g in I and kind(g)==j] for j in range(5)]
    for cells in orbits(n,H):
        length=len(cells)
        # Zero through two points permitted on each line in this orbit.
        triples=[sum(1<<i for i in t) for t in combinations(range(length),3)
                 if collinear(*(cells[i] for i in t))]
        # Each class cost is K times the mean intersection in H.
        K=6
        base=[]
        for group in gs:
            dest=[[cells.index(apply(g,p,n)) for p in cells] for g in group]
            sums=[0]*(1<<length)
            for m in range(1,1<<length):
                low=m&-m
                rest=m^low
                i=low.bit_length()-1
                sums[m]=sums[rest]+(K//len(group))*sum(
                    1 if d[i]==i else 2*((rest>>d[i])&1) for d in dest)
            base.append(sums)
        opts=set()
        for m in range(1<<length):
            if any(m&t==t for t in triples):continue
            opts.add((m.bit_count(),*(row[m] for row in base)))
        yield sorted(opts)

def bound(n,k,verbose=False):
    start=monotonic()
    opts=list(tables(n))
    # Pick a convex combination of the five averages, plus a multiplier
    # for cardinality. The LP only suggests integers for the certificate.
    lp=pywraplp.Solver.CreateSolver('GLOP')
    w=[lp.NumVar(0,1,'') for _ in range(5)]
    lp.Add(sum(w)==1)
    v=lp.NumVar(-100,100,'')
    mins=[]
    for rows in opts:
        t=lp.NumVar(-10000,10000,'')
        mins.append(t)
        for a,*b in rows:
            lp.Add(t<=sum(x*y for x,y in zip(w,b))-v*a)
    lp.Maximize(sum(mins)+k*v)
    assert lp.Solve()==lp.OPTIMAL
    W=[max(0,round(x.solution_value()*100000)) for x in w]
    V=round(v.solution_value()*100000)
    exact=certificate(opts,k,W,V)
    if verbose:print('certificate',n,k,len(opts),sum(map(len,opts)),W,V,exact,float(exact),'all',average(n,k),'secs',round(monotonic()-start,3),flush=True)
    return exact

def certificate(opts,k,W,V):
    assert min(W)>=0 and sum(W)>0
    ans=k*V
    for rows in opts:
        ans+=min(sum(x*y for x,y in zip(W,b))-V*a for a,*b in rows)
    return Fraction(ans,6*sum(W))

if __name__=='__main__':
    for n,k in [(3,16),(4,28),(5,40),(7,75)]:bound(n,k,True)
