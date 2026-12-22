import sys; sys.path.insert(0,'a7/yu80')
from collections import Counter,defaultdict
from plan import profiles,APS,ABC
v=ABC.index
can=lambda t:max(t,t[::-1],key=lambda q:[v(c) for c in q])
place=lambda p:[(can(q[z:z+2*d+1:d]),q[z:z+2*d+1:d],z,d,q) for q in {p,p[::-1]} for z,d in APS]
done={'MMM','MML','MLM'}
P=[p for p in profiles() if not {x[0] for x in place(p)}&done]
order=sys.argv[1].split(',')
out=[];left=P
for k in order:
    n=[]
    for p in left:
        o=[x for x in place(p) if x[0]==k]
        # name in the orientation used by the program: canonical (larger end first)
        o=[x for x in o if x[1]==k]
        if o:
            _,t,z,d,q=min(o,key=lambda x:(x[3],x[2])); out.append(f'{k} {z} {d} {q}')
        else: n.append(p)
    print(k,'takes',len(left)-len(n),'left',len(n)); left=n
if len(left)<25: print(left)
else: print(Counter(''.join(sorted(p,key=v)) for p in left).most_common(8))
open(sys.argv[2],'w').write('\n'.join(out)+'\n')
