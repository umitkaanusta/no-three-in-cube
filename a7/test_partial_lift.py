"""Hide a square in the third view. Count all plane-legal lifts separately."""
from collections import Counter,defaultdict
from itertools import product
from functools import lru_cache
from random import Random
from subprocess import check_output
from time import monotonic
from pathlib import Path
import sys
from verify import load
from a7.profile_check import read
from a7.test_partial import job,root,run
from a7 import test_budget as ref

def layout(n,side,idx):
    rng=Random(430+idx)
    a=rng.sample(range(n),side)
    b=rng.sample(range(n),side)
    return a,b,[i for i in range(n*n) if i//n not in a or i%n not in b]

def ambiguity(s,a,b):
    c=Counter((y,z) for x,y,z in s)
    rows=[sum(c[y,z] for z in b) for y in a]
    cols=tuple(sum(c[y,z] for y in a) for z in b)
    opts=defaultdict(list)
    for v in product(range(3),repeat=len(b)):opts[sum(v)].append(v)
    @lru_cache(None)
    def count(i,r):
        if i==len(rows):return int(not any(r))
        ans=0
        for v in opts[rows[i]]:
            left=tuple(x-y for x,y in zip(r,v))
            if min(left)>=0 and max(left)<=2*(len(rows)-i-1):
                ans+=count(i+1,tuple(sorted(left)))
        return ans
    return count(0,cols)

def controls():
    ref.root=Path('build/a7/seeds')
    for n,k,num in [(3,16,2),(4,28,14),(5,40,4898),(7,74,1)]:
        if n==7:sets=[tuple(sorted(map(tuple,load('results/n7.txt')[1])))]
        else:
            sets=ref.solve(n,k)
            assert not ref.solve(n,k+1)
        assert len(sets)==num
        known=layout(n,2,0)[2]
        groups=defaultdict(set)
        for s in sets:
            c=Counter((x,y) for x,y,z in s)
            d=Counter((x,z) for x,y,z in s)
            e=Counter(n*y+z for x,y,z in s)
            groups[tuple(sorted(c.items())),tuple(sorted(d.items())),tuple(e[i] for i in known)].add(s)
        data=''.join(job(n,next(iter(g)),known) for g in groups.values())
        start=monotonic()
        lines=iter(check_output([root/f'l{n}','partial','0','print'],input=data,text=True,timeout=120).splitlines())
        nodes=0
        for g in groups.values():
            found=[]
            for l in lines:
                tag,*v=l.split()
                if tag=='END':
                    cut,visits,leaves,hits=map(int,v)
                    assert not cut and hits==len(found)==len(g) and set(found)==g
                    nodes+=visits
                    break
                assert tag=='SET'
                found.append(tuple(sorted(tuple(map(int,p)) for p in v)))
            else:raise AssertionError
        assert next(lines,None) is None
        print('lift-control',k,len(groups),num,nodes,round(monotonic()-start,3),flush=True)

def sample(step,limit,sides):
    sets=[s for _,s in read(Path('a7/profile_masks.txt'))]
    for side in sides:
        start=monotonic()
        data=''
        jobs=[]
        for idx in [-1,*range(0,816,step)]:
            s=sets[idx] if idx>=0 else load('results/n7.txt')[1]
            a,b,known=layout(7,side,idx)
            jobs.append((idx,ambiguity(s,a,b)))
            data+=job(7,s,known)
        lines=check_output([root/'l7','partial',str(limit)],input=data,text=True,timeout=120).splitlines()
        assert len(lines)==len(jobs)
        hist=Counter()
        with (root/f'lift-{step}-{limit}-{side}').open('w') as f:
            for (idx,m),l in zip(jobs,lines):
                tag,*v=l.split()
                cut,nodes,leaves,legal=map(int,v)
                assert tag=='END' and (cut or leaves>=1) and (idx>=0 or cut or legal>=1)
                print(idx,m,*v,file=f)
                hist['nodes']+=nodes
                hist['limit' if cut else 'unique' if leaves==1 else 'many']+=1
                hist['nontrivial']+=m>1
                hist['unique_nontrivial']+=m>1 and leaves==1 and not cut
                if legal and idx>=0:print('CHECK LEGAL 75',side,idx,flush=True)
        print(side,len(jobs),dict(hist),round(monotonic()-start,3),flush=True)
def retry():
    sets=[s for _,s in read(Path('a7/profile_masks.txt'))]
    for idx in [560,640,784]:
        known=layout(7,5,idx)[2]
        start=monotonic()
        result=check_output([root/'l7','partial','30000'],input=job(7,sets[idx],known),text=True,timeout=90)
        assert result.split()[1]=='0'
        print(idx,result.strip(),round(monotonic()-start,3))
    for idx in (112,640):
        s=sets[idx]
        known=layout(7,5,idx)[2]
        start=monotonic()
        cut,n,k,sol=next(run(7,job(7,s,known),0,5000000,True))
        assert not cut and len(sol)==2 and tuple(sorted(s)) in sol
        print(idx,cut,n,k,round(monotonic()-start,3),'differences',[len(set(s)^set(t)) for t in sol])

if __name__=='__main__':
    if len(sys.argv)==1:controls()
    elif sys.argv[1]=="retry":retry()
    else:sample(*map(int,sys.argv[1:3]),list(map(int,sys.argv[3:])))
