"""Classify Q <= D and Q == D mod 4 up to permutation and sign switches."""
from itertools import product
from collections import Counter

def equivalent(A,B):
    if len(A)!=len(B):return False
    def labels(M):return [sorted(map(abs,r)) for r in M]
    a,b=labels(A),labels(B)
    if sorted(a)!=sorted(b):return False
    def extend(f):
        if len(f)==len(A):return True
        i=max((v for v in range(len(A)) if v not in f),
              key=lambda v:sum(bool(A[v][j]) for j in f))
        for u in range(len(B)):
            if a[i]!=b[u] or any(u==v for v,s in f.values()):continue
            for t in (1,-1):
                if all(A[i][j]==s*t*B[u][v] for j,(v,s) in f.items()):
                    if extend(dict(list(f.items())+[(i,(u,t))])):return True
        return False
    return extend({})

def good(M,d):
    edges=[(i,j,w) for i,r in enumerate(M) for j,w in enumerate(r[:i]) if w]
    if (d-sum(w for i,j,w in edges))%4 or any(sum(r)%2 for r in M):return False
    return all(sum(w*s[i]*s[j] for i,j,w in edges)<=d
               for s in product((1,-1),repeat=len(M)))

def classify(d,prev):
    result=[]
    for w in range(1,d+1):
        for H in prev[d-w]:
            # Attach a zero vertex for a merged variable absent from H.
            for u in range(-1,len(H)):
                other=[j for j in range(len(H)) if j!=u]
                if any(abs(H[i][j])>w for i in other for j in other):continue
                L=[H[u][j] if u>=0 else 0 for j in other]
                choices=[[(t,c-t) for t in range(-w,w+1) if abs(c-t)<=w] for c in L]
                # Outside H all nonzero pairs are (v,-v). With signs
                # opposite, optimizing these terms gains 2*sum(v).
                opts=[tuple([1]*i) for i in range(1+(d+w)//2)]
                if w>=2:opts+=[(2,)]
                if w>=2 and d+w>=6:opts+=[(1,2)]
                if w>=3:opts+=[(3,)]
                for splitter in product(*choices):
                    for tails in opts:
                        n=2+len(L)+len(tails)
                        M=[[0]*n for _ in range(n)]
                        M[0][1]=M[1][0]=w
                        for i,h in enumerate(other,2):
                            for j,k in enumerate(other,2):M[i][j]=H[h][k]
                        for j,(a,b) in enumerate(splitter+tuple((v,-v) for v in tails),2):
                            M[0][j]=M[j][0]=a
                            M[1][j]=M[j][1]=b
                        if good(M,d) and not any(equivalent(M,B) for B in result):result.append(M)
    return result

if __name__=='__main__':
    classes=[[[]]]
    for d in (1,2,3):
        R=classify(d,classes)
        classes.append(R)
        print(d,len(R),Counter(map(len,R)))
        for M in R:
            print(' '.join(f'{i}{j}:{w}' for i,r in enumerate(M) for j,w in enumerate(r[:i]) if w))
