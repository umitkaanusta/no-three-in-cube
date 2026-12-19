from itertools import product,combinations,permutations,combinations_with_replacement
from collections import Counter,defaultdict
from pathlib import Path
from ortools.linear_solver import pywraplp
from time import monotonic
from a7.box_planes import planar,sq
from math import comb

def bits(m):
    while m:
        yield (m&-m).bit_length()-1
        m&=m-1

def canonical():
    p=list(product(range(2),repeat=3))
    labels=list(range(256))
    for order in permutations(range(3)):
        for flip in p:
            image=[p.index(tuple(t[order[i]]^flip[i] for i in range(3))) for t in p]
            for m in range(256):labels[m]=min(labels[m],sum(1<<image[j] for j in bits(m)))
    return labels

points=list(product(range(3),repeat=3))
faces=[[sum(1<<i for i,p in enumerate(points) if p[d]==h) for h in range(3)] for d in range(3)]
anchors=[]
for p in points:
    rings=[sum(1<<i for i,q in enumerate(points) if sum(u==v for u,v in zip(p,q))==l) for l in range(4)]
    anchors.append((list(bits(rings[0])),rings))
labels=canonical()

def features(m,n,k):
    z=Counter()
    for cells,rings in anchors:
        b=labels[sum(((m>>j)&1)<<i for i,j in enumerate(cells))]
        z[b]+=sum((n-2)**l*(m&r).bit_count() for l,r in enumerate(rings))-k
    for a in faces:
        z[tuple(sorted((m&f).bit_count() for f in a))]+=1
        for f in a:
            s=sum(((m>>j)&1)<<i for i,j in enumerate(bits(f)))
            z[('s',sq[s])]+=1
    return z

def generate(n,k,cap,small):
    data=[]
    for line in Path('build/a7/boxes/list').read_text().splitlines():
        m=int(line)
        if m.bit_count()>cap:continue
        if small<8 and any((m&r[0]).bit_count()>small for _,r in anchors):continue
        data.append((m,features(m,n,k)))
    profiles=[]
    for a in combinations_with_replacement(range(7),n):
        if sum(a)>18 or sum(a[-3:])>cap:continue
        profiles.append((a,Counter(combinations(a,3))))
    return data,profiles

def solve(n,k,cap,small=8):
    start=monotonic()
    data,profiles=generate(n,k,cap,small)
    lp=pywraplp.Solver.CreateSolver('GLOP')
    # Seek a separating functional. Every valid distribution must have
    # zero anchor moment and the same face histogram on both sides.
    cols={}
    def dot(z):
        for i in z:
            if i not in cols:cols[i]=lp.NumVar(-1,1,'')
        return sum(v*cols[i] for i,v in z.items() if v)
    t=lp.NumVar(-100,100,'')
    for _,z in data:lp.Add(dot(z)>=t)
    # A 3x3xn strip also sits inside a 3xnxn slab, as three
    # selected rows of the latter. Match the total histogram.
    for a,z in profiles:
        z['t',sum(a)]+=1
        lp.Add(dot(z)<=0)
    slabs=[]
    for a in combinations_with_replacement(range(7),n):
        if sum(a[-3:])>max(map(lambda p:sum(p[0]),profiles)):continue
        z=Counter()
        for b in combinations(a,3):z['t',sum(b)]-=1
        z['slab']=n*sum(a)-3*k
        slabs.append(z)
        lp.Add(dot(z)<=0)
    planes=[]
    for size,counts in planar(n):
        z=Counter({('s',i):v for i,v in counts.items()})
        z['size']=n*size-k
        planes.append(z)
        lp.Add(dot(z)<=0)
    lp.Maximize(t)
    assert lp.Solve()==lp.OPTIMAL
    print(n,k,cap,small,len(data),len(profiles),t.solution_value(),round(monotonic()-start,3),flush=True)
    if t.solution_value()>1e-6:
        w={i:round(v.solution_value()*1000000) for i,v in cols.items()}
        def val(z):return sum(w[i]*v for i,v in z.items())
        low=min(val(z) for _,z in data)
        high=max(val(z) for _,z in profiles)
        print('exact',low,high,flush=True)
        assert low*comb(n,3)**2>3*high*comb(n,3)+9*max(val(z) for z in planes)+3*max(val(z) for z in slabs)
        Path(f'build/a7/boxes/cert-{n}-{k}-{cap}-{small}').write_text(repr(w))
if __name__=='__main__':
    for cap in (8,9,10):solve(7,75,cap)
    for small in (4,5):solve(7,75,10,small)
