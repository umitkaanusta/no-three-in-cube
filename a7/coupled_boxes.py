"""Two-axis necessary conditions. Passing is not a realization in the cube."""
from itertools import combinations, product
from random import Random
from time import monotonic
from a7.box_planes import graphs
from a7.test_box_many import triples, types
from a7.test_box_neighbors import w
from a7.test_box_recurrence import weights

certs=[(dict(zip(types,ws)),b) for ws,b in ((weights,0),(w,1))]
split={'A':2,'B':4}
def orbits(fam):
    return [[t for t in triples if sum(i<split[fam] for i in t)==k]
            for k in ((0,1) if fam=='A' else (1,2))]

def key(d,k):
    return tuple(sorted(d[:k])+sorted(d[k:]))

def table(fam):
    # Only membership in the first block matters up to the family stabilizer.
    k=split[fam]
    groups=orbits(fam)
    best={}
    for g in graphs(7):
        masks=[0]*7
        for i,j in g:masks[i]|=1<<j
        for first in combinations(range(7),k):
            perm=first+tuple(i for i in range(7) if i not in first)
            m=[masks[i] for i in perm]
            d=tuple(x.bit_count() for x in m)
            costs=[]
            for group in groups:
                vals=[]
                for a,b,c in group:
                    h=d[a]+d[b]+d[c]
                    vals.append((h,h-(m[a]|m[b]|m[c]).bit_count()))
                costs.append([sum(v[t]-bound for t in vals) for v,bound in certs])
            vals=tuple(a+b for a,b in zip(*costs))+tuple(costs[0]+costs[1])
            idx=key(d,k)
            if idx not in best:best[idx]=vals
            else:best[idx]=tuple(map(min,best[idx],vals))
    return {d:best[key(d,k)] for d in product(range(3),repeat=7)}

def evaluate(D,x,y):
    cols=list(zip(*D))
    assert sum(map(sum,D))==75
    for f,lines in [(x,D),(y,cols)]:
        if f=='A' and min(map(sum,lines[:2]))<11:return None
    return tuple(sum(c) for tab,lines in [(tables[x],cols),(tables[y],D)]
                 for c in zip(*(tab[tuple(d)] for d in lines)))

def walk(x,y,seed,steps):
    rng=Random(seed)
    # Begin at an all-positive projection with a random pattern of doubles.
    a=[2]*26+[1]*23
    while True:
        rng.shuffle(a)
        D=[a[i:i+7] for i in range(0,49,7)]
        val=evaluate(D,x,y)
        if val is not None:break
    def energy(v):return sum(max(0,t)**2 for t in v)
    e=energy(val)
    best=e,val,[r[:] for r in D]
    for it in range(steps):
        if not e:break
        i,j=divmod(rng.randrange(49),7)
        k,l=divmod(rng.randrange(49),7)
        if (i,j)==(k,l) or not D[i][j] or D[k][l]==2:continue
        D[i][j]-=1; D[k][l]+=1
        v=evaluate(D,x,y)
        if v is not None:
            t=energy(v)
            if t<best[0]:best=t,v,[r[:] for r in D]
            if t<=e or t-e<rng.expovariate(1)*1e9*(0.0001**((it%5000)/5000)):
                e=t
                continue
        D[i][j]+=1; D[k][l]-=1
    return it,best

if __name__=='__main__':
    start=monotonic()
    tables={f:table(f) for f in 'AB'}
    print('tables',monotonic()-start,flush=True)
    for x,y in ['AA','AB','BB']:
        n,(e,v,D)=walk(x,y,1,50000)
        print(x+y,n,e,v,*(''.join(map(str,r)) for r in D),monotonic()-start,flush=True)

# For each triple keep its own two inequalities. Relax the matching
# constraints between different triples but enforce each row's degrees.
def lower(t):
    h=sum(t)
    qmax=min(h//2,h-max(t))
    return tuple(min(v[h,q] for q in range(qmax+1)) for v,_ in certs)

local={d:lower(d) for d in product(range(3),repeat=3)}
def individual(D,x,y):
    for fam,rows in ((x,D),(y,list(zip(*D)))):
        for group in orbits(fam):
            for a,b,c in group:
                vals=[local[t] for t in zip(rows[a],rows[b],rows[c])]
                if any(sum(v[i] for v in vals)>bound for i,(_,bound) in enumerate(certs)):
                    return False
    return True
