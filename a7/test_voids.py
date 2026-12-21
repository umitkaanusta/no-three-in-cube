"""Check central-triple search using exact outer boards as inputs."""
from a7.test_views import search, orbit, check_output, chain, monotonic, load, Path


def compare(n,known,k):
    groups={}
    for s in known:
        key=(tuple(p for p in s if abs(p[0]-n//2)==1),sum(p[0]==n//2 for p in s))
        groups[key]=s
    data=''.join(f'{len(s)} {k} '+' '.join(str(n*n*x+n*y+z) for x,y,z in s)+'\n'
                 for s in groups.values())
    start=monotonic()
    log=check_output([Path('build/a7/voids')/f'v{n}','control'],input=data,text=True,timeout=180)
    answers=[]
    stats=[]
    for line in log.splitlines():
        tag,*vals=line.split()
        if tag=='SET':
            answers.append(tuple(sorted(tuple(map(int,v)) for v in vals)))
        else:
            assert tag=='END'
            stats.append(list(map(int,vals)))
    assert len(stats)==len(groups) and sorted(answers)==sorted(known)
    print(n,len(groups),list(map(sum,zip(*stats))),monotonic()-start,flush=True)


if __name__=='__main__':
    out=check_output(['build/a7/slices','3','2','16','2','print'],text=True)
    three={tuple(sorted(tuple(map(int,p)) for p in line.split()[1:]))
           for line in out.splitlines() if line.startswith('SET ')}
    five=set(chain.from_iterable(orbit(s) for s in search(40,2)))
    assert len(three)==2 and len(five)==4898
    compare(3,three,6)
    compare(5,five,10)
    compare(7,{tuple(sorted(load('results/n7.txt')[1]))},13)
