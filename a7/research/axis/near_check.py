"""Read near.cpp output, check squares, reduce by cube symmetry and bound extensions."""
from itertools import combinations,product
from collections import Counter
from verify import check,collinear
from model import cube_group,apply
import sys

def images(S):
    return {tuple(sorted(apply(g,p,7) for p in S)) for g in cube_group()}

def analyze(S):
    taken=set(S)
    free=[p for p in product(range(7),repeat=3) if p not in taken and
          not any(collinear(p,a,b) for a,b in combinations(S,2))]
    latin=[p for p in free if all(sum(a==b for a,b in zip(p,q))<=1 for q in S)]
    # Partition candidates into cliques of incompatible additions.
    conflicts={p:set() for p in free}
    for p,q in combinations(free,2):
        if any(collinear(p,q,r) for r in S):
            conflicts[p].add(q)
            conflicts[q].add(p)
    remaining=set(free)
    groups=[]
    while remaining:
        options=remaining.copy()
        group=[]
        while options:
            p=max(options,key=lambda p:(len(conflicts[p]&options),len(conflicts[p]&remaining),p))
            group.append(p)
            remaining.remove(p)
            options &= conflicts[p]
        groups.append(group)
    return len(free),latin,len(S)+len(groups)

if __name__=='__main__':
    reps=set()
    for line in sys.stdin:
        if not line.startswith('found '):continue
        S=[tuple(map(int,p)) for p in line.split()[1:]]
        assert check(7,S)==47
        assert all(sum(i==j for i,j in zip(p,q))<=1 for p,q in combinations(S,2))
        reps.add(min(images(S)))
    print('classes',len(reps),'labelled',sum(len(images(s)) for s in reps))
    for S in sorted(reps):
        print('square',*(''.join(map(str,p)) for p in S))
        print('orbit',len(images(S)),'free, Latin extensions, bound',analyze(S))

def exact_extension(S):
    # At every node all candidates can separately join T.
    free=[p for p in product(range(7),repeat=3) if p not in S and
          not any(collinear(p,a,b) for a,b in combinations(S,2))]
    best=S
    def visit(T,C):
        nonlocal best
        if len(T)>len(best):best=T
        while len(T)+len(C)>len(best):
            p=C.pop()
            visit(T+(p,),[q for q in C if not any(collinear(p,q,r) for r in T)])
    visit(S,free)
    return check(7,best),sorted(set(best)-set(S))

if __name__=='__main__':
    for S in sorted(reps):
        print('maximum and additions',exact_extension(S))
