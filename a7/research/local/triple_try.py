"""Explicit triple weight a_pq a_qr a_pr on noncollinear triples: evaluate all inequalities."""
import sys
import numpy as np
from itertools import product
from math import gcd
n=7; N=75
cells=list(product(range(n),repeat=3)); idx={c:i for i,c in enumerate(cells)}; V=343
lines=[]
for v in product(range(-6,7),repeat=3):
    if v<=(0,0,0) or gcd(*v)!=1: continue
    for p in cells:
        if tuple(a-b for a,b in zip(p,v)) in idx: continue
        l=[];q=p
        while q in idx: l.append(idx[q]); q=tuple(a+b for a,b in zip(q,v))
        if len(l)>=3: lines.append(l)
I=np.zeros((len(lines),V))
for i,l in enumerate(lines): I[i,l]=1
size=I.sum(1)
LEN=np.full((V,V),2)
for l in lines:
    for p in l:
        for q in l: LEN[p,q]=len(l)
LL=[np.array(l) for l in lines]
reps=[idx[c] for c in cells if c[0]<=c[1]<=c[2]<=3]
def codeg(a):
    """sum over r not collinear with p,q of a_pr a_qr"""
    G=a@a
    for l in LL:
        s=a[np.ix_(l,l)]
        G[np.ix_(l,l)]-=s@s
    np.fill_diagonal(G,0); return G
def build(theta):
    cap=np.where(LEN>2,theta/(LEN-1),1.0)
    b=np.ones(V)
    base=.22
    y=np.zeros((V,V))
    lo,hi=.1,.9
    f=np.full(V,.5)
    for _ in range(3000):           # symmetric target with row sums 74
        y=np.minimum(cap,np.outer(f,f)); np.fill_diagonal(y,0)
        f*=(74/y.sum(1))**.5
    y*=N/V
    a=np.where(y>0,1.0,0.)
    for _ in range(400):
        c=a*codeg(a)
        a*=(73*y/np.where(c>0,c,1))**(1/3)
    return a
def check(a):
    G=a*codeg(a); y2=G/73; y1=y2.sum(1)/74; s=N/y1.sum(); y2*=s; y1*=s; a=a*s**(1/3)
    M2=y2+np.diag(y1)
    out={'y1':(y1.min(),y1.max()),'cond cap':(1-np.array([(y2[p]@I.T-0)[I[:,p]>0].max()/y1[p] for p in reps])).min()}
    e1=[];e0=[];dd=[];d0=[]
    d=2-I@y1
    for p in reps:
        Y=a*np.outer(a[p],a[p])
        for l in LL:
            if p in l: Y[np.ix_(l,l)]=0
        Y[p]=0;Y[:,p]=0
        Z=Y+np.diag(y2[p]); keep=np.arange(V)!=p
        L=(Z-np.outer(y2[p],y2[p])/y1[p])[np.ix_(keep,keep)]/y1[p]
        w=np.linalg.eigvalsh(L+np.ones((V-1,V-1))/V); e1.append(w[0])
        r=M2[p]; Z0=(M2-Z)[np.ix_(keep,keep)]; m0=(y1-y2[p])[keep]
        L0=(Z0-np.outer(m0,m0)/(1-y1[p]))/(1-y1[p])
        e0.append(np.linalg.eigvalsh(L0+np.ones((V-1,V-1))/V)[0])
        # p present: moments with x_p=1
        Zf=Z.copy(); Zf[p]=y2[p]; Zf[:,p]=y2[p]; Zf[p,p]=y1[p]; mf=Zf[p]
        lm=I@mf
        D=4*y1[p]-2*(lm[:,None]+lm[None,:])+I@Zf@I.T
        tot=I@y1
        T=4-2*(tot[:,None]+tot[None,:])+I@M2@I.T
        dd.append(D.min()/y1[p]); d0.append((T-D).min()/(1-y1[p]))
    out.update({'eig x_p':min(e1),'eig 1-x_p':min(e0),'x_p dd':min(dd),'(1-x_p) dd':min(d0)})
    return out
if __name__=='__main__':
    for t in map(float,sys.argv[1:]):
        a=build(t); print(t,{k:(np.round(v,5)) for k,v in check(a).items()},flush=True)
