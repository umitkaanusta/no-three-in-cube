"""Independence number alpha and least number t of points whose deletion makes the axis graph bipartite.
python3 a7/research/axis/halves.py {3|4|5|6|7|w}     (from the repository root; w = witnesses/)"""
import sys,glob,re; sys.path[:0]=['.','a7/research/elegant']
from collections import Counter
from itertools import product
from a7.research.axis.invariants import inv,lines
def graph(S):
    nb={p:set() for p in S}
    for d in lines(S):
        for g in d.values():
            if len(g)==2: nb[g[0]].add(g[1]); nb[g[1]].add(g[0])
    return nb
def eliminate(nb,pair,single):
    """max over 0/1 labels of sum pair(x_p,x_q) over edges + sum single(x_p), exactly, by bucket elimination"""
    F=[((p,),{(v,):single(v) for v in (0,1)}) for p in nb]
    F+=[((p,q),{(u,v):pair(u,v) for u in (0,1) for v in (0,1)}) for p in nb for q in nb[p] if p<q]
    adj={p:set(nb[p]) for p in nb}; tot=0
    while adj:
        p=min(adj,key=lambda p:len(adj[p])); A=sorted(adj.pop(p))
        for q in A: adj[q]|=set(A); adj[q]-={p,q}
        use=[g for g in F if p in g[0]]; F=[g for g in F if p not in g[0]]; new={}
        for vals in product((0,1),repeat=len(A)):
            m=dict(zip(A,vals)); best=-9**9
            for v in (0,1):
                m[p]=v; best=max(best,sum(t[tuple(m[x] for x in sc)] for sc,t in use))
            new[vals]=best
        if A: F.append((tuple(A),new))
        else: tot+=new[()]
    return tot
def alpha(nb): return eliminate(nb,lambda u,v:-10**6*(u&v),lambda v:v)
def oct(nb):
    """edges minus max cut. Equals the least vertex deletion number for maximum degree 3: a deleted
    vertex can be put back on the side holding at most one of its neighbours, spoiling one edge."""
    return sum(map(len,nb.values()))//2-eliminate(nb,lambda u,v:u^v,lambda v:0)
if __name__=='__main__':
    n=sys.argv[1]; sets=[]
    if n in '345':
        from nearsym import optima
        n=int(n); seen={}
        for s in optima(n,{3:16,4:28,5:40}[n]): seen.setdefault(str(inv(list(s),n)),(inv(list(s),n),s))
        sets=list(seen.values()); print('distinct invariant vectors',len(sets))
    elif n=='6':
        S=[tuple(map(int,l.split())) for l in open('results/n6.txt') if l.strip() and l[0]!='#' and len(l.split())==3]; sets=[(inv(S,6),S)]
    elif n=='w':
        for f in sorted(glob.glob('witnesses/n*.txt')):
            S=[tuple(map(int,re.findall(r'\d+',l))) for l in open(f) if l.strip() and l[0]!='#']; S=[p for p in S if len(p)==3]
            sets.append((inv(S,int(re.search(r'n(\d+)_',f)[1])),S))
    else:
        for l in open('a7/research/shared/archive7.txt'):
            S=[tuple(map(int,x)) for x in l.split()[3:]]; sets.append((inv(S,7),S))
        if len(sys.argv)>2: i,k=map(int,sys.argv[2:]); sets=sets[i::k]
    C=Counter()
    for r,S in sets:
        nb=graph(S); a=alpha(nb); t=oct(nb); C[r['N'],a,t]+=1
        if len(sets)<10 or r['N']==74: print({k:v for k,v in r.items() if k!='cyc'},'alpha',a,'t',t,flush=True)
    print('(size,alpha,t):count',sorted(C.items(),key=str))
