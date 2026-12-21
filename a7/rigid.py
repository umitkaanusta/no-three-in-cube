"""Measure how much geometry survives postponing the coordinate orders."""
from itertools import permutations, combinations, product
from random import Random
from subprocess import Popen, PIPE
from time import monotonic
from a7.test_relabel import controls, transform, root
from a7.test_budget import images
from verify import check,load

orders=[p for p in permutations(range(7)) if p[0]<p[-1]]
identity=(0,0,0)


class Oracle:
    def __init__(self):
        self.proc=Popen([root/'check'],stdin=PIPE,stdout=PIPE,text=True)
        print(7,file=self.proc.stdin)
        self.cache={}
        self.triangles=0

    def labels(self,s):
        s=tuple(sorted(s))
        if s not in self.cache:
            print(len(s),*(v for p in s for v in p),file=self.proc.stdin,flush=True)
            line=self.proc.stdout.readline().split()
            assert line[0]=='PAIR'
            self.triangles+=int(line[-2])
            labels=[]
            for _ in range(int(line[-1])):
                tag,*idx=self.proc.stdout.readline().split()
                assert tag=='HIT'
                labels.append(tuple(map(int,idx)))
            assert labels[0]==identity
            self.cache[s]=labels
        return self.cache[s]

    def close(self):
        self.proc.stdin.close()
        assert self.proc.wait(timeout=10)==0
        print('distinct inputs',len(self.cache),'triangles',self.triangles)


def bans(s,idx,open_cells):
    # A candidate is forbidden iff it is on a secant of two fixed sites.
    from math import gcd
    perm=[orders[i] for i in idx]
    inverse=[[p.index(i) for i in range(7)] for p in perm]
    result=set()
    for a,b in combinations(transform(s,orders,idx),2):
        delta=tuple(x-y for x,y in zip(a,b))
        g=gcd(*delta)
        d=tuple(x//g for x in delta)
        for sign in (-1,1):
            x,y,z=a
            while True:
                x+=sign*d[0]
                y+=sign*d[1]
                z+=sign*d[2]
                if not (0<=x<7 and 0<=y<7 and 0<=z<7):
                    break
                result.add((inverse[0][x],inverse[1][y],inverse[2][z]))
    return result&open_cells


def shadow(oracle,s,planes):
    cells={p for p in product(range(7),repeat=3) if all(p[d]!=h for d,h in planes)}
    labels=oracle.labels(s)
    base=bans(s,identity,cells)
    shared=set(base)
    for idx in labels[1:]:
        shared.intersection_update(bans(s,idx,cells))
        if not shared:
            break
    print('planes',planes,'points',len(s),'labels',len(labels),'outside',len(cells),
          'identity bans',len(base),'common bans',len(shared),flush=True)
    return shared


def minimize(oracle,s,order):
    s=set(s)
    assert len(oracle.labels(s))==1
    for p in order:
        if len(oracle.labels(s-{p}))==1:
            s.remove(p)
    return s


def extensions(oracle,t,full):
    # Every order for a superset must occur on t. For each alternate
    # record unit bans. For pairs, also test triples containing both
    # additions. No old-only triple can newly become collinear.
    from verify import collinear
    options=sorted(full-t)
    alternatives=oracle.labels(t)[1:]
    tests=[]
    for idx in alternatives:
        forbidden=bans(t,idx,full-t)
        coords={p:transform([p],orders,idx)[0] for p in options}
        tests.append((forbidden,coords,transform(t,orders,idx)))
    def rejects(add,test):
        banned,pos,old=test
        if banned.intersection(add):
            return True
        new=[pos[p] for p in add]
        return (any(collinear(a,b,c) for a,b in combinations(new,2) for c in old)
                or any(collinear(*tri) for tri in combinations(new,3)))
    for k in range(4):
        winners=[add for add in combinations(options,k)
                 if all(rejects(add,test) for test in tests)]
        print('additions',k,len(winners),'examples',winners[:2],flush=True)
        if winners:
            s=t.union(winners[0])
            assert len(oracle.labels(s))==1
            return s
    return full


def pilot():
    n,points=load('results/n7.txt')
    assert check(n,points)==74
    full=set(points)
    oracle=Oracle()
    assert len(oracle.labels(full))==1
    planes=[(0,3),(1,0)]
    cross={p for p in full if p[0]==3 or p[1]==0}
    shadow(oracle,cross,planes)
    for z in range(7):
        t=cross|{p for p in full if p[2]==z}
        print('third z',z,len(t),len(oracle.labels(t)))
    t=cross|{p for p in full if p[2]==5}
    shadow(oracle,t,planes+[(2,5)])
    pools=[extensions(oracle,t,full)]
    # Recreate the F and B selected by the TIES=3 witness trace.
    def mask(m):
        return sum(1<<(7*x+z) for x,y,z in m if y==3)
    normalized=min((m for m in map(tuple,images(n,points)) if mask(m).bit_count()==13),key=mask)
    b=max(range(n),key=lambda i:(sum(p[0]==i for p in normalized),min(i,6-i),-i))
    cross={q for p,q in zip(normalized,points) if p[0]==b or p[1]==3}
    assert cross=={p for p in full if p[0]==3 or p[1]==1}
    planes=[(0,3),(1,1)]
    shadow(oracle,cross,planes)
    candidates=[cross|{p for p in full if p[2]==z} for z in range(7)]
    print('TIES=3 third plane sizes and label counts',[(len(v),len(oracle.labels(v))) for v in candidates])
    z=min(range(7),key=lambda i:len(oracle.labels(candidates[i])))
    shadow(oracle,candidates[z],planes+[(2,z)])
    pools.append(extensions(oracle,candidates[z],full))
    rng=Random(2026)
    best=full
    for trial in range(4):
        pool=pools[trial%2]
        order=sorted(pool)
        rng.shuffle(order)
        candidate=minimize(oracle,pool,order)
        print('deletion trial',trial,len(candidate),flush=True)
        if len(candidate)<len(best):
            best=candidate
    # Explicit alternate orders for every one-point deletion.
    assert len(oracle.labels(best))==1
    with (root/'certificate').open('w') as f:
        for p in sorted(best):
            idx=oracle.labels(best-{p})[1]
            assert idx!=identity
            assert check(7,transform(best-{p},orders,idx))==len(best)-1
            print(*p,*idx,file=f)
    print('minimal by deletion',len(best),' '.join(''.join(map(str,p)) for p in sorted(best)))
    print('remaining free cells',343-len(best)-len(bans(best,identity,set(product(range(7),repeat=3))-best)))
    oracle.close()


if __name__=='__main__':
    controls()
    start=monotonic()
    pilot()
    print('pilot seconds',round(monotonic()-start,3))
