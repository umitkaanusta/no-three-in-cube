"""Independent check of examples.txt: all triples by cross products, branch points recomputed.   python3 a7/research/axis/check.py"""
from itertools import combinations
for l in open('a7/research/axis/examples.txt'):
    if l[0]=='#': continue
    name,n,k,rule,*c=l.split(); n,k=int(n),int(k); S={tuple(map(int,w)) for w in c}
    assert len(S)==k==len(c) and all(0<=x<n for p in S for x in p),name
    bad=dict(axis=0,plane=0,oblique=0)
    for p,q,r in combinations(S,3):
        a=[y-x for x,y in zip(p,q)]; b=[y-x for x,y in zip(p,r)]
        if a[1]*b[2]==a[2]*b[1] and a[0]*b[2]==a[2]*b[0] and a[0]*b[1]==a[1]*b[0]: bad[{1:'axis',2:'plane',3:'oblique'}[sum(map(bool,a))]]+=1
    near=lambda p,q:sum(x!=y for x,y in zip(p,q))==1
    pairs=[(p,q) for p,q in combinations(S,2) if near(p,q)]; deg={p:sum(p in e for e in pairs) for p in S}
    adj=sum(deg[p]==3==deg[q] for p,q in pairs)
    assert not bad['axis'] and (rule=='axis' or not bad['plane']) and (rule in('axis','planes') or not bad['oblique'])
    if rule=='latin': assert not pairs
    else: assert adj==0
    print(name,k,rule,'collinear triples',bad,'edges',len(pairs),'e',len(pairs)-3*k+3*n*n,'adjacent branch pairs',adj)
