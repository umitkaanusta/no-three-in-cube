"""Count legal nine-point subsets with a marked containing box."""
from collections import Counter
from itertools import product,combinations
from math import gcd
from subprocess import check_output
from verify import collinear,check
from a7.test_slab_box import fano,triples,root

def key(t):
    a,b,c=t
    p,q=sorted([b-a,c-b])
    g=gcd(p,q)
    return p//g,q//g

def cells(signature):
    return list(product(*[(0,p,p+q) for p,q in signature]))

def main():
    # Reflections and independent positive scaling preserve collinearity.
    # A line through three cells must run through all three values on
    # each varying axis, so only equality of the reduced ratios matters.
    def shape(box):
        ratios=sorted(map(key,box))
        nonunit=sorted(set(ratios)-{(1,1)})
        return tuple((1,1) if r==(1,1) else (1,2+nonunit.index(r)) for r in ratios)
    counts=Counter(shape(t) for t in product(fano,triples,triples))
    data=''
    for signature in counts:
        pts=cells(signature)
        lines=[t for t in combinations(range(27),3) if collinear(*(pts[i] for i in t))]
        data+=str(len(lines))+'\n'+''.join('%d %d %d\n'%t for t in lines)
    output=check_output([root/'embeddings'],input=data,text=True,timeout=30).splitlines()
    assert len(output)==len(counts)
    total=nodes=secs=0
    for sig,line in zip(counts,output):
        num,calls,mask,t=line.split()
        pts=cells(sig)
        assert check(7,[p for i,p in enumerate(pts) if int(mask)>>i&1])==9
        total+=counts[sig]*int(num)
        nodes+=int(calls)
        secs+=float(t)
        print(sig,counts[sig],num)
    print('marked',total,'nodes',nodes,'seconds',secs)

if __name__=='__main__':main()
