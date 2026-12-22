"""Compare the constrained search with filtered full enumerations. Usage: control.py DIR, holding b4 and b5 built with -DN=4 and -DN=5."""
import subprocess,os,random,sys
def run(n,goal,M,J,res=None):
    e=dict(os.environ); e.pop('RES',None)
    if res is not None: open(sys.argv[1]+'/res.tmp','w').write('\n'.join(res)); e['RES']=sys.argv[1]+'/res.tmp'
    o=subprocess.run([sys.argv[1]+'/b%d'%n,str(goal),str(M),str(J)],env=e,capture_output=True,text=True,timeout=60).stdout
    return sorted(l for l in o.splitlines() if l.startswith('SET'))
def pats(l,n):
    P=[tuple(map(int,w)) for w in l.split()[1:]]
    return {''.join(str(sum(p[a]==i for p in P)) for i in range(n)) for a in range(3)}
rng=random.Random(1)
for n,goal,Ms in ((4,27,(7,8)),(4,28,(7,8)),(5,40,(8,9,10))):
    for M in Ms:
        for J in range((n+1)//2):
            try: full=run(n,goal,M,J)
            except subprocess.TimeoutExpired: print(n,goal,M,J,'timeout'); continue
            allp=sorted({min(q,q[::-1]) for l in full for q in pats(l,n)});
            if any(len(q)!=n for q in allp): print('two-digit size, skipped',n,M,J); continue
            ok=0
            for t in range(4):
                R=rng.sample(allp,max(1,len(allp)*(t+1)//5)) if allp else ['0'*n]
                R=set(R)|{q[::-1] for q in R}
                want=[l for l in full if pats(l,n)<=R]; got=run(n,goal,M,J,R); assert want==got,(n,M,J,len(want),len(got)); ok+=len(want)
            print('n',n,'size',goal,'M',M,'J',J,'sets',len(full),'patterns',len(allp),'kept sets matched',ok,flush=True)
