"""Can the 23/33 split reduce the outer catalogue enough by itself?"""
from itertools import combinations
from time import monotonic
from a7.progressions import profiles,controls

boards={9:29554396,10:16533504,11:4399596,12:471860,13:15532,14:132}


def key(a,b,u,v):
    # Reverse the stack if needed. Use one entry for all middle sizes.
    return min((a,b,u,v),(6-b,6-a,v,u))


def cost(k):
    a,b,u,v=k
    return boards[u]*boards[v]


def census():
    anchors=[(a,b) for a,b in combinations(range(7),2) if (a+b)%2==0]
    forced,used=set(),set()
    covered=unique=0
    for p in profiles(7,75):
        choices={key(a,b,p[a],p[b]) for a,b in anchors if p[a]+p[b]>=23
                 and p[a]+p[b]+p[(a+b)//2]>=33}
        if not choices:
            continue
        covered+=1
        if len(choices)==1:
            forced.update(choices)
            unique+=1
        used.add(min(choices,key=lambda k:(cost(k),k)))
    assert covered==453999-1036 and forced<=used
    print('covered',covered,'unique',unique)
    for name,keys in [('forced',forced),('cheapest per profile',used)]:
        print(name,len(keys),sum(map(cost,keys)),'raw pairs')
        print('12 and 11',sorted(k for k in keys if sum(k[2:])==23 and max(k[2:])==12))


if __name__=='__main__':
    controls()
    start=monotonic()
    census()
    print('seconds',monotonic()-start)
