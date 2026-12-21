"""Independent direct checks on the fixed side-seven relaxation."""
from collections import Counter
from itertools import combinations
from pathlib import Path
from subprocess import check_output
from a7.profile_check import read
from verify import load, collinear

root = Path('build/a7/boxes')

def stats(points):
    assert len(points) == len(set(points))
    assert all(0 <= c < 7 for p in points for c in p)
    axes = sum(max(0, n-2) for i,j in combinations(range(3),2)
               for n in Counter((p[i],p[j]) for p in points).values())
    masks = [[sum(1<<i for i,p in enumerate(points) if p[d] in t)
              for t in combinations(range(7),3)] for d in range(3)]
    boxes = Counter((a&b&c).bit_count() for a in masks[0] for b in masks[1] for c in masks[2])
    return axes, sum(max(0,n-9)*v for n,v in boxes.items()), max(boxes)

def unpack(line,n):
    pts = [(i//49,i//7%7,i%7) for i in map(int,line.split())]
    assert len(pts)==n
    return pts

if __name__ == '__main__':
    example=unpack(Path('a7/box_ten_example.txt').read_text(),75)
    assert stats(example)==(0,15,10)
    assert sum(collinear(*t) for t in combinations(example,3))==114
    s=next(iter(read(Path('a7/profile_masks.txt'))))[1]
    (root/'start').write_text(''.join('%d %d %d\n'%tuple(p) for p in s))
    a,b,m=stats(list(map(tuple,load('results/n7.txt')[1])))
    print('saved 74',a,b,m)
    assert a==0 and m>=12
    small,large=(set((root/name).read_text().splitlines()) for name in ('o9','o10'))
    assert (len(small),len(large))==(144436,2256)
    for line in large:
        w=line.split()
        for i in range(2,10):
            assert ' '.join(w[:i]+w[i+1:])+' ' in small
    prefix=' '.join(min(large).split()[:9])
    out=check_output([root/'extend','9','70'],input=prefix,text=True)
    assert stats(unpack(out,70))==(0,0,9)
    for name in ('w1','c1'):
        if not (root/name).exists():continue
        _,_,cost,line=(root/name).read_text().splitlines()[-1].split(maxsplit=3)
        a,b,m=stats(unpack(line,75))
        print(name,a,b,m)
        assert 10*a+b==int(cost)
