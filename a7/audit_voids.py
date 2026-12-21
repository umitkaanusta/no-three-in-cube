"""Recount outer boards via row subsets and direct collinearity checks."""
from itertools import combinations
from time import monotonic
from verify import collinear


def catalogue(u,v):
    rows=[i for i in range(7) if i!=u]
    cols=[j for j in range(7) if j!=v]
    # A pair forbids at most one point of each later row.
    ban={}
    for x,y in combinations(rows,2):
        for a in cols:
            for b in cols:
                ban[x,a,y,b]=sum(1<<(7*z+c) for z in rows if z>y for c in cols
                                 if collinear((x,a,0),(y,b,0),(z,c,0)))
    sizes=[0]*7
    cells=[]
    boards=set()
    nodes=0

    def visit(r,single,blocked):
        nonlocal nodes
        nodes+=1
        if r==6:
            if single and all(sizes[c] for c in cols):
                boards.add(tuple(cells))
            return
        x=rows[r]
        choices=[c for c in cols if sizes[c]<2 and not (blocked>>(7*x+c))&1]
        for k in ([2] if single else [1] if r==5 else [1,2]):
            for add in combinations(choices,k):
                future=blocked
                for c in add:
                    for a,b in cells:
                        future |= ban[a,b,x,c]
                    sizes[c]+=1
                cells.extend((x,c) for c in add)
                visit(r+1,single or k==1,future)
                del cells[-k:]
                for c in add:
                    sizes[c]-=1
    visit(0,False,0)
    return boards,nodes


if __name__=='__main__':
    for u,v,b,pairs in [(1,1,3466,3005218),(0,1,3838,7367041),(0,0,5664,8023380)]:
        start=monotonic()
        boards,nodes=catalogue(u,v)
        assert len(boards)==b
        if u==v:
            trans={s:tuple(sorted((y,x) for x,y in s)) for s in boards}
            assert set(trans.values())==boards
            fixed=sum(s==t for s,t in trans.items())
            # First identify unordered pairs with replacement. The fixed
            # unordered pairs contain two fixed boards or an exchanged pair.
            invariant=fixed*(fixed+1)//2+(b-fixed)//2
            count=(b*(b+1)//2+invariant)//2
        else:
            count=b*(b+1)//2
        assert count==pairs
        print(u,v,b,count,nodes,round(monotonic()-start,3),flush=True)
