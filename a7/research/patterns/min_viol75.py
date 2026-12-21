# Fewest violated lines when one cell is added to the saved 74, or two cells to each archived 73.
# Usage: python3 a7/research/patterns/min_viol75.py a7/research/shared/archive7.txt

import itertools, sys
from collections import Counter
P=list(itertools.product(range(7),repeat=3)); idx={p:i for i,p in enumerate(P)}
lines=set()
for a,b in itertools.combinations(P,2):
  d=tuple(y-x for x,y in zip(a,b)); import math
  g=math.gcd(*map(abs,d)); d=tuple(x//g for x in d)
  # walk back to line start
  s=a
  while all(0<=s[i]-d[i]<7 for i in range(3)): s=tuple(s[i]-d[i] for i in range(3))
  L=[]; c=s
  while all(0<=c[i]<7 for i in range(3)): L.append(idx[c]); c=tuple(c[i]+d[i] for i in range(3))
  if len(L)>=3: lines.add(tuple(L))
lines=list(lines); print("lines",len(lines))
through=[[] for _ in P]
for li,L in enumerate(lines):
  for c in L: through[c].append(li)
def blk(S):
  Sset=set(S); occ=[sum(c in Sset for c in L) for L in lines]
  return occ,Sset
best=Counter()
for row in open(sys.argv[1]):
  f=row.split(); size=int(f[0]); S=[idx[tuple(map(int,t))] for t in f[3:]]
  occ,Sset=blk(S)
  assert max(occ)<=2
  if size==74:
    v=sorted(sum(occ[l]>=2 for l in through[q]) for q in range(343) if q not in Sset)
    print("74 + one cell: min lines violated", v[0], "histogram", Counter(v).most_common(6))
  else:
    # 73 + two cells: violations = blk(a)+blk(b)+[a,b collinear with a point of S]
    free=[q for q in range(343) if q not in Sset]
    b={q:sum(occ[l]>=2 for l in through[q]) for q in free}
    m=10**9
    for a2,b2 in itertools.combinations(sorted(free,key=b.get)[:60],2):
      extra=sum(1 for l in set(through[a2])&set(through[b2]) if occ[l]>=1)
      m=min(m,b[a2]+b[b2]+extra)
    best[m]+=1
print("73 classes + two cells (best 60 cells): min violations ->", sorted(best.items()))
