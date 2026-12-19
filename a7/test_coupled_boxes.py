"""Check coupled projection witnesses and estimate the rejection rate."""
from random import Random
from a7.coupled_dual import reject,separate
from time import monotonic
import a7.coupled_boxes as cb
from a7.test_box_many import boards


def independent(f):
    # Enumerate sorted boards instead of graph components. All assignments
    # of the first block are tried, with costs computed directly from edges.
    from itertools import combinations
    k=cb.split[f]
    best={}
    for g in boards():
        for first in combinations(range(7),k):
            order=first+tuple(i for i in range(7) if i not in first)
            degree=[sum(x==i for x,z in g) for i in order]
            d=cb.key(degree,k)
            if d not in best:best[d]=[10**9]*6
            c=[0]*6
            for t in cb.triples:
                b=sum(i<k for i in t)
                if f=='A' and b==2 or f=='B' and b in (0,3):continue
                labels={order[i] for i in t}
                ends=[z for x,z in g if x in labels]
                for j,(w,bound) in enumerate(cb.certs):
                    cost=w[len(ends),len(ends)-len(set(ends))]-bound
                    c[j]+=cost
                    c[2+2*(b-(f=='B'))+j]+=cost
            best[d]=list(map(min,best[d],c))
    for d,value in cb.tables[f].items():
        assert tuple(best[cb.key(d,k)])==value

def sample():
    rng=Random(454)
    for pair in ['AA','AB','BB']:
        steps,(e,v,D)=cb.walk(*pair,1,50000)
        assert not e and max(cb.evaluate(D,*pair))<=0
        print(pair,steps,D,'signed residuals',v)
        for empty in (0,2,4):
            cells=[0]*empty+[1]*(23-2*empty)+[2]*(26+empty)
            n=0;passed=[0]*6; first=None
            while n<5000:
                rng.shuffle(cells)
                vals=cb.evaluate([cells[i:i+7] for i in range(0,49,7)],*pair)
                if vals is None:continue
                n+=1
                passed[0]+=max(vals[0],vals[6])<=0
                passed[1]+=max(vals[:2]+vals[6:8])<=0
                passed[2]+=max(vals)<=0
                D=[cells[i:i+7] for i in range(0,49,7)]
                if max(vals)<=0 and cb.individual(D,*pair):
                    passed[3]+=1
                    if first is None:first=[''.join(map(str,r)) for r in D]
                    if not reject(D,pair[0]) and not reject(list(zip(*D)),pair[1]):
                        passed[4]+=1
                        if not separate(D,pair[0]) and not separate(list(zip(*D)),pair[1]):
                            passed[5]+=1
                            if passed[5]==1:print('survivor',pair,D,vals,flush=True)
            print(pair,empty,n,passed,first,flush=True)

if __name__=='__main__':
    start=monotonic()
    cb.tables={f:cb.table(f) for f in 'AB'}
    sample()
    for f in 'AB':independent(f)
    print('tables verified',monotonic()-start)
