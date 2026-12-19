from collections import Counter
from itertools import combinations
from pathlib import Path
from time import monotonic
from verify import load,check
from a7.profile_check import read
from a7.orbit48 import G,I,H,IDENTITY,apply,average,bound,orbits
from a7 import test_budget as ref
from a7.orbit_sum import evaluate
from model import grid_lines

def report(n,k,sets,title):
    start=monotonic()
    floor=average(n,k)
    floor2=max(bound(n,k),evaluate(n,k))
    parts=list(orbits(n,G))
    stats=Counter()
    for s in sets:
        p=set(s)
        assert len(p)==k
        ov={g:sum(apply(g,t,n) in p for t in p) for g in G}
        assert sum(ov.values())==sum(48*len(p.intersection(part))**2//len(part) for part in parts)
        del ov[IDENTITY]
        a=max(ov.values())
        b=max(ov[g] for g in I)
        assert a>=floor and b>=floor2
        if n==7:assert sum(ov[g] for g in I)>=5*k-161
        stats[a,b]+=1
    print(title,len(sets),'minima',min(x for x,y in stats),min(y for x,y in stats),
          'asym',sum(v for (x,y),v in stats.items() if x<k),'seconds',round(monotonic()-start,3),flush=True)
    print('distribution',sorted(stats.items()),flush=True)

if __name__=='__main__':
    for l in Path('a7/overlap_examples.txt').read_text().splitlines():
        if l.startswith('#'):continue
        a,b,c,*cells=l.split()
        p={tuple(map(int,t)) for t in cells}
        assert len(p)==75 and all(len(t)==3 and max(t)<=6 for t in p)
        images=[{apply(g,t,7) for t in p} for g in G]
        assert len(set(map(frozenset,images)))==48
        assert max(len(x&y) for x,y in combinations(images,2))==(int(c) if a=='47' else (26 if b=='0' else 27))
        if a=='19':assert max(len(p&{apply(g,t,7) for t in p}) for g in I)==int(c)
        if b=='1':assert max(Counter((t[i],t[(i+1)%3]) for t in p).most_common(1)[0][1] for i in range(3))<=2
        assert any(len(p.intersection(l))>2 for l in grid_lines(7))
    ref.root=Path('build/a7/seeds')
    for n,k,c in [(3,16,2),(4,28,14),(5,40,4898)]:
        sets=ref.solve(n,k)
        assert len(sets)==c and not ref.solve(n,k+1)
        report(n,k,sets,'side'+str(n))
    _,w=load('results/n7.txt')
    assert check(7,w)==74
    report(7,74,[w],'saved')
    report(7,75,[p for _,p in read(Path('a7/profile_masks.txt'))],'plane-only')
