"""Controls and two examples for free_views.cpp."""
from a7.test_views import root, check_output, search, orbit, chain, monotonic, load, Path, read, check


def solve(n, jobs, k, sel, limit=0):
    data = ''.join(f'{len(s)} {k} {sel} {limit} ' +
                   ' '.join(str(n*n*x+n*y+z) for x,y,z in s)+'\n' for s in jobs)
    start = monotonic()
    log = check_output([root/f'f{n}'],input=data,text=True,timeout=150)
    hits, stats = [], []
    for line in log.splitlines():
        tag,*values = line.split()
        if tag=='SET':
            s=tuple(sorted(tuple(map(int,v)) for v in values))
            assert check(n,s)==len(s)
            hits.append(s)
        else:
            assert tag=='END'
            stats.append(tuple(map(int,values)))
    assert len(stats)==len(jobs)
    print(n, sel, len(jobs),list(map(sum,zip(*stats))),round(monotonic()-start,3),flush=True)
    return hits,stats


def control(n, known, k, sel):
    groups = {}
    for s in known:
        key = tuple(sorted((x,d,p[d]) for p in s for x in [p[0]] if sel>>x&1 for d in (1,2)))
        groups[key]=s
    hits,stats=solve(n,list(groups.values()),k,sel)
    assert not any(t[0] for t in stats) and sorted(hits)==sorted(known)


if __name__=='__main__':
    out=check_output(['build/a7/slices','3','2','16','2','print'],text=True)
    three={tuple(sorted(tuple(map(int,p)) for p in line.split()[1:]))
           for line in out.splitlines() if line.startswith('SET ')}
    five=set(chain.from_iterable(orbit(s) for s in search(40,2)))
    assert len(three)==2 and len(five)==4898
    control(3,three,6,5)
    control(5,five,10,14)
    control(7,{tuple(sorted(load('results/n7.txt')[1]))},13,109)
    jobs=[s for i,(_,s) in enumerate(read(Path('a7/profile_masks.txt'))) if i in (480,496)]
    hits,stats=solve(7,jobs,11,14)
    assert not hits and not any(t[0] for t in stats)
