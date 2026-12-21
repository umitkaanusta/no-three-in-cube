"""Count plane-legal rectangle switches preserving two projections."""
from itertools import combinations
from collections import Counter
from pathlib import Path
from time import monotonic
from model import grid_lines
from verify import load
from a7.profile_check import read

def switches(sets):
    def bit(p):
        return 1<<(49*p[0]+7*p[1]+p[2])
    through={1<<i:[] for i in range(343)}
    for line in grid_lines(7):
        if all(x!=y for x,y in zip(*line[:2])):continue
        mask=sum(map(bit,line))
        for p in line:through[bit(p)].append(mask)
    def ok(cell,s):
        return all((s&m).bit_count()<2 for m in through[cell])
    for pts in sets:
        s=sum(map(bit,pts))
        counts=[]
        for d in range(3):
            count=0
            for h in range(7):
                for p,q in combinations((p for p in pts if p[d]==h),2):
                    k=(d+1)%3
                    if p[k]==q[k] or p[(d+2)%3]==q[(d+2)%3]:continue
                    a,b=list(p),list(q)
                    a[k],b[k]=b[k],a[k]
                    u,v=bit(a),bit(b)
                    if s&(u|v):continue
                    t=s^bit(p)^bit(q)
                    if ok(u,t) and ok(v,t|u):count+=1
            counts.append(count)
        yield tuple(counts)

if __name__=='__main__':
    start=monotonic()
    pts=[s for _,s in read(Path('a7/profile_masks.txt'))]
    counts=list(switches(pts+[load('results/n7.txt')[1]]))
    assert counts.pop()==(0,0,0)
    assert counts[112][0] and counts[640][0]
    print('axes admitting switches',Counter(sum(k>0 for k in row) for row in counts))
    print('switches',sum(map(sum,counts)),'seconds',round(monotonic()-start,3))
