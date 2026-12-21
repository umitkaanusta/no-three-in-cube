"""Run python3 -m a7.research.blocking_pairs from repository root."""
from collections import Counter
from itertools import combinations,product
from model import grid_lines

def stats(S,lines):
    empty=set(product(range(7),repeat=3))-S
    neighbors={p:{} for p in empty}
    joint={}
    for line in lines:
        pts=S.intersection(line)
        assert len(pts)<=2
        if not pts:continue
        for x,y in combinations(sorted(empty.intersection(line)),2):
            joint[x,y]=len(pts)
        if len(pts)==2:
            a,b=pts
            for x in empty.intersection(line):
                neighbors[x][a]=b
                neighbors[x][b]=a
    lengths=Counter()
    costs=Counter()
    for x,y in combinations(sorted(empty),2):
        A,B=neighbors[x],neighbors[y]
        visited=set()
        odd=0
        for a in A.keys() | B.keys():
            if a in visited:continue
            stack=[a]
            visited.add(a)
            n=deg=0
            while stack:
                v=stack.pop()
                n+=1
                for M in (A,B):
                    if v not in M:continue
                    deg+=1
                    if M[v] not in visited:
                        visited.add(M[v])
                        stack.append(M[v])
            cycle=deg==2*n
            lengths['cycle' if cycle else 'path',n]+=1
            odd+=not cycle and n%2==0
        cost=((len(A)+len(B))//2+odd)//2+int((x,y) in joint)
        costs[cost]+=1
    return lengths,costs

if __name__=='__main__':
    lines=grid_lines(7)
    with open('a7/research/shared/archive7.txt') as f:
        S={tuple(map(int,x)) for x in next(f).split()[3:]}
    assert len(S)==74
    print(stats(S,lines))

def verify_minimum(S):
    """Independent direct collinearity and branch on uncovered constraints."""
    from verify import collinear
    pairs=list(combinations(S,2))
    low={}
    for x in set(product(range(7),repeat=3))-S:
        edges=[e for e in pairs if collinear(x,*e)]
        if len(edges)<=4:
            low[x]=edges
    def cover(edges,left):
        if not edges:return ()
        if left==0:return None
        for p in edges[0]:
            z=cover([e for e in edges if p not in e],left-1)
            if z is not None:return (p,)+z
    hits=[]
    for x,y in combinations(low,2):
        edges=[(p,) for p in S if collinear(p,x,y)]+low[x]+low[y]
        assert cover(edges,3) is None
        z=cover(edges,4)
        if z is not None:hits.append((x,y,z))
    return len(hits),hits[0]

if __name__=='__main__':
    import sys
    print(verify_minimum(S))
    if '--archive' in sys.argv:
        with open('a7/research/shared/archive7.txt') as f:
            print(Counter(min(stats({tuple(map(int,x)) for x in l.split()[3:]},lines)[1])
                          for l in f if l.startswith('73 ')))
