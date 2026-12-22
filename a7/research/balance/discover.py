"""Optional numerical search for the weights. The integer verifier reads position5.txt."""
from itertools import combinations_with_replacement
import numpy as np
from model import apply,cube_group
from a7.research.elegant.nearsym import optima
from a7.research.balance.position import index

def main():
    perm=np.array([[index(apply(g,(i//25,i//5%5,i%5),5)) for i in range(125)] for g in cube_group()])
    reps=sorted({min(tuple(sorted(u)) for u in perm[:,list(map(index,S))]) for S in optima(5,40)})
    sets=np.array([perm[:,list(v)] for v in reps]).reshape(-1,40)
    D=np.zeros((len(sets),125))
    D[np.arange(len(D))[:,None],sets]=1
    rows={}
    for p in map(index,combinations_with_replacement(range(3),3)):
        idx=np.where(D[:,p]>0)[0]
        if len(idx):
            X=D[idx]; X[:,p]=0
            rows[p]=idx//48,X
    def scores(weights):
        values=np.zeros(len(reps))
        for p,v in weights.items():
            I,X=rows[p]
            values+=np.bincount(I,39*(X@v)**2-X@(v*v),minlength=len(reps))
        return values
    w=np.ones(len(reps))
    for _ in range(30):
        weights={}
        for p,(I,X) in rows.items():
            Y=X*w[I,None]
            ev,b=np.linalg.eigh(39*(X.T@Y)-np.diag(Y.sum(0)))
            if ev[0]<-1e-6:weights[p]=b[:,0]
        f=scores(weights)
        if f.max()<0:
            for scale in range(1,1001):
                rounded={p:np.rint(v*scale) for p,v in weights.items()}
                if scores(rounded).max()<0:
                    for p,v in rounded.items():print(p,*map(int,v))
                    return
        if not np.any(f):break
        w*=np.exp(3*f/np.abs(f).max())
        w/=w.mean()
    raise RuntimeError('no weights found')

if __name__=='__main__':
    main()
