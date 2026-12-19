"""Check shell matching on exact solutions, then exhaust the face cases."""
from itertools import combinations_with_replacement, combinations, product
import sys
from pathlib import Path
from subprocess import run
from a7.test_seeds import controls,ref
from verify import load,collinear
from a7.test_cover import patterns

root=Path('build/a7/cover')


def replay(n,sets):
    jobs=[]
    for s in sets:
        job=[n]
        for d in range(3):
            for i in range(n):
                m=sum(1<<(n*p[(d+1)%3]+p[(d+2)%3]) for p in s if p[d]==i)
                job.extend([i,m])
        jobs.append(' '.join(map(str,job)))
        job[-1]^=1
        jobs.append(' '.join(map(str,job)))
    out=run([root/f's{n}'],input='\n'.join(jobs)+'\n',text=True,capture_output=True,timeout=30,check=True)
    assert out.stdout.split()==['YES','NO']*len(sets)
    print('replay',n,len(sets),flush=True)


def cases():
    for h in combinations_with_replacement((2,3,4),3):
        if h>tuple(6-i for i in reversed(h)):
            continue
        for flip in (0,7):
            yield (*h,flip)


def check_match(case,line):
    # Verify the board masks independently and try all 2^8 fillings
    # of the cells that have no high coordinate.
    heights=[(0,6,1,5,t) for t in case[:3]]
    boards=list(map(int,line.split()[1:]))
    assert len(boards)==15
    s=set()
    for i,m in enumerate(boards):
        d,j=divmod(i,5)
        assert m.bit_count()==11 and m<1<<49
        for b in range(49):
            if m>>b&1:
                p=[heights[d][j],b//7,b%7]
                s.add(tuple(p[-d:]+p[:-d]))
    for d,hh in enumerate(heights):
        for t in hh:
            plane=[p for p in s if p[d]==t]
            assert len(plane)==11 and not any(collinear(*v) for v in combinations(plane,3))

    low=[sorted(set(range(7))-set(h)) for h in heights]
    if not 67<=len(s)<=75:
        return 0
    for d,hh in enumerate(low):
        for t in hh:
            plane=[p for p in s if p[d]==t]
            if len(plane)>10 or any(collinear(*v) for v in combinations(plane,3)):
                return 0
    count=0
    for extra in combinations(product(*low),75-len(s)):
        v=s.union(extra)
        for d,t in ((d,t) for d in range(3) for t in low[d]):
            plane=[p for p in v if p[d]==t]
            if len(plane)!=10 or any(collinear(*w) for w in combinations(plane,3)):
                break
        else:
            assert list(patterns(v))==[1,1,1]
            print('PLANE',sorted(v),flush=True)
            count+=1
    return count


if __name__=='__main__':
    controls()
    for n,k in [(3,16),(4,28),(5,40)]:
        replay(n,ref.solve(n,k))
    replay(7,[load('results/n7.txt')[1]])
    for case in cases():
        limit=int(sys.argv[1]) if len(sys.argv)>1 else 110
        print('case',*case,flush=True)
        out=run([root/'s7',*map(str,case),str(limit)],text=True,capture_output=True,check=True,timeout=180)
        if 'LIMIT' not in out.stdout:
            name='aligned.log' if case==(2,2,2,0) else 'run'+''.join(map(str,case))
            (root/name).write_text(out.stdout)
        print(out.stdout,flush=True)
        matches=[l for l in out.stdout.splitlines() if l.startswith('MATCH')]
        assert len(matches)==int(out.stdout.split('nodes ')[1].split()[13])
        print('fillings',sum(check_match(case,l) for l in matches),flush=True)
