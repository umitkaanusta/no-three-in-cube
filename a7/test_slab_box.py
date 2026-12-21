"""Independent check of the dense-box lemma and a census of its embeddings."""
from collections import Counter
from itertools import combinations,combinations_with_replacement,permutations,product
from pathlib import Path
from time import monotonic
from subprocess import check_output
from functools import lru_cache
from verify import load,collinear
from a7.profile_check import read

root=Path('build/a7/boxes')
triples=list(combinations(range(7),3))
fano=((0,1,4),(0,2,5),(0,3,6),(1,2,3),(1,5,6),(2,4,6),(3,4,5))

def certify():
    assert sorted(pair for t in fano for pair in combinations(t,2))==list(combinations(range(7),2))
    assert max(sum(r) for r in combinations_with_replacement(range(7),7) if sum(r[-3:])<=8)==16
    for total,bound in [(34,-1),(33,0),(32,2),(31,3)]:
        lines=check_output([root/'slab',str(total)],text=True).splitlines()
        stats={tuple(map(int,s)):int(b) for s,_,a,_,b in (l.split() for l in lines[:-1])}
        assert set(stats)=={v[::-1] for v in combinations_with_replacement(range(7),7)
                            if sum(v)==total and sum(v[-3:])<=16}
        assert max(stats.values())==bound
        print(total,lines[-1],bound)
    # Each plane level occurs three times and each pair once.
    # If all totals <=33 their deficits sum to six. Incident deficits
    # at any vertex sum to 24 minus twice the corresponding plane size.
    best=0
    for seq in combinations_with_replacement(range(7),7):
        if sum(seq)!=6:continue
        for a in set(permutations(seq)):
            if any(sum(v for t,v in zip(fano,a) if i in t)%2 for i in range(7)):continue
            best=max(best,sum((0,2,3)[v] if v<3 else (33-v)//2 for v in a))
    print('overlap upper',best)
    assert best<26

def examples():
    sets=[load('results/n7.txt')[1]]+[s for _,s in read(Path('a7/profile_masks.txt'))]
    stats=[]
    for s in sets:
        masks=[[sum(1<<i for i,p in enumerate(s) if p[d] in t) for t in triples] for d in range(3)]
        def best(d):
            return max((m&b&c).bit_count() for t,m in zip(triples,masks[d])
                       if t in fano and m.bit_count()>=31
                       for b in masks[(d+1)%3] for c in masks[(d+2)%3])
        stats.append(tuple(map(best,range(3))))
    print('74',stats[0],'75 plane-only minimum per set',Counter(map(min,stats[1:])))
    assert min(map(min,stats[1:]))>=9

if __name__=='__main__':
    start=monotonic()
    certify()
    examples()
    print('seconds',monotonic()-start)
