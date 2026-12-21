"""Bipartite graphs of maximum degree two are unions of paths and cycles."""
from itertools import product,permutations,combinations
from collections import Counter
from functools import lru_cache

def graphs(n):
    components=[]
    for a in range(1,n+1):
        for b in range(max(1,a-1),min(n,a+1)+1):
            e=[(i,i) for i in range(min(a,b))]
            if a>=b:e.extend((i+1,i) for i in range(a-1))
            else:e.extend((i,i+1) for i in range(b-1))
            components.append((a,b,e))
            if a==b and a>1:components.append((a,b,e+[(0,b-1)]))
    def gen(x,y,pos,edges):
        yield edges
        for i in range(pos,len(components)):
            a,b,e=components[i]
            if x+a<=n and y+b<=n:
                yield from gen(x+a,y+b,i,edges+[(x+j,y+k) for j,k in e])
    yield from gen(0,0,0,[])

def square():
    ids=list(range(512))
    for p,q in product(permutations(range(3)),repeat=2):
        for m in range(512):
            v=sum(((m>>(i*3+j))&1)<<(p[i]*3+q[j]) for i in range(3) for j in range(3))
            t=sum(((m>>(i*3+j))&1)<<(p[j]*3+q[i]) for i in range(3) for j in range(3))
            ids[m]=min(ids[m],v,t)
    return ids
sq=square()

@lru_cache(None)
def planar(n):
    triples=list(combinations(range(n),3))
    sub=[tuple(sum(((m>>j)&1)<<i for i,j in enumerate(c)) for c in triples) for m in range(1<<n)]
    result={}
    for edges in graphs(n):
        rows=[0]*n
        for i,j in edges:rows[i]|=1<<j
        counts=Counter()
        for i,j,k in triples:
            counts.update(sq[a|(b<<3)|(c<<6)] for a,b,c in zip(sub[rows[i]],sub[rows[j]],sub[rows[k]]))
        result[tuple(sorted(counts.items()))]=(len(edges),counts)
    return list(result.values())
