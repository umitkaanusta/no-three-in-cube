"""PILOT (LP separators only, no integer check): weave histogram certificates on k=8 live profiles. Usage: python3 a7/weave_k8_pilot.py"""
import sys, ast, time; sys.path.insert(0,'.')
from itertools import combinations
from ortools.sat.python import cp_model
import a7.weave as wv, a7.special_k as sk
lines=[l for l in open('build/a7/special8/k8.log') if '  live' in l and 'NO FIVE-FOLD' in l]
fams=[ast.literal_eval(l.split('live ',1)[1].split(' profiles')[0]) for l in lines]
cat=wv.catalogue()
def sols(p,bad,cap=14):
    md=cp_model.CpModel(); e={ij:md.NewIntVar(0,cap,'') for ij in wv.pairs}
    for i in range(7): md.Add(sum(v for ij,v in e.items() if i in ij)<=p[i])
    for t in bad: md.Add(sum(e[ij] for ij in combinations(t,2))<=sk.Q[sum(p[i] for i in t)])
    md.Add(sum(e.values())>=26); out=[]
    class C(cp_model.CpSolverSolutionCallback):
        def on_solution_callback(s): out.append([s.Value(v) for v in e.values()])
    s=cp_model.CpSolver(); s.parameters.enumerate_all_solutions=True; s.parameters.num_workers=1
    s.Solve(md,C()); return out
t0=time.time()
for good in fams:
    bad=[t for t in sk.T if t not in good]; St=sk.stab(good); seen=set(); live=[]
    for p,_ in sk.profiles(set(good)):
        key=min(tuple(p[g.index(i)] for i in range(7)) for g in St)
        if key in seen: continue
        seen.add(key)
        if sk.max_edges(p,bad)>=26: live.append(p)
    wv.bad=lambda p,bad=bad: bad
    for p in live:
        es=sols(p,bad); opn=0; tracked=0
        for e in es:
            o=wv.options(p,e,cat); tracked=max(tracked,len(o))
            n,proof=wv.certify(p,e,cat)
            if proof is None: opn+=1
        print(good,p,'edge vectors',len(es),'tracked triples<=',tracked,'OPEN',opn,'%.0fs'%(time.time()-t0),flush=True)
