"""python3 -m a7.research.axis_chains"""
from collections import Counter
from itertools import groupby

def measure(S):
    nbr={p:[] for p in S}
    for i in range(3):
        def key(p):
            return p[:i]+p[i+1:]
        for _,g in groupby(sorted(S,key=key),key):
            pts=list(g)
            assert len(pts)<=2
            if len(pts)==2:
                a,b=pts
                nbr[a].append(b)
                nbr[b].append(a)
    hist=Counter(map(len,nbr.values()))
    edges=sum(map(len,nbr.values()))//2
    e=edges-3*(len(S)-49)
    chains=Counter()
    for p in S:
        if len(nbr[p])!=3:continue
        for q in nbr[p]:
            u,v=p,q
            d=1
            while len(nbr[v])==2:
                w,=set(nbr[v])-{u}
                u,v=v,w
                d+=1
            if len(nbr[v])==3:
                chains[d]+=1
    assert all(c%2==0 for c in chains.values())
    return e,hist,Counter({k:c//2 for k,c in chains.items()})

if __name__=='__main__':
    archive=Counter()
    for l in open('a7/research/shared/archive7.txt'):
        S={tuple(map(int,x)) for x in l.split()[3:]}
        e,h,c=measure(S)
        if len(S)==74:print('W',e,h,c)
        else:archive[min(c,default=0)]+=1
    print('73s, shortest chain (0 if none)',archive)
