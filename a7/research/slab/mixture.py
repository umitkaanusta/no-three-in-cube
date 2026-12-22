"""Is the pair table of the triple fake, restricted to three layers, a mixture of legal sets?
Tunes a random legal set to the target averages, then corrects the weights.
usage: hull.py LAYERS(e.g. 036) SECONDS THREADS OUT"""
import os,sys,time,subprocess
import numpy as np
from itertools import permutations,product
import scipy.sparse as sp
here=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,here+'/../local'); os.environ['N']='75'
from triple_fit import V,inv,ok,flat,orb,rp
lay=[int(c) for c in sys.argv[1]]; sec=float(sys.argv[2]); nt=int(sys.argv[3]); t0=time.time()
f_=os.environ.get('WEIGHTS');w=np.load(f_ or here+'/../local/triple75_relaxed.npz')['w'].astype(float)
S2=np.where(ok,w[inv],0).sum(2); S1=S2.sum(1)/74; y=S2.ravel()[flat]; y[np.arange(V),np.arange(V)]=S1[rp]; y*=75/(orb@S1)
P=[(a,b,c) for a in lay for b in range(7) for c in range(7)]; n=len(P); ix={p:i for i,p in enumerate(P)}
G=[49*a+7*b+c for a,b,c in P]; y=y[np.ix_(G,G)]
S=[]
for fx in ((0,1) if sorted(6-a for a in lay)==lay else (0,)):
  for sw,f1,f2 in product((0,1),repeat=3):
    g=[]
    for a,b,c in P:
        if sw:b,c=c,b
        g.append(ix[(6-a if fx else a, 6-b if f1 else b, 6-c if f2 else c)])
    S.append(np.array(g))
i,j=np.meshgrid(np.arange(n),np.arange(n),indexing='ij'); best=np.full((n,n),n*n)
for g in S: best=np.minimum(best,np.minimum(g[i],g[j])*n+np.maximum(g[i],g[j]))
_,oid=np.unique(best,return_inverse=True); oid=oid.reshape(n,n); D=oid.max()+1
tri=np.triu(np.ones((n,n),bool)); tgt=np.bincount(oid[tri],weights=y[tri],minlength=D)
print(f'layers {lay} stabiliser {len(S)} orbits {D} expected points {np.trace(y):.3f} pairs {tgt.sum()-np.trace(y):.2f}',flush=True)
pr=subprocess.Popen([os.environ['ORACLE']],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True)
pr.stdin.write(f'{n}\n'+'\n'.join('%d %d %d'%p for p in P)+'\n')
rng=np.random.default_rng(1);R0=1200
nseed=[1]
def sample(c,steps):
    nseed[0]+=1
    pr.stdin.write(f'{R0} {steps} {nseed[0]*7919} {nt}\n'+' '.join('%.6f'%v for v in c[oid].ravel())+'\n');pr.stdin.flush()
    X=np.zeros((R0,n),np.int8)
    for a in X:
        s=list(map(int,pr.stdout.readline().split()))[1:];a[s]=1
    return X
F=np.zeros((D,n*n));  # orbit counting matrix is applied through bincount instead
del F
up=np.nonzero(tri.ravel())[0];ou=oid.ravel()[up];Q=sp.csr_matrix((np.ones(len(up)),(up,ou)),shape=(n*n,D))
def counts(X): return (Q.T@((X[:,:,None]*X[:,None,:]).reshape(len(X),-1).T.astype(float))).T
diag=np.zeros(D,bool);diag[np.unique(np.diag(oid))]=True
c=np.where(diag,-.5,0.);sample(c,3000);it=0;avg=None;keep=[]
rt=np.sqrt(tgt)
while it<45:
    X=sample(c,1200);V_=counts(X);m=V_.mean(0);var=np.maximum(V_.var(0),tgt)
    c=np.clip(c+.35*(tgt-m)/var,-6,6);it+=1
print(f't {time.time()-t0:.0f} rough tuning done',flush=True)
def project(v):
    u=np.sort(v)[::-1];q=np.cumsum(u)-1;k=np.nonzero(u*np.arange(1,len(v)+1)>q)[0][-1];return np.maximum(v-q[k]/(k+1),0)
def fit(M,x,its):            # min |M x| on the simplex, accelerated with restarts
    v=np.ones(M.shape[1])
    for _ in range(12): v=M.T@(M@v);v/=np.linalg.norm(v)
    Lc=1.05*(v@(M.T@(M@v)));z=x.copy();t=1.
    for k in range(its):
        x1=project(z-(M.T@(M@z))/Lc);t1=(1+(1+4*t*t)**.5)/2
        if (z-x1)@(x1-x)>0: t1=1.;z=x1.copy()
        else: z=x1+(t-1)/t1*(x1-x)
        x=x1;t=t1
    return x
def rows(X): return ((counts(X)-tgt)/rt).T
X=np.concatenate([sample(c,-8000) for _ in range(4)]);M=rows(X);x=np.ones(len(X))/len(X);r=0
while True:
    x=fit(M,x,500);res=-M@x;d=np.linalg.norm(res);u=res/d
    if r%6==0: print(f't {time.time()-t0:.0f} pool {len(x)} support {(x>1e-9).sum()} distance {d:.5f}',flush=True)
    if d<1e-3 or time.time()-t0>sec: break
    k=(x>1e-10)|(np.arange(len(x))>=len(x)-2400);X=X[k];M=M[:,k];x=x[k]
    sd=(u@M).std();N_=[sample(np.clip(c+q*u/rt/sd,-9,9),-8000) for q in ((1.5,4.) if r%2 else (.7,2.5))]
    Xn=np.concatenate(N_);X=np.concatenate([X,Xn]);M=np.c_[M,rows(Xn)];x=np.r_[x,np.zeros(len(Xn))];r+=1
K=len(X);A=np.c_[counts(X),np.ones(K)].T;b=np.r_[tgt,1];B=M;base=np.log(.9*x+.1/K);th=np.zeros(D)
def dual(th):
    e=th@B+base;m=e.max();e=np.exp(e-m);Zs=e.sum();return m+np.log(Zs),e/Zs
f,lam=dual(th)
for r in range(60):       # Newton for the exponential tilt: positive weights, zero gradient = exact match
    g=B@lam
    if np.abs(g).max()<1e-13: break
    H=(B*lam)@B.T-np.outer(g,g);dl=np.linalg.solve(H+1e-10*np.trace(H)/D*np.eye(D),-g);t=1.
    while t>1e-6:
        f1,l1=dual(th+t*dl)
        if f1<=f+1e-4*t*(g@dl)+1e-14: break
        t/=2
    else: break
    th=th+t*dl;f,lam=f1,l1
    if np.abs(th).max()>1e4: break
print('sets',K,'rounds',r,'residual',np.abs(b-A@lam).max(),'entropy gap',f,'K*min weight',lam.min()*K,'K*max',lam.max()*K,'t',round(time.time()-t0,1))
if np.abs(b-A@lam).max()<1e-9: np.savez_compressed(sys.argv[4],n=n,sets=np.packbits(X,axis=1),lam=lam,lay=lay)
