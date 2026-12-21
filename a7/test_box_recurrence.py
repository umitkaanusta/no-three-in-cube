"""Fano recurrence and deletion of light planes, under box ceiling nine."""
from collections import Counter
from itertools import combinations,combinations_with_replacement,permutations
from subprocess import check_output
from time import monotonic
from a7.test_box_many import root,types,graphs,boards,triples
from a7.test_slab_box import fano

weights=[-8927,-16441,-8927,-8284,-8136,-4576,-3983,-424,3136,169,3729,7288,5805,7881,12627,15000]
w=dict(zip(types,weights))
systems={tuple(sorted(triples.index(tuple(sorted(p[i] for i in t))) for t in fano))
         for p in permutations(range(7))}

def minima(planes):
    seven=[10**9]*15
    six=[10**9]*13
    for g in planes:
        values=[]
        for t in triples:
            ends=[j for i,j in g if i in t]
            values.append(w[len(ends),len(ends)-len(set(ends))])
        n=len(g)
        seven[n]=min(seven[n],min(sum(values[i] for i in f) for f in systems))
        # Both plane enumerators pack unused x levels at the end.
        if all(i<6 for i,j in g):
            six[n]=min(six[n],sum(v for v,t in zip(values,triples) if 6 not in t))
    return seven,six

def classify():
    assert len(systems)==30
    masks=[sum(1<<j for j,f in enumerate(systems) if i in f) for i in range(35)]
    assert all(m.bit_count()==6 for m in masks)
    hits=Counter()
    for ids in combinations(range(35),5):
        a,b,c,d,e=(masks[i] for i in ids)
        if (a|b|c|d|e).bit_count()!=30:continue
        ts=[set(triples[i]) for i in ids]
        if len(set.intersection(*ts))==2:
            hits['pair']+=1
        else:
            assert any(all(t==s or t.isdisjoint(s) for t in ts) for s in ts)
            hits['split']+=1
    assert hits=={'pair':21,'split':35}
    print(hits)

if __name__=='__main__':
    start=monotonic()
    data=' '.join(map(str,weights))
    for name,args,prefix in [('nb',['-4'],' '),('check_many',[],'9 0 0 ')]:
        out=check_output([root/name,*args,'3000000'],text=True,input=prefix+data)
        print(name,out.strip())
        assert out.strip().endswith('excluded')
    costs=minima(graphs(7))
    assert costs==minima(boards())
    for cost,target in zip(costs,(75,65)):
        best=min((sum(cost[i] for i in p),p) for p in combinations_with_replacement(range(len(cost)),7)
                 if sum(p)==target)
        print(cost,best)
        assert best[0]>0
    classify()
    print('seconds',monotonic()-start)
