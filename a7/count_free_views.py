"""Count abstract paired projections under the ceiling, ignoring oblique lines."""
from functools import lru_cache
from itertools import product
from a7.profile_check import read, Path

vectors={k:[v for v in product(range(3),repeat=7) if sum(v)==k] for k in (9,10,11)}

@lru_cache(None)
def ways(rows,room):
    # Room is capacity up to 11 per column. At total 75 the lower
    # bound of 9 in each column is automatic. Count labelled rows.
    if min(room)<0 or sum(max(0,r-2*len(rows)) for r in room)>2:
        return 0
    if not rows:
        return 1
    return sum(ways(rows[1:],tuple(sorted(a-b for a,b in zip(room,v)))) for v in vectors[rows[0]])

def count(s,anchors):
    fixed=[p for p in s if p[0] in anchors]
    assert len(fixed)==11*len(anchors)
    total=0
    for extra,mult in [((9,11,11,11),4),((10,10,11,11),6)]:
        rows=extra+(11,)*(3-len(anchors))
        n=mult
        for d in (1,2):
            room=tuple(sorted(11-sum(p[d]==j for p in fixed) for j in range(7)))
            n*=ways(rows,room)
        total+=n
    return total

if __name__=='__main__':
    jobs=list(read(Path('a7/profile_masks.txt')))
    for i in (480,496,623):
        print(i,count(jobs[i][1],(1,3)))
    universe=count([],())
    # Independent check against labelled matrix counts from test_margins.
    aa,ab,bb=7569651900,9324476700,11454443520
    assert universe==4*(7*aa+21*ab)**2+6*(7*ab+21*bb)**2
    seen=set()
    excluded=0
    for i in (480,496,623):
        s=jobs[i][1]
        for flip,dy,dz in product(range(2),(-1,1),(-1,1)):
            transformed=[(x, y if dy==1 else 6-y, z if dz==1 else 6-z)
                         for x,y,z in s]
            if flip:
                transformed=[(x,z,y) for x,y,z in transformed]
            key=tuple(sorted((p[0],d,p[d]) for p in transformed
                             if p[0] in (1,3) for d in (1,2)))
            if key not in seen:
                seen.add(key)
                excluded+=count(transformed,(1,3))
    print(len(seen),excluded,universe,excluded/universe)
