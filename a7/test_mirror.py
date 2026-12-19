"""Search sole (2,2,4) cases by central plane sizes."""
from concurrent.futures import ThreadPoolExecutor
from itertools import combinations, combinations_with_replacement
from os import environ
from pathlib import Path
from subprocess import check_output
from a7 import test_interior
import sys

root=Path('build/a7/reverse')


def cases(low=0):
    masks=set()
    for triple in combinations([0,1,3,5,6],3):
        a=sum(1<<i for i in triple)
        b=sum(1<<(6-i) for i in triple)
        masks.add(min(a,b))
    assert masks=={11,35,41,42,67,73}
    high=sorted(m for m in masks if m&8)
    if low==0:
        return list(combinations_with_replacement(high,3))
    assert low==1
    return [(l,a,b) for l in sorted(masks-set(high))
            for a,b in combinations_with_replacement(high,2)]


def search(case):
    name='-'.join(map(str,case))
    path=root/('full'+name)
    out=check_output([root/'s7',*map(str,case),'0','100000','2','4'],text=True,timeout=60)
    path.write_text(out)
    lines=out.splitlines()
    assert len(lines)==2 and lines[1].startswith('nodes '),path
    sizes=list(map(int,lines[0].split()))
    nodes=list(map(int,lines[1].split()[1:15]))
    assert nodes[0]==sizes[0]*sizes[1] and nodes[-1]==0
    print(name,lines[1],flush=True)
    return nodes+[float(lines[1].split()[-1])]


def audit(low=0):
    sizes={}
    for line in check_output([root/'check'],text=True).splitlines():
        a,b,outer,inner=map(int,line.split())
        sizes[a,b]=[outer]*2+[inner]*3
    for c in cases(low):
        lines=(root/('full'+'-'.join(map(str,c)))).read_text().splitlines()
        assert len(lines)==2 and lines[1].startswith('nodes ')
        expected=sum((sizes[c[(d+1)%3],c[(d+2)%3]] for d in range(3)),[])
        assert list(map(int,lines[0].split()))==expected
        nodes=list(map(int,lines[1].split()[1:15]))
        assert nodes[0]==expected[0]*expected[1] and nodes[-1]==0
    print('checked',len(cases(low)),'cases')


if __name__=='__main__':
    environ['REVERSE']='1'
    low=int(sys.argv[2]) if len(sys.argv)>2 else 0
    if low:
        root=Path('build/a7/mixed')
    if len(sys.argv)==1:
        test_interior.root=root
        test_interior.validate()
    elif sys.argv[1]=='audit':
        audit(low)
    else:
        jobs=cases(low)
        assert len(jobs)==20
        with ThreadPoolExecutor(max_workers=int(sys.argv[1])) as pool:
            print('totals',*map(sum,zip(*pool.map(search,jobs))))
