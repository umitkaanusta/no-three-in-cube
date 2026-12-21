"""Integer certificate for an involution overlap. No line assumptions."""
from a7.orbit48 import G,I,apply,kind,orbits
from collections import Counter
from time import monotonic
from subprocess import check_output
from pathlib import Path
from fractions import Fraction
from itertools import permutations,combinations,product

def costdata(o,n,w,gs):
    rows=[]
    for i,p in enumerate(o):
        c=Counter()
        for g in gs:
            c[apply(g,p,n)]+=w[kind(g)]
        assert all(q in o for q in c)
        rows.append((c[p],*(c[q] for q in o[:i])))
    return tuple(rows)

def encode(rows):
    width=max(1,max(x for row in rows for x in row).bit_length())
    out=[len(rows),width]
    for f,*r in rows:
        out.append(f)
        for b in range(width):
            out.append(sum(1<<j for j,value in enumerate(r) if value>>b&1))
    return ' '.join(map(str,out))+'\n'

def add(x,y):
    z=[10**6]*(len(x)+len(y)-1)
    for i,a in enumerate(x):
        for j,b in enumerate(y):
            z[i+j]=min(z[i+j],a+b)
    return z

def generic():
    # Fix the absolute coordinate ordering, indexing signs by position.
    blocks=list(permutations((1,2,3)))
    def parity(b):
        return sum(x>y for x,y in combinations(b,2))%2
    pairs=list(combinations(range(3),2))
    edge=[]
    def point(b,s):
        return tuple(3+t*u for t,u in zip(b,s))
    signs=list(product((-1,1),repeat=3))
    for a in blocks:
        if parity(a):continue
        for b in blocks:
            if not parity(b):continue
            i,j=[d for d in range(3) if a[d]!=b[d]]
            edge.append(pairs.index((i,j)))
    # Verify all multiplicities directly from the original group.
    for a in blocks:
        for s in signs:
            p=point(a,s)
            cnt=Counter(apply(g,p,7) for g in I)
            for b in blocks:
                for t in signs:
                    if a==b:expect=s!=t
                    elif parity(a)==parity(b):expect=False
                    else:
                        i,j=[d for d in range(3) if a[d]!=b[d]]
                        expect=s[i]*s[j]==t[i]*t[j]
                    assert cnt[point(b,t)]==int(expect)
    return int(check_output(['build/a7/orbit48/generic'],input=' '.join(map(str,edge)),text=True))

def evaluate(n,k,w=(1,1,1,1,1),verbose=False):
    assert min(w)>=0 and sum(w)>0
    start=monotonic()
    parts=Counter()
    signed=0
    for o in orbits(n,G):
        if len(o)<=24:parts[costdata(o,n,w,I)]+=1
        else:
            assert len(o)==48
            signed+=6
            # Ignore cross-block edges in the generic orbit. Keep all
            # sign changes inside each of six ordered absolute triples.
            sign=[g for g in I if kind(g)<3]
            for p in o:
                block=sorted([p]+[apply(g,p,n) for g in sign])
                if block[0]==p:parts[costdata(block,n,w,sign)]+=1
    data=''.join(map(encode,parts))
    lines=check_output([Path('build/a7/orbit48/cost')],input=data,text=True,timeout=30).splitlines()
    assert len(lines)==len(parts)
    dp=[0]
    offsets=Counter()
    for o,l in zip(parts,lines):
        costs=list(map(int,l.split()))
        if verbose:print(len(o),parts[o],costs)
        assert costs[-1]==sum(r[0]+2*sum(r[1:]) for r in o)
        offsets[len(o),min(x-5*i for i,x in enumerate(costs))]+=parts[o]
        for _ in range(parts[o]):dp=add(dp,costs)
    assert len(dp)==n**3+1
    val=Fraction(dp[k],sum(w[kind(g)] for g in I))
    print('bound',n,k,w,dp[k],val,float(val),round(monotonic()-start,3),flush=True)
    if signed and tuple(w)==(1,1,1,1,1):
        assert signed==6 and n==7
        offsets[8,-9]-=signed
        offsets[48,generic()]+=1
        assert sum(m*t for (m,_),t in offsets.items())==n**3
        lower=5*k+sum(c*t for (_,c),t in offsets.items())
        print('joint',offsets,lower,'seconds',round(monotonic()-start,3))
        return Fraction(lower,19)
    return val
if __name__=='__main__':
    for n,k in [(3,16),(4,28),(5,40),(7,75)]:evaluate(n,k,verbose=n==7)
