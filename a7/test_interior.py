"""Replay controls and search sole placements with two reversal pairs."""
from itertools import combinations_with_replacement
from os import environ
from pathlib import Path
from subprocess import check_output
import sys
from a7 import test_shell as shell
from verify import load, collinear
from itertools import combinations

root=Path('build/a7/interior')


def validate():
    shell.controls()
    shell.root=root
    for n,k in [(3,16),(4,28),(5,40)]:
        shell.replay(n,shell.ref.solve(n,k))
    shell.replay(7,[load('results/n7.txt')[1]])


def cases(u,v):
    rest=sorted(set(range(7))-{u,6-u,v,6-v})
    assert len(rest)==3 and 3 in rest
    for h in combinations_with_replacement(rest,3):
        if h<=tuple(6-i for i in reversed(h)):
            for f in (0,7):
                yield (*h,f)


def search(u,v,case,limit):
    out=check_output([root/'s7',*map(str,(*case,limit,u,v))],text=True,timeout=120)
    name=f'{u}{v}-'+''.join(map(str,case))+f'-{limit}'
    (root/name).write_text(out)
    lines=out.splitlines()
    fields=lines[-1].split()
    assert fields[0]=='nodes'
    sizes=list(map(int,lines[0].split()))
    assert int(fields[1])==min(limit,sizes[0])*sizes[1]
    assert ('LIMIT' in lines)==(limit<sizes[0])
    matches=[l for l in lines if l.startswith('MATCH')]
    assert len(matches)==int(fields[14])
    print(name,'LIMIT' if 'LIMIT' in lines else 'DONE',sizes[0],lines[-1],flush=True)
    for line in matches:
        boards=list(map(int,line.split()[1:]))
        assert len(boards)==15
        points=set()
        for i,m in enumerate(boards):
            d,j=divmod(i,5)
            height=(u,6-u,v,6-v,case[d])[j]
            assert m.bit_count()==11 and m<1<<49
            for b in range(49):
                if m>>b&1:
                    p=[height,b//7,b%7]
                    points.add(tuple(p[-d:]+p[:-d]))
        for d in range(3):
            for t in (u,6-u,v,6-v,case[d]):
                assert sum(p[d]==t for p in points)==11
        assert any(collinear(*triple) for triple in combinations(points,3)),name


if __name__=='__main__':
    environ['SECANTS']='1'
    if len(sys.argv)==1:
        validate()
    else:
        u,v,limit=map(int,sys.argv[1:])
        for case in cases(u,v):
            search(u,v,case,limit)
