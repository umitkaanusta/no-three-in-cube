"""Rigorous check that the relaxed triple fake, restricted to three layers, is a mixture of legal sets.
Stored: legal sets and positive weights matching the pair table up to a residual. The residual is
absorbed by changing the weights of well-weighted sets, which stay positive (bound below).
usage: check_mixture.py 036 [135 ...]"""
import os,sys
import numpy as np
from itertools import product
here=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,here+'/../local'); os.environ['N']='75'
from triple_fit import V,inv,ok,flat,orb,rp
w=np.load(here+'/../local/triple75_relaxed.npz')['w'].astype(np.int64)
S2=np.where(ok,w[inv],0).sum(2); S1=S2.sum(1); T=int(orb@S1); M=(74*S2).ravel()[flat]; M[np.arange(V),np.arange(V)]=S1[rp]
for name in sys.argv[1:]:
    d=np.load(f'{here}/mix{name}.npz'); lay=[int(c) for c in name]; P=np.array([(a,b,c) for a in lay for b in range(7) for c in range(7)]); n=len(P)
    X=np.unpackbits(d['sets'],axis=1)[:,:n].astype(np.int64); lam=d['lam']; assert (lam>=0).all() and len(X)==len(lam)
    # legality of every set, by cross products
    for x in X:
        Q=P[x>0]; m=len(Q)
        for i in range(m-2):
            D=Q[i+1:]-Q[i]; c=np.cross(D[:,None],D[None]); z=~c.any(2); assert z.sum()==len(D)
    G=P@np.array([49,7,1]); t=M[np.ix_(G,G)]*(75/T)
    # pair classes under the symmetries preserving the pattern
    ix={tuple(p):i for i,p in enumerate(P)}; best=np.full((n,n),n*n); i,j=np.indices((n,n)); num=0
    for fx in ((0,1) if sorted(6-a for a in lay)==lay else (0,)):
        for sw,f,h in product((0,1),repeat=3):
            g=[]
            for a,b,c in P:
                if sw:b,c=c,b
                g.append(ix[(6-a if fx else a,6-b if f else b,6-c if h else c)])
            g=np.array(g); assert (M[np.ix_(G[g],G[g])]==M[np.ix_(G,G)]).all(); best=np.minimum(best,np.minimum(g[i],g[j])*n+np.maximum(g[i],g[j])); num+=1
    _,o=np.unique(best,return_inverse=True); o=o.reshape(n,n); up=np.triu_indices(n); D=o.max()+1
    A=np.zeros((D+1,len(X)),np.int64); A[D]=1
    for k,x in enumerate(X):
        q=np.nonzero(x)[0]; s=np.triu_indices(len(q)); A[:D,k]=np.bincount(o[q[s[0]],q[s[1]]],minlength=D)
    b=np.r_[np.bincount(o[up],weights=t[up],minlength=D),1.]
    rho=np.abs(b-A@lam).max()+1e-9                         # 1e-9 dominates all rounding in this line
    keep=lam>.05/len(lam); B=A[:,keep]; H=B@B.T; tr=int(np.trace(H))
    # Rump: if floating Cholesky of H-mu I succeeds, lambda_min(H) >= mu - (D+2)*2^-52*trace (factor 10 for safety)
    mu=.5*np.linalg.eigvalsh(H.astype(float))[0]; err=10*(D+3)*2**-52*tr; assert mu>2*err
    np.linalg.cholesky(H.astype(float)-mu*np.eye(D+1)); sig=(mu-err)**.5
    change=rho*(D+1)**.5/sig                                # largest weight change needed for an exact match
    assert change<lam[keep].min()
    print(name,'verified: legal sets',len(X),'classes',D,'symmetries',num,'| needed change %.1e < smallest adjustable weight %.1e'%(change,lam[keep].min()),flush=True)
