"""Verify the lower-bound witnesses, optimize two costs and check coverage."""
from collections import Counter
from itertools import combinations
from pathlib import Path
from subprocess import check_output
from time import monotonic
from a7.profile_check import read
from a7.test_anchor import boards, controls
from verify import check,load

root=Path('build/a7/cover')
pairs=[(j,k) for j,k in combinations(range(7),2) if j+k<=6]
locations=[(i,j,k) for i in range(4) for j,k in pairs]
full=(1<<len(locations))-1


def placements(lines):
    # Independent of the ternary coding used by cover.cpp.
    out=0
    for table in (lines,list(zip(*lines))):
        sums=list(map(sum,table))
        for i,row in enumerate(table):
            if sums[i]!=11:
                continue
            for j,k in combinations(range(7),2):
                if row[j]+row[k]>2:
                    continue
                if any(sum(r[h] for r in table)!=11 for h in (j,k)):
                    continue
                p=min((j,k),(6-k,6-j))
                out|=1<<locations.index((min(i,6-i),*p))
    return out


def verify_witness(a,code):
    # Complete the 5x5 deficit matrix to a 7x7 line-count matrix.
    # Split each odd remainder alternately so both low sums are 4.
    hi=sorted(set(range(7))-set(pairs[a]))
    d=[[0]*7 for _ in range(7)]
    for i,v in zip(hi,code):
        for j in hi:
            d[i][j]=v%3
            v//=3
        assert not v
    assert sum(map(sum,d))==7
    for transpose in (False,True):
        side=0
        for i in hi:
            missing=3-sum(d[j][i] if transpose else d[i][j] for j in hi)
            assert 0<=missing<=3
            for k,j in enumerate(pairs[a]):
                val=missing//2+(missing%2 and k==side)
                if transpose:
                    d[j][i]=val
                else:
                    d[i][j]=val
            side^=missing%2
    lines=[[2-v for v in r] for r in d]
    assert all(0<=v<=2 for r in lines for v in r)
    for m in (lines,zip(*lines)):
        assert list(map(sum,m))==[11 if i in hi else 10 for i in range(7)]
    return placements(lines)


def weights(n,k):
    out=check_output([root/f'c{n}',str(k)],text=True,timeout=15)
    (root/f'weights{n}').write_text(out)
    data={}
    for line in out.splitlines():
        i,j,h,w=map(int,line.split())
        data[i,j,h]=w
    if n<7:
        rows=[tuple(tuple(z for x,z in board if x==i) for i in range(n)) for board in boards(n,k)]
        for (i,j,h),w in data.items():
            counts=Counter(r[i] for r in rows)
            assert w==sum(counts[r[j]]*counts[r[h]] for r in rows if len(r[j])+len(r[h])<=2)
    else:
        assert list(data)==locations
    return list(data.values())


def optimize(costs):
    out=check_output([root/'cover'],text=True,timeout=15)
    (root/'masks').write_text(out)
    clauses=set()
    for line in out.splitlines():
        m,a,*code=map(int,line.split())
        assert len(code)==5 and m==verify_witness(a,code)
        clauses.add(m)
    # Keep precisely those omission sets not containing any complete
    # witness mask. Test a mask when its highest bit first becomes available.
    allowed=[0]
    for b in range(48):
        bit=1<<b
        req=[s^bit for s in clauses if s.bit_length()==b+1]
        allowed.extend([m|bit for m in allowed if not any(m&s==s for s in req)])
    print('witnesses by size',sorted(Counter(m.bit_count() for m in clauses).items()))
    print('omissions',len(allowed),sorted(Counter(m.bit_count() for m in allowed).items()))
    def saving(m):
        return sum(w for i,w in enumerate(costs) if m>>i&1)
    for mode,score in [('size',lambda m:(m.bit_count(),saving(m))),('cost',saving)]:
        drop=max(allowed,key=score)
        keep=full^drop
        # This independent upper-bound pass considers every pair of
        # height profiles, also with different low heights.
        check_output([root/'cover',hex(keep)],timeout=15)
        print(mode,hex(keep),keep.bit_count(),'cost',saving(keep),'of',sum(costs),
              'fraction saved',round(saving(drop)/sum(costs),6))
        print('skip',[p for i,p in enumerate(locations) if drop>>i&1])
        yield keep


def patterns(s):
    for a,b in combinations(range(3),2):
        counts=Counter((p[a],p[b]) for p in s)
        yield placements([[counts[i,j] for j in range(7)] for i in range(7)])


if __name__=='__main__':
    controls()
    start=monotonic()
    for n,k in [(3,4),(4,6),(5,8)]:
        weights(n,k)
    costs=weights(7,11)
    covers=list(optimize(costs))
    # A missing placement in the reduced cover must be the sole hit.
    # Excluding that pattern on all axes additionally requires shell.cpp.
    sole=1<<locations.index((2,2,4))
    reduced=covers[1]^sole
    assert reduced==0xab57ff7ff7ff
    exceptions=check_output([root/'cover',hex(reduced),hex(sole)],text=True,timeout=15)
    assert exceptions.split()==['exception',hex(sole),'126']
    print('reduced cost',sum(w for i,w in enumerate(costs) if reduced>>i&1))
    samples=[m for _,s in read(Path('a7/profile_masks.txt')) for m in patterns(s)]
    assert len(samples)==816*3
    for keep in covers:
        hits=[(m&keep).bit_count() for m in samples]
        assert min(hits)>0
        print('sample axis pairs',len(hits),'distinct placements range',min(hits),max(hits))
    n,w=load('results/n7.txt')
    assert check(n,w)==74
    print('elapsed after controls',monotonic()-start)
