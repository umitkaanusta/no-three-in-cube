"""Probability of an empty line in the triple fake, unconditional and given x_p=1 or 0 (exact integers)."""
import os,sys
import numpy as np
here=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,here); os.environ['N']='75'
from triple_fit import V,R,I,inv,ok,flat,orb,reps,rp,lines
w=np.load(here+'/triple75.npz')['w'].astype(np.int64)
Y=np.where(ok,w[inv],0); S2=Y.sum(2); S1=S2.sum(1); T=int(orb@S1); k=np.arange(V)
M2=(74*S2).ravel()[flat]; M2[k,k]=S1[rp]; Ii=I.astype(np.int64); L=Ii.sum(1)
def P0(m,one):       # triples on a line vanish, so P(empty)=1-E t+E C(t,2)
    q=((Ii@m)*Ii).sum(1); t=Ii@np.diag(m); return one-t+(q-t)/2
u=P0(M2,T/75)/(T/75)
P=np.array([(c//49,c//7%7,c%7) for c in range(V)])
step=np.array([np.abs(P[l[1]]-P[l[0]]) for l in lines]); axis=step.sum(1)==1; queen=step.max(1)==1
for n in (3,4,5,6,7): print('length',n,'min P(empty)',u[L==n].min().round(4))
print('expected empty axis lines',u[axis].sum(),' expected axis pairs',78+u[axis].sum())
a=[];b=[]
for i,p in enumerate(reps):
    Z=5402*Y[i]; Z[k,k]=74*S2[i]; Z[p]=74*S2[i]; Z[:,p]=74*S2[i]; Z[p,p]=S1[i]
    off=Ii[:,p]==0; z=P0(Z,S1[i])/S1[i]
    a.append(z[off].min()); A=M2-Z; o=T/75-S1[i]; b.append((P0(A,o)/o).min())
print('min P(empty | x_p=1), p off line',min(a)); print('min P(empty | x_p=0)',min(b))
