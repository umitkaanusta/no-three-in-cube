"""How much orientation freedom is left if the singleton orbits are known?"""
from collections import Counter
from itertools import combinations,product
from pathlib import Path
from random import Random
from time import monotonic
from a7 import test_budget
from model import IDENTITY, apply, compose, cube_group, grid_lines
from verify import check, load


def freedom(lines,core,singles,partner):
    # Name the two orientations relative to the supplied legal solution.
    # A merge means that the two singletons must flip together.
    root={p:p for p in singles}
    back={partner[p]:p for p in singles}
    implications=[]
    def merge(a,b):
        i,j=root[a],root[b]
        if i==j:
            return False
        for p in root:
            if root[p]==j:
                root[p]=i
        return True
    for line in lines:
        a,b=line.intersection(root),line.intersection(back)
        fixed=len(line & core)
        assert fixed+max(len(a),len(b))<=2
        if fixed and a and b:
            merge(next(iter(a)),back[next(iter(b))])
        elif not fixed:
            for p,q in combinations(a,2):
                implications.extend((p,q,back[r]) for r in b)
            for p,q in combinations(b,2):
                implications.extend((back[p],back[q],r) for r in a)
    binary=len(set(root.values()))
    while True:
        changed=False
        for p,q,r in implications:
            if root[p]==root[q]:
                changed |= merge(p,r)
        if not changed:
            break
    return binary,len(set(root.values())),root


def residual(n,g,lines,core,kept,partner,root):
    # Each largest component can be oriented toward the witness by a
    # single global flip. Break ties using the unordered orbit names.
    groups={}
    for p,r in root.items():
        groups.setdefault(r,set()).add(p)
    largest=min(groups.values(),key=lambda group:
                (-len(group),min(min(p,partner[p]) for p in group)),default=set())
    chosen=core|largest
    forbidden=set()
    for line in lines:
        if len(line&chosen)==2:
            forbidden.update(line-chosen)
    # All fixed cells and double orbits are specified by the core.
    unused=set(product(range(n),repeat=3))-core-set(kept)-{partner[p] for p in kept}
    viable=0
    for p in unused:
        q=apply(g,p,n)
        if p<q and (p not in forbidden or q not in forbidden):
            viable+=1
    return len(largest),viable


def survey(n,sets):
    start=monotonic()
    lines=list(map(set,grid_lines(n)))
    ops=[g for g in cube_group() if g!=IDENTITY and compose(g,g)==IDENTITY]
    assert len(ops)==19
    rng=Random(17)
    remaining=set(sets)
    stats=Counter()
    while remaining:
        s=min(remaining)
        images={tuple(sorted(t)) for t in test_budget.images(n,s)}
        assert images<=remaining
        remaining-=images
        s=set(s)
        for g in ops:
            partner={p:apply(g,p,n) for p in s}
            core=s.intersection(partner.values())
            other=sorted(s-core)
            if not other:
                continue
            both=freedom(lines,core,other,partner)[:2]
            rng.shuffle(other)
            kept=other[:2*len(other)//3]
            binary,closed,root=freedom(lines,core,kept,partner)
            largest,viable=residual(n,g,lines,core,kept,partner,root)
            need=len(other)-len(kept)
            assert viable>=need
            stats[len(core),len(other),*both,len(kept),binary,closed,largest,need,viable,viable-need]+=1
    print('fold',n,'sets',len(sets),'proper folds by representative',sum(stats.values()),
          'elapsed',round(monotonic()-start,3))
    for i,name in enumerate(['core','singles','binary','closure','partial singles','partial binary','partial closure',
                             'largest partial group','needed','viable','extra']):
        values=sorted(t[i] for t,w in stats.items() for _ in range(w))
        print(name,'min/median/max',values[0],values[len(values)//2],values[-1],'one',values.count(1))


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
