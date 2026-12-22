"""Fit one weight per cube-class of noncollinear triples so that all listed triple conditions hold.
usage: triple_fit.py SECONDS DD(0/1) IN|- OUT [N]"""
import sys,time
import numpy as np
from itertools import permutations,product
from concurrent.futures import ThreadPoolExecutor
from scipy.optimize import minimize
sys.path.insert(0,__file__.rsplit('/',1)[0])
from triple_try import cells,idx,lines,I,LEN,V,reps
import os
N=float(os.environ.get('N','75'))
T0=time.time()
P=np.array(cells)
syms=[]
for pm in permutations(range(3)):
    for sg in product((0,1),repeat=3):
        Q=P[:,pm].copy()
        for k in range(3):
            if sg[k]: Q[:,k]=6-Q[:,k]
        syms.append(Q@np.array([49,7,1]))
syms=np.array(syms)
R=len(reps)
# orbit ids of triples containing each representative
ids=[];q,r=np.meshgrid(np.arange(V),np.arange(V),indexing='ij')
def key(p):
    best=np.full((V,V),V**3,dtype=np.int64)
    for g in syms:
        a=np.full((V,V),g[p]);b=g[q];c=g[r]
        lo=np.minimum(np.minimum(a,b),c);hi=np.maximum(np.maximum(a,b),c);mid=a+b+c-lo-hi
        best=np.minimum(best,(lo*V+mid)*V+hi)
    bad=(q==r)|(q==p)|(r==p)
    for l in lines:
        if p in l: bad[np.ix_(l,l)]=True
    best[bad]=-1
    return best
ex=ThreadPoolExecutor(4)
keys=np.array(list(ex.map(key,reps)))
u,inv=np.unique(keys,return_inverse=True); inv=inv.reshape(keys.shape)-1   # -1 = forbidden
W=len(u)-1; ok=inv>=0
# map cell q -> (rep, symmetry)
rp=np.zeros(V,int);gm=np.zeros(V,int)
for q0 in range(V):
    for gi,g in enumerate(syms):
        if g[q0] in reps: rp[q0]=reps.index(g[q0]);gm[q0]=gi;break
flat=(rp[:,None]*V+syms[gm])          # M2[q,s]=y2rep[flat]
orb=np.bincount(rp,minlength=R)
B=2/N-I
def moments(w):
    Y=np.where(ok,w[inv],0.); y2=Y.sum(2)/(N-2); y1=y2.sum(1)/(N-1)
    return Y,y2,y1
def full(Y,y2,y1):
    M2=y2.ravel()[flat]; M2[np.arange(V),np.arange(V)]=y1[rp]
    Z=Y.copy()
    for i,p in enumerate(reps):
        Z[i][np.arange(V),np.arange(V)]=y2[i]; Z[i][p]=y2[i];Z[i][:,p]=y2[i];Z[i][p,p]=y1[i]
    return M2,Z
d1=d2=dl=float(os.environ.get('MARGIN','.01'))
act=[(np.zeros(0,int),)*2 for _ in range(2*R)]
J=np.ones((V,V))/N
def cellline(p,m,sc,both):
    """x_q d and (1-x_q) d inside the block x_p (or 1-x_p); returns values with identically zero ones masked"""
    C=m@B.T/sc; K=(m.sum(0)/N)@B.T/sc-C
    if both:
        z=(I[:,p]>0)[None,:]&(I.T>0); z[p]=False; C=np.where(z,1.,C); K[p]=1.
    else: C[p]=1.
    return C,K
CAP=float(os.environ.get('CAP','0'))   # wanted slack of long lines given an occupied cell (0.2 for the relaxed fake)
through=(I.T>0)&(I.sum(1)>=5)[None,:]
def one(i,M2,Z):
    p=reps[i];keep=np.arange(V)!=p;s=N/V;val=0;Gs=[]
    for j,(m,dd,sc) in enumerate(((Z,d1,s),(M2-Z,d2,1-s))):
        lam,U=np.linalg.eigh(m[np.ix_(keep,keep)]/sc)
        h=np.maximum(dd-lam,0);val+=(h**2).sum()
        k=h>0;G=np.zeros((V,V));G[np.ix_(keep,keep)]=-2/sc*(U[:,k]*h[k])@U[:,k].T
        a,b=act[2*i+j]
        if len(a):
            BZ=B@m; x=np.einsum('ij,ij->i',BZ[a],B[b])/sc
            h2=np.maximum(dl-x,0);val+=(h2**2).sum();c=-2/sc*h2
            g=(B[a]*c[:,None]).T@B[b];G+=(g+g.T)/2
        C,K=cellline(p,m,sc,j==0);hc=np.maximum(dl/4-C,0)
        if j==0: hc[p]=np.where(through[p],np.maximum(CAP-C[p],0),hc[p])
        hk=np.maximum(dl/4-K,0)
        val+=(hc**2).sum()+(hk**2).sum()
        H=-2/sc*(hc-hk)@B; H+=np.ones((V,1))*((-2/sc)*(hk.sum(0)@B)/N)[None,:]
        G+=(H+H.T)/2
        Gs.append(G)
    return val,Gs[0]-Gs[1],Gs[1]
