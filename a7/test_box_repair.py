"""Independent checks for local trades in the axis/box relaxation."""
from itertools import combinations
from pathlib import Path
from subprocess import check_output
from a7.test_box_shift import stats, unpack, root
from verify import load

def run(name, pts, *args):
    return check_output([root/name,*map(str,args)],input=' '.join(map(str,pts)),text=True)

def check(pts,k):
    repair=run('repair',pts,k,30000000)
    assert 'done' in repair
    for line in repair.splitlines():
        if line.startswith('witness'):
            assert stats(unpack(line[8:],len(pts)))[:2]==(0,0)
            assert len(set(map(int,line.split()[1:]))-set(pts))==k
    return int(repair.split('solutions ')[1].split()[0])

def trade(pts,k):
    output=run('trade',pts,k)
    for line in output.splitlines():
        if line.startswith('best'):
            _,score,s=line.split(maxsplit=2)
            assert stats(unpack(s,len(pts)))[:2]==(0,int(score))
    return int(output.splitlines()[-1].split()[3])

if __name__=='__main__':
    example=Path('a7/box_ten_example.txt').read_text()
    pts=list(map(int,example.split()))
    xyz=unpack(example,75)
    masks=[[sum(1<<i for i,p in enumerate(xyz) if p[d] in t)
            for t in combinations(range(7),3)] for d in range(3)]
    bad=[a&b&c for a in masks[0] for b in masks[1] for c in masks[2]
         if (a&b&c).bit_count()>9]
    assert len(bad)==15
    cover={sum((v>>i&1)<<j for j,v in enumerate(bad)) for i in range(75)}
    reached={0}
    for expect in (4,8,12,14,15):
        reached={x|y for x in reached for y in cover}
        assert max(map(int.bit_count,reached))==expect
    for k in range(1,8):
        assert check(pts,k)==0
    assert trade(pts,3)==15
    # Perturb a known feasible core. Restoring it gives a positive control.
    row=list(map(int,(root/'o10').read_text().splitlines()[0].split()))
    core=[49*x+7*((x+i//7)%7)+(x+i%7)%7 for i in row for x in range(7)]
    for p in sorted(set(range(343))-set(core)):
        trial=core[1:]+[p]
        a,b,_=stats(unpack(' '.join(map(str,trial)),70))
        if not a and b:
            assert trade(trial,1)==0 and check(trial,1)>0
            print('restored',core[0],p,b)
            break
    else:
        raise AssertionError
    saved=[49*x+7*y+z for x,y,z in load('results/n7.txt')[1]]
    print('saved 74 one-swap minimum',trade(saved,1))
    assert check(saved,1)==0
