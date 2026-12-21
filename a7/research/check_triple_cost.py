"""Independent threshold check for W. Run python3 -m a7.research.check_triple_cost."""
from itertools import combinations, product
from verify import collinear, check

def possible(edges, budget):
    if not edges:
        return True
    if not budget:
        return False
    return any(possible([e for e in edges if p not in e],budget-1) for p in edges[0])

with open('a7/research/shared/archive7.txt') as f:
    S={tuple(map(int,w)) for w in next(f).split()[3:]}
assert len(S)==74
check(7,S)
E={}
for x in product(range(7),repeat=3):
    if x not in S:
        e=[(p,q) for p,q in combinations(S,2) if collinear(x,p,q)]
        if len(e)<=5:
            E[x]=e
F={}
for x,y in combinations(E,2):
    e=[(p,) for p in S if collinear(p,x,y)]
    if possible(e+E[x]+E[y],5):
        F[x,y]=e
hits=[]
for x,y,z in combinations(E,3):
    if (x,y) not in F or (x,z) not in F or (y,z) not in F or collinear(x,y,z):
        continue
    e=F[x,y]+F[x,z]+F[y,z]+E[x]+E[y]+E[z]
    assert not possible(e,4)
    if possible(e,5):
        hits.append((x,y,z))
print(len(E),len(F),len(hits),hits[0])
