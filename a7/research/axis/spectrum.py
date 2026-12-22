"""Run with build/a7/research/venv/bin/python -m a7.research.axis.spectrum"""
import numpy as np
from collections import Counter
from a7.research.axis.signs import form,maximum

def results(S):
    for axis in range(3):
        base,W,k=form(S,axis)
        C=np.zeros((k+1,k+1))
        for (i,j),w in W.items(): C[i,j]=C[j,i]=w
        top=np.linalg.eigvalsh(C)[-1]
        active=sum(np.any(C!=0,axis=1))
        exact=maximum(W)
        assert active<=3*exact and top<=exact+1e-8
        yield base,round(float(top),3),exact,int(np.ceil((base+top)/4-1e-9)),(base+exact)//4
stats=Counter()
for l in open('a7/research/shared/archive7.txt'):
    S=[tuple(map(int,w)) for w in l.split()[3:]]
    t=list(results(S))
    if len(S)==74:print(t)
    else:stats[max(x[3] for x in t)]+=1
print(stats)
