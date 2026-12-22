import sys; from collections import defaultdict
c=defaultdict(list); P={}
for l in sys.stdin:
    f=l.split()
    if f and f[0]=='RESULT': P[f[1]]=int(f[5]); c[f[1]].append((float(f[13])+float(f[16]))/int(f[6])*int(f[5])/86400)
for k,v in c.items(): print(k,'days: mean %.2f'%(sum(v)/len(v)),' '.join('%.1f'%x for x in v))
