"""Projection ablation. Mode 0 checks coordinate planes, 2 all slopes."""
from collections import Counter,defaultdict
from pathlib import Path
from random import Random
from subprocess import check_output
from time import monotonic
import sys
from a7.profile_check import read
from a7.test_budget import solve
from verify import load,check

root=Path('build/a7/partial')

def job(n,s,indices):
    ids=sorted(n*n*x+n*y+z for x,y,z in s)
    return ' '.join(map(str,[len(ids),sum(1<<i for i in indices),*ids]))+'\n'

def run(n,data,mode,limit,emit=False):
    args=[root/f'v{n}',str(mode),str(limit)]+(['print'] if emit else [])
    out=check_output(args,input=data,text=True,timeout=120)
    found=[]
    for l in out.splitlines():
        tag,*rest=l.split()
        if tag=='SET':
            s=tuple(sorted(tuple(map(int,p)) for p in rest))
            if mode==2:assert check(n,s)==len(s)
            found.append(s)
        else:
            assert tag=='END'
            cut,nodes,count=map(int,rest)
            assert not emit or count==len(found)
            yield cut,nodes,count,found
            found=[]

def controls():
    for n,k,num in [(3,16,2),(4,28,14),(5,40,4898),(7,74,1)]:
        if n==7:
            sets=[tuple(sorted(map(tuple,load('results/n7.txt')[1])))]
        else:
            sets=solve(n,k)
            assert not solve(n,k+1)
        assert len(sets)==num
        for length in [0,(n-1)**2//2,n*n]:
            rng=Random(104)
            keys=rng.sample(range(n*n),length)
            groups=defaultdict(set)
            for s in sets:
                a=Counter((x,y) for x,y,z in s)
                b=Counter((x,z) for x,y,z in s)
                c=Counter(n*y+z for x,y,z in s)
                key=tuple(sorted(a.items())),tuple(sorted(b.items())),tuple(c[i] for i in keys)
                groups[key].add(s)
            data=''.join(job(n,next(iter(g)),keys) for g in groups.values())
            start=monotonic()
            results=list(run(n,data,2,0,True))
            assert len(results)==len(groups)
            for g,(cut,nodes,count,found) in zip(groups.values(),results):
                assert not cut and count==len(g) and set(found)==g
            print('control',n,length,len(groups),num,sum(r[1] for r in results),round(monotonic()-start,3),flush=True)

def orders(s,idx):
    rng=Random(430+idx)
    a=rng.sample(range(7),7)
    b=rng.sample(range(7),7)
    order=[7*y+z for y in a[:6] for z in b[:6]]
    rng.shuffle(order)
    cnt=Counter(7*y+z for x,y,z in s)
    # Optimistic, witness-dependent ordering. This leaks no counts
    # into the solver apart from the indices explicitly specified.
    zero=sorted(range(49),key=lambda i:(cnt[i],rng.random()))
    return {'random':order,'sparse':zero}

def sample(step,limit,mode,lengths):
    sets=[s for _,s in read(Path('a7/profile_masks.txt'))][::step]
    for length in lengths:
        for label in (['random'] if length in (0,49) else ['random','sparse']):
            data=''
            for idx,s in enumerate(sets):
                order=orders(s,idx*step)[label]
                data+=job(7,s,range(49) if length==49 else order[:length])
            start=monotonic()
            results=list(run(7,data,mode,limit))
            assert len(results)==len(sets)
            assert mode or all(cut or count>=1 for cut,_,count,_ in results)
            hist=Counter('limit' if cut else 'none' if not count else 'unique' if count==1 else 'many'
                         for cut,_,count,_ in results)
            print('sample',mode,length,label,len(sets),dict(hist),sum(r[1] for r in results),round(monotonic()-start,3),flush=True)
            (root/f'sample-{step}-{limit}-{mode}-{length}-{label}').write_text(
                ''.join(f'{i*step} {c} {n} {k}\n' for i,(c,n,k,_) in enumerate(results)))

if __name__=='__main__':
    if len(sys.argv)==1:controls()
    else:sample(*map(int,sys.argv[1:4]),list(map(int,sys.argv[4:])))
