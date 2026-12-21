from a7.test_free_views import check_output,root,orbit,search,chain,monotonic,load,Path,read

def data(n,sets):
    return ''.join(str(len(s))+' '+' '.join(str(n*n*x+n*y+z) for x,y,z in s)+'\n' for s in sets)

def small(n,known):
    l=0 if n==3 else 1
    groups={}
    for s in known:
        key=(sum(p[0]==l+1 for p in s),tuple(sorted((p[0],d,p[d]) for p in s if p[0] in (l,l+2) for d in (1,2))))
        groups[key]=s
    start=monotonic()
    log=check_output([root/f'b{n}','1','1',str(2*n)],input=data(n,groups.values()),text=True,timeout=600)
    answers=[]
    stats=[]
    for line in log.splitlines():
        tag,*values=line.split()
        if tag=='SET':
            answers.append(tuple(sorted(tuple(map(int,p)) for p in values)))
        else:
            assert tag=='DONE'
            stats.append(list(map(int,values[2:5])))
    assert len(stats)==len(groups) and sorted(answers)==sorted(known)
    print(n,len(groups),list(map(sum,zip(*stats))),monotonic()-start,flush=True)

if __name__=='__main__':
    out=check_output(['build/a7/slices','3','2','16','2','print'],text=True)
    three={tuple(sorted(tuple(map(int,p)) for p in line.split()[1:]))
           for line in out.splitlines() if line.startswith('SET ')}
    five=set(chain.from_iterable(orbit(s) for s in search(40,2)))
    assert len(three)==2 and len(five)==4898
    small(3,three)
    small(5,five)
