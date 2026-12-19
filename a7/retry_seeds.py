"""Check the deletion run and retry only unfinished cases in the original order."""
from subprocess import run
from a7.test_seeds import root, load, Oracle, orders, transform

def finish(jobs):
    records=(root/'drop1').read_text().splitlines()
    assert len(records)==len(jobs)==3076
    retry=[]
    for i,line in enumerate(records):
        status,g,k,n,h,s=line.split()
        assert (g,k,h)==('75','31','0') and status in ('DONE','LIMIT')
        if status=='LIMIT':
            print('retry',i+1,flush=True)
            retry.append('75 2000000 31 '+' '.join(str(49*x+7*y+z) for x,y,z in jobs[i]))
    if retry:
        data='\n'.join(retry)+'\n'
        out=run([root/'b7'],input=data,text=True,capture_output=True,timeout=180,check=True)
        print(out.stdout)
        (root/'retry').write_text(out.stdout)
        assert len(out.stdout.splitlines())==len(retry)
        for line in out.stdout.splitlines():
            status,g,k,n,h,s=line.split()
            assert (status,g,k,h)==('DONE','75','31','0')
    print('all complete')


if __name__=='__main__':
    _,points=load('results/n7.txt')
    cross={p for p in points if p[0]==3 or p[1]==0 or p[2]==5}
    oracle=Oracle()
    jobs=[]
    for p in sorted(cross):
        t=cross-{p}
        jobs.extend(transform(t,orders,idx) for idx in oracle.labels(t))
    oracle.close()
    finish(jobs)
