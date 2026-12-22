"""Exact integer check of the fake triple distribution for 75 points (LOCAL.md, Section 6).
Weights: triple75.npz, one positive integer per cube class of noncollinear triples.
Usage: triple_fake.py            verify
       triple_fake.py make FILE  round fitted log-weights first
FAKE=path selects another weight file."""
import os,sys
import numpy as np
from concurrent.futures import ThreadPoolExecutor
here=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,here)
os.environ['N']='75'
from triple_fit import P,R,V,W,I,inv,ok,flat,orb,reps,rp,syms
path=os.environ.get('FAKE',here+'/triple75.npz')
if len(sys.argv)>2:
    lw=np.load(sys.argv[2]); w=np.exp(lw); w=np.maximum(1,np.rint(w*250/w.mean())).astype(np.int64)
    np.savez_compressed(path,w=w.astype(np.int32))
w=np.load(path)['w'].astype(np.int64); assert w.shape==(W,) and w.min()>0
Y=np.where(ok,w[inv],0)
# support: zero exactly on repeated cells and collinear triples (cross products, independent of the line list)
for i,p in enumerate(reps):
    D=P-P[p]; c=np.cross(D[:,None,:],D[None,:,:]); assert ((Y[i]==0)==~c.any(2)).all()
# common scale: y_pqr=5402 Y, y_pq=74 S2, y_p=S1 with 5402=73*74
S2=Y.sum(2); S1=S2.sum(1); T=int(orb@S1)            # sum of y_p; E[1] = T/75
M2=(74*S2).ravel()[flat]; assert (M2==M2.T).all()    # catches errors in the symmetry tables
for g in syms: assert (M2[np.ix_(g,g)]==M2).all()
M2[np.arange(V),np.arange(V)]=S1[rp]
assert (M2.sum(1)==75*S1[rp]).all()                  # size equation
B=(2-75*I.astype(np.int64)); same=(I.astype(int)@I.T.astype(int))
def pd(A):
    """rigorous lower bound: A*2^32 - LL^T has infinity norm below mu*2^32"""
    mu=int(np.diag(A).min()//2000)
    L=np.rint(np.linalg.cholesky((A-mu*np.eye(len(A),dtype=np.int64)).astype(float))*65536).astype(np.int64)
    assert int((A.diagonal().max()))*2**32<2**62
    E=(A-mu*np.eye(len(A),dtype=np.int64))*2**32-L@L.T
    assert int(np.abs(E).sum(1).max())<mu*2**32
def fl(M):
    assert 73*73*int(M.sum())<2**53                  # all partial sums are exact in double precision
    return M.astype(float)
def one(i):
    p=reps[i]; Z=5402*Y[i]; k=np.arange(V)
    Z[k,k]=74*S2[i]; Z[p]=74*S2[i]; Z[:,p]=74*S2[i]; Z[p,p]=S1[i]
    assert (Z.sum(1)==75*Z[p]).all()
    A=M2-Z; keep=k!=p; assert A.min()>=0 and (A[p]==0).all()
    Bf=B.astype(float); out=[]
    for m,on in((Z,True),(A,False)):
        pd(m[np.ix_(keep,keep)])
        F=fl(m)@Bf.T                                  # 75 E[. x_q d_l]
        tot=F.sum(0)                                  # 75^2 E[. d_l]
        G=tot[None,:]-75*F                            # 75^2 E[. (1-x_q) d_l]
        zero=np.zeros_like(F,bool)
        if on: zero=(I[:,p]>0)[None,:]&(I.T>0); zero[p]=False
        else: zero[p]=True
        assert (F[zero]==0).all() and (F[~zero]>0).all()
        assert (G>=0).all()
        DD=Bf@F; assert DD.min()>0
        out.append(DD.min()/(75*fl(m).sum()/75))
    # products of three cell facts
    one_=T//75 if T%75==0 else T/75
    y1=S1[rp]; assert (S1[i]-Z[p][:,None]-Z[p][None,:]+Z>=0)[np.ix_(keep,keep)].all()
    N3=one_-y1[p]-y1[:,None]-y1[None,:]+Z[p][:,None]+Z[p][None,:]+M2-Z
    N3[k,k]=(one_-y1[p]-y1+Z[p]); assert N3[np.ix_(keep,keep)].min()>=0
    return out
with ThreadPoolExecutor(4) as ex: r=list(ex.map(one,range(R)))
print('verified exactly:',W,'triple classes; weights',w.min(),'to',w.max())
