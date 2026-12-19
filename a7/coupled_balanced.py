"""Biased stress test with margins ten or eleven. Also validate table
membership for the actual paired sites on every saved-74 plane."""
from random import Random
from time import monotonic
from verify import load
import a7.coupled_boxes as cb
from a7.coupled_dual import plane,reject,separate

def control():
    _,s=load('results/n7.txt')
    for a in range(3):
        for level in range(7):
            g=[(p[(a+1)%3],p[(a+2)%3]) for p in s if p[a]==level]
            d=tuple(sum(x==i for x,z in g) for i in range(7))
            for f in 'AB':
                vals=[]
                for group in cb.orbits(f):
                    for t in group:
                        z=[j for i,j in g if i in t]
                        vals.extend(w[len(z),len(z)-len(set(z))]-b for w,b in cb.certs)
                assert (plane(d,f)==vals).all(axis=1).any()

def matrix(rng,f,g):
    D=[[1+int((i-j)%7<4) for j in range(7)] for i in range(7)]
    D[5][5]=D[6][6]=1
    for _ in range(200):
        i,j=rng.sample(range(7),2)
        a,b=rng.sample(range(7),2)
        if D[i][a]==D[j][b]!=D[i][b]==D[j][a]:
            for r in (i,j):D[r][a],D[r][b]=D[r][b],D[r][a]
    def perm(f):
        k=2 if f=='A' else 0
        return list(range(k))+rng.sample(range(k,7),7-k)
    rows,cols=perm(f),perm(g)
    return [[D[i][j] for j in cols] for i in rows]

if __name__=='__main__':
    start=monotonic()
    control()
    rng=Random(42)
    cb.tables={f:cb.table(f) for f in 'AB'}
    for x,y in ['AA','AB','BB']:
        passed=[0]*4
        for i in range(100):
            D=matrix(rng,x,y)
            if max(cb.evaluate(D,x,y))>0:continue
            passed[0]+=1
            if not cb.individual(D,x,y):continue
            passed[1]+=1
            if reject(D,x) or reject(list(zip(*D)),y):continue
            passed[2]+=1
            if separate(D,x) or separate(list(zip(*D)),y):continue
            passed[3]+=1
            if passed[3]==1:print('survivor',x+y,D)
        print(x+y,passed,monotonic()-start,flush=True)