def f(lw):
    w=np.exp(lw);Y,y2,y1=moments(w);tot=orb@y1;s=N/tot
    M2,Z=full(Y*s,y2*s,y1*s)
    res=list(ex.map(lambda i:one(i,M2,Z[i]),range(R)))
    val=sum(x[0] for x in res);Gm=sum(x[2] for x in res)
    g2=np.bincount(flat.ravel(),weights=(Gm*(1-np.eye(V))).ravel(),minlength=R*V).reshape(R,V)
    g1=np.bincount(rp,weights=np.diag(Gm),minlength=R)
    gY=np.zeros((R,V,V))
    for i,p in enumerate(reps):
        G=res[i][1]; dg=np.diag(G).copy(); h=g2[i]+dg+G[p]+G[:,p]; h[p]=0
        h=h+(g1[i]+G[p,p])/(N-1)
        gY[i]=G+h[:,None]/(N-2)
    gw=np.bincount(inv[ok],weights=gY[ok],minlength=W)
    lin=np.bincount(inv[ok],weights=(np.broadcast_to(orb[:,None,None],ok.shape)[ok])/((N-2)*(N-1)),minlength=W)
    c=(gw@w)*s/N
    return val,s*(gw-c*lin)*w
def report(lw,scan=True):
    Y,y2,y1=moments(np.exp(lw));s=N/(orb@y1);M2,Z=full(Y*s,y2*s,y1*s);r0=N/V
    def g(i):
        p=reps[i];keep=np.arange(V)!=p;o=[];new=[]
        for m,sc in((Z[i],y1[i]*s),(M2-Z[i],1-y1[i]*s)):
            o.append(np.linalg.eigvalsh(m[np.ix_(keep,keep)]/sc)[0])
            if scan:
                D=(B@m@B.T)/sc;o.append(D.min());C,K=cellline(p,m,sc,len(o)==2);o+=[C.min(),K.min()];a,b=np.nonzero(np.triu(D<.03))
                if len(a)>60000:
                    k=np.argpartition(D[a,b],60000)[:60000];a,b=a[k],b[k]
                new.append((a,b))
        return o,new
    r=list(ex.map(g,range(R)))
    o=np.array([x[0] for x in r]).min(0)
    print(round(time.time()-T0,1),'y1',(y1*s).min().round(4),(y1*s).max().round(4),
          '[eig,dd,xd,(1-x)d | present, absent]' if scan else '[eig+,eig-]',o.round(5),flush=True)
    return r
if __name__=='__main__':
    sec=float(sys.argv[1]);dd=int(sys.argv[2])
    print('classes',W,'setup',round(time.time()-T0,1),flush=True)
    if sys.argv[3]=='-':
        L=[np.ones(W)]; lw=np.zeros(W)
    else: lw=np.load(sys.argv[3])
    if dd==9:   # gradient test
        rng=np.random.default_rng(0);lw=lw+.1*rng.normal(size=W);v=rng.normal(size=W);a,g=f(lw)
        print((f(lw+1e-5*v)[0]-f(lw-1e-5*v)[0])/2e-5,g@v);sys.exit()
    last=float('inf')
    class Stop(Exception):pass
    while time.time()-T0<sec:
        r=report(lw,bool(dd))
        if dd and CAP==0 and min(min(x[0]) for x in r)>1e-4: break
        if dd:
            for i in range(R):
                for j in range(2):
                    old=act[2*i+j];k=np.unique(np.concatenate([old[0]*5000+old[1],r[i][1][j][0]*5000+r[i][1][j][1]]))
                    act[2*i+j]=(k//5000,k%5000)
        cur=[lw]
        def cb(x):
            cur[0]=x.copy()
            if time.time()-T0>sec: raise Stop
        try: s_=minimize(f,lw,jac=True,method='L-BFGS-B',callback=cb,options=dict(maxiter=15 if dd else 40,maxcor=20,ftol=0,gtol=0));lw=s_.x;v=s_.fun
        except Stop: lw=cur[0];v=None
        np.save(sys.argv[4],lw);print('loss',v,flush=True)
        if v==0 or (v is not None and not dd and v>=last*(1-1e-6)): break
        last=v if v is not None else last
    report(lw,True)
