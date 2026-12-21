"""Compare unrestricted positive-seed completions with known exact lists."""
from pathlib import Path
from random import Random
from subprocess import run
from os import environ
from a7 import test_budget as ref
from a7.rigid import Oracle, orders, transform, root as relabel_root
from verify import check,load

root=Path('build/a7/seeds')


def search(n,jobs,tag):
    def encode(p):
        return n*n*p[0]+n*p[1]+p[2]
    data=''.join(' '.join(map(str,[k,100000,len(s),*sorted(map(encode,s))]))+'\n' for k,s in jobs)
    out=run([root/f'b{n}'],input=data,text=True,capture_output=True,check=True,timeout=120)
    (root/tag).write_text(out.stdout)
    if tag=='drop1' and 'LIMIT' in out.stdout:
        from a7.retry_seeds import finish
        assert all(target==75 and len(points)==31 for target,points in jobs)
        finish([points for target,points in jobs])
        # finish requires zero hits and a completed run for every job.
        return [set() for _ in jobs]
    lines=iter(out.stdout.splitlines())
    results=[]
    total=0
    seconds=0
    for k,s in jobs:
        hits=set()
        for line in lines:
            if not line.startswith('SET '):
                break
            t=tuple(sorted((i//(n*n),i//n%n,i%n) for i in map(int,line.split()[1:])))
            assert check(n,t)==k and set(s)<=set(t)
            hits.add(t)
        status,goal,size,nodes,count,secs=line.split()
        assert status=='DONE' and (int(goal),int(size),int(count))==(k,len(s),len(hits))
        total+=int(nodes)
        seconds+=float(secs)
        results.append(hits)
    assert next(lines,None) is None
    print(tag,len(jobs),'nodes',total,'hits',sum(map(len,results)),'seconds',round(seconds,5),flush=True)
    return results


def controls():
    ref.root=root
    environ.update(TIES='3',PRUNE='1')
    rng=Random(2026)
    for n,k,num in [(3,16,2),(4,28,14),(5,40,4898)]:
        full=ref.solve(n,k)
        assert len(full)==num and not ref.solve(n,k+1)
        if n==5:
            assert not ref.search(41,2)
            assert full==set().union(*(ref.orbit(s) for s in ref.search(40,2)))
        seen=set()
        jobs=[]
        if n==3:jobs.extend([(k,()),(k+1,())])
        for t in sorted(full):
            if t in seen:
                continue
            seen.update(tuple(sorted(v)) for v in ref.images(n,t))
            s=rng.sample(t,k//2)
            jobs.extend([(k,s),(k+1,s)])
        reference={t:set(t) for t in full}
        for (g,s),hits in zip(jobs,search(n,jobs,f'control{n}')):
            required=set(s)
            assert hits=={t for t,p in reference.items() if g==k and required<=p}
    ref.witness()


def pilot():
    n,points=load('results/n7.txt')
    witness=tuple(sorted(points))
    oracle=Oracle()
    seed=[tuple(map(int,l.split()[:3])) for l in (relabel_root/'certificate').read_text().splitlines()]
    assert set(seed)<=set(points) and oracle.labels(seed)==[(0,0,0)]
    assert search(7,[(75,seed),(74,seed)],'seed34')==[set(),{witness}]
    for y,z in [(0,5),(1,6)]:
        s=[p for p in points if p[0]==3 or p[1]==y or p[2]==z]
        labels=oracle.labels(s)
        assert len(labels)==8
        for g in (75,74):
            jobs=[(g,transform(s,orders,idx)) for idx in labels]
            result=search(7,jobs,f'cross{y}-{g}')
            if g==75:
                assert not any(result)
            else:
                assert result==[{witness}]+[set()]*(len(labels)-1)
    cross={p for p in points if p[0]==3 or p[1]==0 or p[2]==5}
    jobs=[]
    for p in sorted(cross):
        t=cross-{p}
        jobs.extend((75,transform(t,orders,idx)) for idx in oracle.labels(t))
    print('one deletion',len(jobs),'jobs',flush=True)
    assert not any(search(7,jobs,'drop1'))
    oracle.close()


if __name__=='__main__':
    controls()
    pilot()
