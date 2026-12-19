"""Exact double-line budgets for the two equality families under ceiling nine.
Uses the integer certificates in test_box_recurrence and test_box_neighbors.
No solver required.
"""
from itertools import combinations, combinations_with_replacement as cw, product
from time import monotonic
from a7.test_box_many import types, triples
from a7.test_box_recurrence import weights
from a7.test_box_neighbors import w

def caps():
    # A bad triple's row histogram must pass both integer tests.
    first,second = dict(zip(types,weights)),dict(zip(types,w))
    out={}
    for rows in cw(types,7):
        if sum(first[t] for t in rows)>0 or sum(second[t] for t in rows)>1:
            continue
        size=sum(h for h,q in rows)
        out[size]=max(out.get(size,0),sum(q for h,q in rows))
    return out

def profiles(k,Q):
    # First block has size k. In A both special planes have size >=11.
    for a in cw(range(11 if k==2 else 0,15),k):
        for b in cw(range(15),7-k):
            if sum(a+b)!=75:continue
            p=a+b
            limits={}
            for t in triples:
                if k==4 and (t[0]>=4 or t[2]<4):continue
                if k==2 and t[1]<2:continue
                h=sum(p[i] for i in t)
                if h not in Q:break
                limits[t]=Q[h]
            else:
                assert len(limits)==30
                yield p,limits

def split(Q):
    A,B=range(4),range(4,7)
    checked=cases=0
    for p,lim in profiles(4,Q):
        checked+=1
        # Every internal edge gets weight 12, every crossing edge 18.
        U=sum((4 if t[1]<4 else 3)*v for t,v in lim.items())
        for c in range((U-12*26)//6+1):
            for cross in cw(product(A,B),c):
                cases+=1
                def inside(X,Y):
                    # Bound every internal edge using each possible third
                    # vertex in the other block, then apply the degree sum.
                    total=0
                    for i,j in combinations(X,2):
                        total+=min(lim[tuple(sorted((i,j,k)))]-
                                   sum(k in e and (i in e or j in e) for e in cross)
                                   for k in Y)
                    return min(total,(sum(p[i] for i in X)-c)//2)
                assert c+inside(A,B)+inside(B,A)<26
    print('B profiles',checked,'cross multisets',cases)

def pair(Q):
    # To lower-bound the special edge, maximize all OTHER edges.
    Y=range(2,7)
    checked=cases=0
    for p,lim in profiles(2,Q):
        checked+=1
        mixed=sum(v for t,v in lim.items() if t[0]<2)
        internal=sum(v for t,v in lim.items() if t[0]>=2)
        # With c crossing and r internal edges: 4c+2r <= mixed,
        # 3r <= internal. A special edge <=6 would require c+r >=20.
        for c in range(max(0,20-internal//3), (mixed-40)//2+1):
            for cross in cw(product(range(2),Y),c):
                cases+=1
                cap={(i,j):min(lim[k,i,j]-cross.count((k,i))-cross.count((k,j))
                                 for k in (0,1)) for i,j in combinations(Y,2)}
                constraints=[(list(combinations(t,2)),lim[t]) for t in combinations(Y,3)]
                constraints+=[([e for e in cap if i in e],p[i]-sum(b==i for a,b in cross)) for i in Y]
                def possible():
                    if min(cap.values())<0 or sum(cap.values())+c<20:return False
                    for edges,maximum in constraints:
                        if sum(cap[e] for e in edges)>maximum:
                            # At least one edge must be smaller.
                            for e in edges:
                                cap[e]-=1
                                feasible=possible()
                                cap[e]+=1
                                if feasible:return True
                            return False
                    return True
                assert not possible(),(p,cross)
    print('A profiles',checked,'cross multisets',cases)

if __name__=='__main__':
    start=monotonic()
    Q=caps()
    print(Q,flush=True)
    split(Q)
    pair(Q)
    print('seconds',monotonic()-start)
