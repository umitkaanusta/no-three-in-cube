"""Mean number of collinear triples under independent random relabelling of the axes, exact and sampled.
python3 a7/research/axis/relabel_mean.py   (repository root)"""
import random
from collections import Counter
from fractions import Fraction as Q
from itertools import combinations,permutations
from math import gcd
c=Counter()
for a,b,d in permutations(range(7),3): g=gcd(b-a,d-a)*(1 if b>a else -1); c[(b-a)//g,(d-a)//g]+=1
p2=sum(Q(v,210)**2 for v in c.values()); p3=sum(Q(v,210)**3 for v in c.values()); print('p2 =',p2,' p3 =',p3)
sets=[('W',next(l.split()[3:] for l in open('a7/research/shared/archive7.txt') if len(l.split())==77))]
sets+=[(l.split()[0],l.split()[4:]) for l in open('a7/research/axis/examples.txt') if l.startswith('plane75')]
random.seed(1)
for name,w in sets:
    S=[tuple(map(int,x)) for x in w]; T=[t for t in combinations(S,3) if sorted(len(set(x)) for x in zip(*t)) in ([1,3,3],[3,3,3])]
    A2=sum(any(len(set(x))==1 for x in zip(*t)) for t in T); A3=len(T)-A2; r=[]
    for _ in range(150):
        P=[random.sample(range(7),7) for _ in range(3)]; k=0
        for p,q,s in T:
            a,b,d=[P[i][q[i]]-P[i][p[i]] for i in range(3)]; e,f,g=[P[i][s[i]]-P[i][p[i]] for i in range(3)]
            k+=a*f==b*e and b*g==d*f and a*g==d*e
        r.append(k)
    print(name,'A2',A2,'A3',A3,'exact mean %.2f'%float(p2*A2+p3*A3),'sampled mean %.2f'%(sum(r)/150),'range',min(r),max(r))
