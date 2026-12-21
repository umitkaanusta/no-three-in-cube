"""Free cells of the large Latin half of an optimum.   python3 a7/research/axis/closure.py   (repository root)"""
import sys; sys.path[:0]=['.','a7/research/elegant']
from collections import Counter
from itertools import product,combinations
from math import gcd
from a7.research.axis.invariants import inv
from a7.research.axis.halves import graph
def free(A,n):
    A=set(A); bad=set(A)
    for p,q in combinations(A,2):
        d=tuple(b-a for a,b in zip(p,q)); g=gcd(*d); d=tuple(x//g for x in d)
        for s in (1,-1):
            r=p
            while all(0<=x<n for x in r): bad.add(r); r=tuple(a+s*b for a,b in zip(r,d))
    return set(product(range(n),repeat=3))-bad
def sides(S):
    """every 2-colouring class pair of a bipartite axis graph, one per choice of component flips"""
    nb=graph(S); comps=[]; c={}
    for r in S:
        if r in c: continue
        c[r]=0; st=[r]; K=[[r],[]]
        while st:
            p=st.pop()
            for q in nb[p]:
                if q not in c: c[q]=1-c[p]; K[c[q]].append(q); st.append(q)
                elif c[q]==c[p]: return []
        comps.append(K)
    return [(sum((K[f] for K,f in zip(comps,fl)),[]),sum((K[1-f] for K,f in zip(comps,fl)),[])) for fl in product((0,1),repeat=len(comps))]
if __name__=='__main__':
    from nearsym import optima
    for n,k in ((4,28),(5,40),(6,64)):
        if n<6: O=optima(n,k)
        else: O=[[tuple(map(int,l.split())) for l in open('results/n6.txt') if l.strip() and l[0]!='#' and len(l.split())==3]]
        R=Counter()
        for S in O:
            best=max(sides(list(S)),key=lambda t:len(t[0]),default=None)
            if best:
                A,B=best; F=free(A,n); G=free(B,n); R[f'halves {len(A)}+{len(B)}, cells left free by large half {len(F)}, by small half {len(G)}']+=1
                assert set(B)<=F
            else: R['not bipartite']+=1
        print(n,len(O),dict(R))
