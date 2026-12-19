"""Exact checks on results/n7.txt, including an erasure in a second view."""
from itertools import product
from collections import Counter
from time import monotonic
from a7.test_partial import run,job,load,check
from a7.test_views import run as two

def rotations(s):
    for d in range(3):
        pts=sorted(tuple(p[d:]+p[:d]) for p in s)
        for mode in [2,0]:
            start=monotonic()
            cut,n,c,sol=next(run(7,job(7,pts,[]),mode,15000000,True))
            assert not cut and sol==[tuple(pts)]
            print('two',d,mode,n,c,round(monotonic()-start,3),flush=True)

def erased(pts,a,b):
    # Keep first two local coordinates' projection. Hide a x b in
    # the first/third view, retaining the seven third-coordinate totals.
    counts=Counter((x,z) for x,y,z in pts)
    rows=[sum(counts[x,z] for z in b) for x in a]
    cols=[sum(counts[x,z] for x in a) for z in b]
    choices=[[v for v in product(range(3),repeat=len(b)) if sum(v)==r] for r in rows]
    for m in product(*choices):
        if list(map(sum,zip(*m)))!=cols:continue
        c=counts.copy()
        for x,row in zip(a,m):
            for z,k in zip(b,row):c[x,z]=k
        # two_views reads margins only. These tuples encode two vectors
        # per x and are not intended as a legal configuration.
        data=[]
        for x in range(7):
            yvals=[y for i,y,_ in pts if i==x]
            zvals=[z for z in range(7) for _ in range(c[x,z])]
            assert len(yvals)==len(zvals)
            data.extend((x,y,z) for y,z in zip(yvals,zvals))
        yield data

if __name__=='__main__':
    _,s=load('results/n7.txt')
    rotations(s)
    pts=sorted((y,z,x) for x,y,z in s)
    jobs=list(erased(pts,(1,2,6),(0,1,6)))
    assert len(jobs)==25
    start=monotonic()
    hits,stats=two(7,jobs,2,5000000,True)
    assert tuple(pts) in hits and all(check(7,p)==74 for p in hits)
    print('erasure',len(jobs),'cut',sum(r[0] for r in stats),'nodes',
          sum(r[1] for r in stats),'hits',len(hits),round(monotonic()-start,3),flush=True)
    for i,r in enumerate(stats):print(i,*r[:3])
