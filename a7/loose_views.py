"""Drop either vector of middle-plane counts by trying every legal sum vector."""
from itertools import product
from concurrent.futures import ThreadPoolExecutor
from a7.test_free_views import solve, monotonic, read, Path

def realize(row,col):
    # Bipartite Havel-Hakimi. Only counts are consumed by the solver.
    left=list(col)
    cells=[]
    for y in sorted(range(7),key=lambda i:-row[i]):
        for z in sorted(range(7),key=lambda j:-left[j])[:row[y]]:
            assert left[z]>0
            cells.append((2,y,z))
            left[z]-=1
    assert not any(left)
    return cells

def variants(s,axis):
    fixed=tuple(sum(p[0]==2 and p[axis]==j for p in s) for j in range(7))
    for v in product(range(3),repeat=7):
        if sum(v)==11:
            row,col=(fixed,v) if axis==1 else (v,fixed)
            yield [p for p in s if p[0]!=2]+realize(row,col)

def batch(jobs):
    assert len(jobs)==77
    start=monotonic()
    with ThreadPoolExecutor(8) as pool:
        results=list(pool.map(lambda i:solve(7,jobs[i::8],11,14),range(8)))
    stats=[]
    for hits,part in results:
        assert not hits and not any(t[0] for t in part)
        stats.extend(part)
    print('TOTAL',list(map(sum,zip(*stats))),monotonic()-start,flush=True)

if __name__=='__main__':
    for i,(_,s) in enumerate(read(Path('a7/profile_masks.txt'))):
        if i in (480,496):
            for axis in (1,2):
                print('case',i,axis,flush=True)
                batch(list(variants(s,axis)))
