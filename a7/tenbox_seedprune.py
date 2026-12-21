"""SAMPLING ONLY. Usage: python3 a7/tenbox_seedprune.py"""
# Sampling only: how much does a fixed legal 10-point box pattern constrain the rest of the cube?
import random, itertools
from math import gcd
random.seed(7)
L=[t for t in itertools.combinations(range(7),3)]
def col(p,q,r):
    u=[q[i]-p[i] for i in range(3)]; v=[r[i]-p[i] for i in range(3)]
    return u[1]*v[2]-u[2]*v[1]==0 and u[2]*v[0]-u[0]*v[2]==0 and u[0]*v[1]-u[1]*v[0]==0
cube=[(x,y,z) for x in range(7) for y in range(7) for z in range(7)]
def third(a,b):
    # all lattice points in the cube on line ab
    d=[b[i]-a[i] for i in range(3)]; g=gcd(gcd(abs(d[0]),abs(d[1])),abs(d[2])); d=[x//g for x in d]
    out=[]
    for t in range(-7,8):
        p=tuple(a[i]+t*d[i] for i in range(3))
        if all(0<=c<7 for c in p) and p!=a and p!=b: out.append(p)
    return out
res=[]
for trial in range(300):
    X,Y,Z=(random.choice(L) for _ in range(3))
    box=[(x,y,z) for x in X for y in Y for z in Z]
    S=[]
    for p in random.sample(box,27):
        if all(not col(a,b,p) for a,b in itertools.combinations(S,2)): S.append(p)
        if len(S)==10: break
    if len(S)<10: continue
    forb=set()
    for a,b in itertools.combinations(S,2): forb.update(third(a,b))
    free=[p for p in cube if p not in forb and p not in S]
    # axis-line bound per direction: each line holds <=2, chosen count, free sites
    bounds=[]
    for ax in range(3):
        tot=0
        for u in range(7):
            for v in range(7):
                line=[p for p in cube if [p[i] for i in range(3) if i!=ax]==[u,v]]
                c=sum(p in S for p in line); f=sum(p in free for p in line)
                tot+=min(2,c+f)
        bounds.append(tot)
    res.append((len(forb),min(bounds)))
fs=sorted(r[0] for r in res); bs=sorted(r[1] for r in res)
print('samples',len(res)); print('forbidden sites outside pattern: min/median/max',fs[0],fs[len(fs)//2],fs[-1],'of',343-10)
print('best axis-line upper bound on total: min/median/max',bs[0],bs[len(bs)//2],bs[-1],'(need 75)')
