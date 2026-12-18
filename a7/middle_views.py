"""Try every pair of size-11 margins for plane 2 of witness 623."""
from a7.loose_views import product, realize, solve, monotonic, read, Path, ThreadPoolExecutor


def all_middle(s):
    counts=[v for v in product(range(3),repeat=7) if sum(v)==11]
    assert len(counts)==77
    fixed=[p for p in s if p[0]!=2]
    assert len(fixed)==64
    jobs=[fixed+realize(row,col) for row in counts for col in counts]
    start=monotonic()
    with ThreadPoolExecutor(8) as pool:
        results=list(pool.map(lambda i:solve(7,jobs[i::8],11,14),range(8)))
    stats=[]
    for hits,part in results:
        assert not hits and not any(t[0] for t in part)
        stats.extend(part)
    print('TOTAL',list(map(sum,zip(*stats))),monotonic()-start,flush=True)

if __name__=='__main__':
    _,s=list(read(Path('a7/profile_masks.txt')))[623]
    for h in (1,3):
        print(h,[''.join(str(sum(p[0]==h and p[d]==j for p in s)) for j in range(7)) for d in (1,2)],flush=True)
    all_middle(s)
