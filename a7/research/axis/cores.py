"""python3 -m a7.research.axis.cores"""
from collections import Counter
from itertools import combinations
from a7.research.axis.halves import graph
from model import grid_lines
from functools import lru_cache

def maximum_sets(S):
    g=graph(S)
    @lru_cache(None)
    def sets(U):
        if not U:return [frozenset()]
        root=min(U)
        comp={root}; todo=[root]
        while todo:
            Q=g[todo.pop()]&U-comp
            todo.extend(Q);comp.update(Q)
        if len(comp)<len(U):
            return [a|b for a in sets(frozenset(comp)) for b in sets(U-comp)]
        v=max(sorted(U),key=lambda p:len(g[p]&U))
        a=[s|{v} for s in sets(U-{v}-g[v])]
        b=sets(U-{v})
        if len(a[0])==len(b[0]):return a+b
        return a if len(a[0])>len(b[0]) else b
    return sets(S)

def data(S):
    from itertools import product
    blocks={p:[] for p in set(product(range(7),repeat=3))-S}
    for line in grid_lines(7):
        W=S.intersection(line)
        assert len(W)<=2
        if len(W)==2:
            for p in set(line)-S:blocks[p].append(W)
    return blocks

def check(S,A,blocks,extra,exact=False,unique=False):
    out={p for p,L in blocks.items() if not any(e<=A for e in L)}
    U=sorted((S-A)|out)
    nb=[0]*len(U)
    index={p:i for i,p in enumerate(U)}
    for p in U:
        i=index[p]
        for q,r in extra[p]:
            if q in A and r in index:nb[i]|=1<<index[r]
    # Count upper bound by branching only within the conflict graph.
    third=[{} for p in U]
    if exact:
        for i,p in enumerate(U):
            for q,r in extra[p]:
                if q in index and r in index:
                    j=index[q]
                    third[i][j]=third[i].get(j,0)|(1<<index[r])
    old=len(S-A)
    nodes=0
    outsiders=sum(1<<i for i,p in enumerate(U) if p in out)
    def can(m,k,need):
        nonlocal nodes
        nodes+=1
        if nodes>200000:raise RuntimeError("node limit")
        if k<=0:return not need
        if need and not (m&outsiders):return False
        if m.bit_count()<k:return False
        left=m; groups=[]
        while left:
            g=left; group=0
            while g:
                v=g&-g
                group|=v;left^=v;g&=nb[v.bit_length()-1]
            groups.append(group)
        while len(groups)>=k:
            g=groups.pop()
            while g:
                v=g&-g;g^=v;m^=v
                i=v.bit_length()-1
                save=[]
                for j,mask in third[i].items():
                    if (m>>j)&1:
                        save.append((j,nb[j]))
                        nb[j]|=mask
                if can(m&~nb[i],k-1,need and not (v&outsiders)):return True
                for j,x in save:nb[j]=x
        return False
    return len(out),can((1<<len(U))-1,old+1-int(unique),unique),nodes
if __name__=='__main__':
    S=frozenset(tuple(map(int,w)) for w in open('a7/research/shared/archive7.txt').readline().split()[3:])
    L=maximum_sets(S); print(len(L),len(L[0]),flush=True)
    B=data(S)
    from collections import defaultdict
    from itertools import permutations
    extra=defaultdict(list)
    for line in grid_lines(7):
        for p,q,r in permutations(line,3):
            extra[p].append((q,r))
    print("common",len(S.intersection(*L)))
    R=[check(S,a,B,extra) for a in L]
    print(Counter(x[1] for x in R),min(R),max(R),sum(x[2] for x in R))
    print("remaining", [check(S,a,B,extra,True) for a,r in zip(L,R) if r[1]])
    R=[check(S,a,B,extra,True,True) for a in L]
    print("other 74",Counter(x[1] for x in R),sum(x[2] for x in R))
