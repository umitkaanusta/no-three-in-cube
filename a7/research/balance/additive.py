"""python3 -m a7.research.balance.additive (NumPy). Only the preconditioner uses floats."""
from itertools import product
from model import cube_group,apply
from verify import check
import numpy as np

data=[
'001 003 013 014 020 021 032 040 042 101 111 113 120 124 134 140 142 203 204 210 230 231 241 243 302 310 323 324 330 334 341 343 402 404 412 414 421 423 431 433',
'003 004 011 013 020 024 030 032 041 042 101 102 110 111 124 133 134 140 143 203 204 210 214 240 241 301 302 312 314 320 330 331 343 344 412 423 431 433 442 444']
def gram():
    dirs=[v for v in product(range(-4,5),repeat=3) if any(v)]
    ids={v:i for i,v in enumerate(dirs)}
    G=np.zeros((728,728),dtype=np.int64)
    for row in data:
        A=[tuple(map(int,p)) for p in row.split()]
        assert check(5,A)==40
        for g in cube_group():
            S=[apply(g,p,5) for p in A]
            for p in S:
                indices=[ids[tuple(a-b for a,b in zip(q,p))] for q in S if q!=p]
                G[np.ix_(indices,indices)]+=39
                G[indices,indices]-=1
    return G
if __name__=='__main__':
    G=gram()
    R=np.linalg.inv(np.linalg.cholesky(G.astype(float)))
    assert np.isfinite(R).all() and abs(R).max()<1
    B=np.rint(R*100000).astype(np.int64)
    # Every summand and every partial dot product is bounded by
    # ||B||_inf^2 ||G||_inf, using maximum absolute row sums.
    norm=lambda U:int(abs(U).sum(1).max())
    bound=norm(B)**2*norm(G)
    assert bound<2**63
    H=B@G@B.T
    err=norm(H-10**10*np.eye(728,dtype=np.int64))
    assert err<10**10
    print('entry arithmetic bound',bound,'row error',err,'of',10**10)
