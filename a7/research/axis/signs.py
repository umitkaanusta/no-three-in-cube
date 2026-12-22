"""python3 -m a7.research.axis.signs"""
from collections import Counter,defaultdict
from itertools import product
from a7.research.axis.invariants import lines

def form(S,axis):
    adj={p:[] for p in S}
    vertical=[]
    for i,d in enumerate(lines(S)):
        for row in d.values():
            if len(row)==2:
                p,q=row
                if i==axis:vertical.append((p,q))
                else:adj[p].append(q);adj[q].append(p)
    sign={}; comp={};k=0
    for p in sorted(S):
        if p in sign:continue
        stack=[p];sign[p]=1
        while stack:
            u=stack.pop();comp[u]=k
            for q in adj[u]:
                if q not in sign:
                    sign[q]=-sign[u];stack.append(q)
                assert sign[q]==-sign[u]
        k+=1
    # Vertex k is the reference sign for linear terms.
    weights=Counter()
    for p in S:weights[comp[p],k]+=2*sign[p]
    for p,q in vertical:
        i,j=sorted((comp[p],comp[q]))
        assert i<j
        weights[i,j]-=sign[p]*sign[q]
        weights[comp[p],k]-=sign[p];weights[comp[q],k]-=sign[q]
    return 2*len(S)-len(vertical),{e:w for e,w in weights.items() if w},k

def maximum(W):
    # Max-sum elimination over signs, eliminating a minimum-degree variable.
    f=[((i,j),[w,-w,-w,w]) for (i,j),w in W.items()]
    while any(v for v,_ in f):
        adj=defaultdict(set)
        for v,_ in f:
            for i in v:adj[i].update(v)
        a=min(adj,key=lambda x:len(adj[x]))
        scope=sorted(adj[a]-{a})+[a]
        terms=[([scope.index(j) for j in v],vals) for v,vals in f if a in v]
        f=[(v,vals) for v,vals in f if a not in v]
        def value(mask):
            return sum(vals[sum(((mask>>j)&1)<<r for r,j in enumerate(ix))] for ix,vals in terms)
        half=1<<(len(scope)-1)
        f.append((scope[:-1],[max(value(m),value(m+half)) for m in range(half)]))
    return sum(z[0] for v,z in f)

def bounds(S):
    ans=[]
    for i in range(3):
        base,W,k=form(S,i)
        cut=maximum({e:v for e,v in W.items() if k not in e})
        score=maximum(W)
        assert (base+score)%4==0
        ans.append(((base+3)//4,(base+cut+3)//4,(base+score)//4))
    return tuple(map(max,zip(*ans)))
if __name__=='__main__':
    stats=Counter()
    for l in open('a7/research/shared/archive7.txt'):
        S=[tuple(map(int,w)) for w in l.split()[3:]]
        if len(S)==74:print('W',bounds(S))
        else:stats[bounds(S)]+=1
    for j in range(3):print(Counter(sum(([k[j]]*n for k,n in stats.items()),[])))
    for l in open('a7/research/axis/examples.txt'):
        if '75 ' in l:print(l.split()[0],bounds([tuple(map(int,w)) for w in l.split()[4:]]))
