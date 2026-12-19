"""Coordinate relabeling controls and the saved incidence patterns."""
import os
from collections import Counter
from itertools import permutations, product
from pathlib import Path
from random import Random
from statistics import median
from subprocess import run
from a7 import test_budget as ref
from a7.profile_check import read
from verify import check, load

root=Path('build/a7/relabel')


def transform(s,orders,idx):
    return tuple(sorted(tuple(orders[idx[d]][p[d]] for d in range(3)) for p in s))


def relabel(n,sets,tag):
    orders=[p for p in permutations(range(n)) if p[0]<p[-1]]
    data=[str(n)]+[' '.join(map(str,[len(s)]+[x for p in s for x in p])) for s in sets]
    r=run([root/'check'],input='\n'.join(data)+'\n',text=True,capture_output=True,check=True,timeout=180)
    (root/tag).write_text(r.stdout)
    print(r.stderr.strip(),flush=True)
    lines=iter(r.stdout.splitlines())
    pairs=[]
    triangles=[]
    results=[]
    for s in sets:
        label,*stats=next(lines).split()
        assert label=='PAIR' and len(stats)==3*n+2
        nums=list(map(int,stats))
        pairs.extend(tuple(nums[d*n:d*n+n]) for d in range(3))
        triangles.append(nums[-2])
        hits=set()
        for _ in range(nums[-1]):
            label,*p=next(lines).split()
            assert label=='HIT'
            idx=tuple(map(int,p))
            t=transform(s,orders,idx)
            assert check(n,t)==len(s)
            hits.add(idx)
        assert len(hits)==nums[-1]
        if n<=4:
            brute=set()
            for idx in product(range(len(orders)),repeat=3):
                try:
                    check(n,transform(s,orders,idx))
                except ValueError:
                    continue
                brute.add(idx)
            assert hits==brute
        results.append([transform(s,orders,idx) for idx in hits])
    assert next(lines,None) is None
    print(tag,'triangles',sorted(Counter(triangles).items()),'valid',sum(map(len,results)))
    if n==7:
        assert min(t[-1] for t in pairs)>=1
        print('plane prefix: min median max and count unique')
        for i,v in enumerate(zip(*pairs),1):
            print(i,min(v),median(v),max(v),v.count(1))
    return results


def controls():
    os.environ.update(TIES='3',PRUNE='1')
    ref.root=Path('build/a7/ties3')
    rng=Random(42)
    for n,k,num in [(3,16,2),(4,28,14),(5,40,4898)]:
        assert not ref.solve(n,k+1)
        full=ref.solve(n,k)
        assert len(full)==num
        if n==5:
            assert not ref.search(41,2)
            assert full==set().union(*(ref.orbit(s) for s in ref.search(40,2)))
        seen=set()
        scrambled=[]
        for s in sorted(full):
            if s in seen:
                continue
            seen.update(tuple(sorted(t)) for t in ref.images(n,s))
            scramble=[rng.sample(range(n),n) for d in range(3)]
            scrambled.append(transform(s,scramble,range(3)))
        valid=relabel(n,scrambled,f'n{n}')
        assert all(valid)
        recovered={tuple(sorted(t)) for group in valid for s in group for t in ref.images(n,s)}
        assert recovered==full
        print('recovered',n,len(recovered),flush=True)


if __name__=='__main__':
    controls()
    n,s=load('results/n7.txt')
    assert check(n,s)==74
    hits,=relabel(n,[s],'witness')
    assert tuple(sorted(s)) in hits
    out=relabel(7,[p for _,p in read(Path('a7/profile_masks.txt'))],'profiles')
    for group in out:
        for t in group:
            print('75',t)
    print('complete',flush=True)
