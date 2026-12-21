"""Validate every (M,J) case, then test two-point exchanges on complete sets."""
from collections import Counter
from os import environ
from itertools import combinations
from pathlib import Path
from subprocess import check_output
from a7.test_rectangles import orbit, search
from verify import check,load
from model import grid_lines

root=Path('build/a7/budget')


def solve(n,k):
    sets=set()
    for M in range((k+n-1)//n,2*n+1):
        for j in range((n+1)//2):
            lines=check_output([root/f'b{n}',str(k),str(M),str(j)],text=True,timeout=90).splitlines()
            print(n,lines[-1],flush=True)
            assert lines[-1].startswith('DONE ') and len(lines)-1==int(lines[-1].split()[-3])
            for line in lines[:-1]:
                tag,*coords=line.split()
                s=tuple(tuple(map(int,c)) for c in coords)
                assert tag=='SET' and check(n,s)==k
                sets.update({tuple(sorted(p)) for p in images(n,s)})
    print('expanded',n,k,len(sets),flush=True)
    return sets


def images(n,s):
    from model import apply,cube_group
    return ([apply(g,p,n) for p in s] for g in cube_group())


def maximum(n,s):
    return max(Counter((d,p[d]) for d in range(3) for p in s).values())


def graph(n,sets):
    sets=sorted(sets)
    masks=[sum(1<<(x*n*n+y*n+z) for x,y,z in s) for s in sets]
    sizes=[maximum(n,s) for s in sets]
    parent=list(range(len(masks)))
    def find(i):
        while i!=parent[i]:
            parent[i]=parent[parent[i]]
            i=parent[i]
        return i
    edges=0
    for i,m in enumerate(masks):
        for j in range(i):
            if (m^masks[j]).bit_count()<=4:
                edges+=1
                parent[find(i)]=find(j)
    full={find(i) for i,v in enumerate(sizes) if v==2*n}
    print('exchange',n,'maxima',sorted(Counter(sizes).items()),'edges',edges,
          'components',len(set(map(find,parent))),'reach full',sum(find(i) in full for i in range(len(masks))),flush=True)
    # Minimize the largest move along a path to a set with a full plane.
    # Initialize using all full sets, then run minimax Dijkstra on the rest.
    sources=[m for m,v in zip(masks,sizes) if v==2*n]
    dist={i:min((m^s).bit_count()//2 for s in sources)
          for i,m in enumerate(masks) if sizes[i]!=2*n}
    counts=Counter()
    asymmetric=Counter()
    while dist:
        i=min(dist,key=dist.get)
        r=dist.pop(i)
        counts[r]+=1
        if n==5 and len(orbit(sets[i]))==48:
            asymmetric[r]+=1
        for j in dist:
            dist[j]=min(dist[j],max(r,(masks[i]^masks[j]).bit_count()//2))
    assert sum(c for r,c in counts.items() if r<=2)+len(sources)==sum(find(i) in full for i in range(len(masks)))
    print('minimax moves for nonfull',n,sorted(counts.items()),flush=True)
    if n==5:
        print('among asymmetric starts', sorted(asymmetric.items()),flush=True)


def witness():
    # Any new point p requires deleting one endpoint from every full
    # line through p. These pairs are disjoint across distinct lines.
    from itertools import product
    n,s=load('results/n7.txt')
    assert check(n,s)==74
    def plane(t):
        return sum(1<<(n*x+z) for x,y,z in t if y==3)
    candidates=[tuple(t) for t in images(n,s)]
    t=min((t for t in candidates if plane(t).bit_count()==13),key=plane)
    ids=' '.join(str(n*n*x+n*y+z) for x,y,z in t)
    print(check_output([root/'b7','74','13','3'],input=ids,text=True,timeout=60,
                       env=dict(environ,TRACE_SET='1')))
    s=set(s)
    outside=set(product(range(n),repeat=3))-s
    blocks={p:[] for p in outside}
    conflicts={}
    for line in grid_lines(n):
        fixed=s.intersection(line)
        if len(fixed)==2:
            for p in outside.intersection(line):
                blocks[p].append(fixed)
        if fixed:
            for a,b in combinations(sorted(outside.intersection(line)),2):
                conflicts[a,b]=fixed
    print('74 blockers',sorted(Counter(map(len,blocks.values())).items()))
    for k in (1,2):
        moves=Counter()
        for drop in combinations(s,k):
            gone=set(drop)
            allowed=sorted(p for p,bs in blocks.items() if len(bs)<=k and all(b&gone for b in bs))
            for add in combinations(allowed,k):
                if k==2 and conflicts.get(add,set())-gone:
                    continue
                nxt=(s-gone)|set(add)
                assert check(n,nxt)==74
                moves[maximum(n,nxt)]+=1
        print('74 swaps',k,sorted(moves.items()))


if __name__=='__main__':
    for n,k,num in [(3,16,2),(4,28,14),(5,40,4898)]:
        assert not solve(n,k+1)
        sets=solve(n,k)
        assert len(sets)==num
        if n==5:
            assert not search(41,2)
            assert sets==set().union(*(orbit(s) for s in search(40,2)))
        graph(n,sets)
    witness()
