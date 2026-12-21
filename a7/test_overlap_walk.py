from a7.orbit48 import G,I,apply,IDENTITY,product,Counter
from model import grid_lines
from subprocess import check_output
from pathlib import Path
from time import monotonic

def search():
    pts=list(product(range(7),repeat=3))
    for gs,caps in [([g for g in G if g!=IDENTITY],(16,17,18,19,20)),(I,(11,12,13,14,15,16))]:
        data=str(len(gs))+'\n'+'\n'.join(' '.join(str(pts.index(apply(g,p,7))) for p in pts) for g in gs)
        for mode in (0,1):
            for cap in caps:
                start=monotonic()
                seed=8 if len(gs)==19 and mode==0 and cap==12 else 89
                r=check_output([Path('build/a7/orbit48/walk'),str(cap),str(mode),str(seed)],input=data,text=True,timeout=10).split()
                print(len(gs),mode,cap,r[:2],round(monotonic()-start,3),flush=True)
                if r[0]=='miss':continue
                p={pts[int(i)] for i in r[1:]}
                assert len(p)==75
                ov={g:len(p&{apply(g,x,7) for x in p}) for g in G if g!=IDENTITY}
                assert max(ov[g] for g in gs)<=cap
                full=max(max(Counter((x[d],x[(d+1)%3]) for x in p).values()) for d in range(3))
                assert not mode or full<=2
                print('checked',max(ov.values()),max(ov[g] for g in I),full,'broken lines',sum(len(p.intersection(l))>2 for l in grid_lines(7)))
                print(' '.join(''.join(map(str,v)) for v in sorted(p)))
                break
if __name__=='__main__':search()
