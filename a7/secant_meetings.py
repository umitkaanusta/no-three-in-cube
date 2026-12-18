"""Measure the integer collision inequality on known optima. No upper bound on a(7)."""
from collections import Counter, defaultdict
from fractions import Fraction
from itertools import combinations, product
from math import comb, gcd
from pathlib import Path
from time import monotonic

from a7 import test_budget
from model import grid_lines
from verify import load, check


def plane(h, d, e):
    a,b,c = (d[1]*e[2]-d[2]*e[1], d[2]*e[0]-d[0]*e[2], d[0]*e[1]-d[1]*e[0])
    g = gcd(a,b,c)
    assert g
    g = g if (a,b,c) > (0,0,0) else -g
    return a//g,b//g,c//g,(a*h[0]+b*h[1]+c*h[2])//g


def bound(seq):
    # 1[b>0] >= (r*b - binom(b,2))/binom(r+1,2).
    B=sum(seq)
    C=sum(comb(v,2) for v in seq)
    return max([Fraction(0)]+[Fraction(r*B-C,comb(r+1,2)) for r in range(1,max(seq)+1)])


def analyze(n,lines,s):
    hits={p:[] for p in product(range(n),repeat=3) if p not in s}
    planes=Counter()
    for line in lines:
        ends=s.intersection(line)
        assert len(ends)<=2
        if len(ends)==2:
            d=tuple(a-b for a,b in zip(line[0],line[1]))
            for h in line:
                if h not in ends:
                    hits[h].append(d)
    classes=defaultdict(list)
    for h,directions in hits.items():
        counts=Counter()
        for d,e in combinations(directions,2):
            counts[plane(h,d,e)]+=1
        planes.update(counts)
        orbit=tuple(sorted(min(i,n-1-i) for i in h))
        classes[orbit].append(len(directions))
    b=list(map(len,hits.values()))
    assert min(b)>0 and sum(planes.values())==sum(comb(v,2) for v in b)
    return (sum(b),sum(planes.values()),len(hits)-bound(b),
            len(hits)-sum(map(bound,classes.values())))


def survey(n,sets):
    start=monotonic()
    lines=grid_lines(n)
    remaining=set(sets)
    groups=Counter()
    while remaining:
        s=next(iter(remaining))
        images={tuple(sorted(t)) for t in test_budget.images(n,s)}
        assert images<=remaining
        remaining-=images
        groups[analyze(n,lines,set(s))]+=len(images)
    print('n',n,'sets',sum(groups.values()),'seconds',round(monotonic()-start,3))
    for i,name in enumerate(('incidences','collisions','global gap','orbit gap')):
        print(name,'range',float(min(t[i] for t in groups)),float(max(t[i] for t in groups)),
              'gap < 1 count' if i>=2 else '',sum(w for t,w in groups.items() if t[i]<1) if i>=2 else '')
    if n==7:
        print('exact',list(groups))


if __name__=='__main__':
    test_budget.root=Path('build/a7/ties3')
    for n,k,num in [(3,16,2),(4,28,14),(5,40,4898)]:
        assert not test_budget.solve(n,k+1)
        sets=test_budget.solve(n,k)
        assert len(sets)==num
        if n==5:
            assert sets==set().union(*(test_budget.orbit(s) for s in test_budget.search(40,2)))
        survey(n,sets)
    n,s=load('results/n7.txt')
    assert check(n,s)==74
    survey(n,{tuple(sorted(t)) for t in test_budget.images(n,s)})
