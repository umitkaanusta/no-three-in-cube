"""Axis-graph invariants of the archive.   python3 -m a7.research.axis.invariants"""
from collections import Counter
def lines(S):
    out=[]
    for i in range(3):
        d={}
        for p in S: d.setdefault(p[:i]+p[i+1:],[]).append(p)
        out.append(d)
    return out
def inv(S,n):
    L=lines(S); e=sum(n*n-len(d) for d in L)
    nb={p:[None]*3 for p in S}
    for i,d in enumerate(L):
        for g in d.values():
            assert len(g)<=2
            if len(g)==2: nb[g[0]][i]=g[1]; nb[g[1]][i]=g[0]
    deg={p:sum(q is not None for q in nb[p]) for p in S}
    def comps(cols):
        seen=set(); r=[]
        for p in S:
            if p in seen: continue
            st=[p]; seen.add(p); c=[]
            while st:
                q=st.pop(); c.append(q)
                for i in cols:
                    t=nb[q][i]
                    if t is not None and t not in seen: seen.add(t); st.append(t)
            r.append(c)
        return r
    cyc=[]
    for i in range(3):
        cols=[j for j in range(3) if j!=i]
        for c in comps(cols):
            if all(nb[p][j] is not None for p in c for j in cols): cyc.append(len(c))
    K=comps(range(3)); E=sum(deg.values())//2
    # bipartite?
    col={}; bip=True
    for c in K:
        col[c[0]]=0; st=[c[0]]
        while st:
            p=st.pop()
            for q in nb[p]:
                if q is None: continue
                if q not in col: col[q]=1-col[p]; st.append(q)
                elif col[q]==col[p]: bip=False
    adj=sum(deg[p]==3==deg[q] for p in S for q in nb[p] if q is not None)//2
    h=Counter(deg.values()); C=len(cyc); chi=len(S)-E+C
    assert 2*len(S)==3*n*n-e+C-chi
    return dict(N=len(S),e=e,deg=[h[i] for i in range(4)],comp=sorted(map(len,K))[::-1],C=C,cyc=sorted(cyc),chi=chi,bip=bip,adj=adj)
if __name__=='__main__':
    R=[]
    for l in open('a7/research/shared/archive7.txt'):
        S=[tuple(map(int,x)) for x in l.split()[3:]]; R.append(inv(S,7))
    for r in R:
        if r['N']==74: print(r)
    R=[r for r in R if r['N']==73]
    for k in ('e','C','chi','bip','adj'): print(k,sorted(Counter(r[k] for r in R).items()))
    print('n1',sorted(Counter(r['deg'][1] for r in R).items()),'n0',sorted(Counter(r['deg'][0] for r in R).items()),'n3',sorted(Counter(r['deg'][3] for r in R).items()))
    print('components',Counter(tuple(r['comp'][1:]) for r in R).most_common(12))
