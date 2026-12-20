"""Which (family, profile, pair) feed heaviest-pair key (12,12,6) in the k=7 tie-break table (CP-SAT scan, 8 min)."""
import sys; sys.path.insert(0,'.')
from itertools import combinations
from collections import Counter
from multiprocessing import Pool
from ortools.sat.python import cp_model
import a7.special_k as sk
def job(a):
    good,p=a; bad=[t for t in sk.T if t not in good]; out=[]
    for i,j in combinations(range(7),2):
        if p[i]!=12 or p[j]!=12: continue
        md,e=sk.heavy_model(p,bad,i,j,6); md.Add(sum(e.values())>=26)
        sols=[]
        class CB(cp_model.CpSolverSolutionCallback):
            def __init__(s): super().__init__()
            def on_solution_callback(s): sols.append(tuple(s.Value(v) for v in e.values()))
        s=cp_model.CpSolver(); s.parameters.enumerate_all_solutions=True; s.parameters.num_workers=1
        s.Solve(md,CB())
        if sols: out.append((good,p,(i,j),len(sols)))
    return out
if __name__=='__main__':
    n,reps=sk.families(7); jobs=[]
    excl=set(sk.LARGEST.get(7,[]))
    for s in reps:
        good=sk.triples(s); St=sk.stab(good); seen=set()
        for p,bad in sk.profiles(set(good)):
            key=min(tuple(p[g.index(i)] for i in range(7)) for g in St)
            if key in seen: continue
            seen.add(key)
            if (tuple(good),p) in excl: continue
            jobs.append((good,p))
    tot=Counter()
    with Pool(4) as pool:
        for out in pool.imap_unordered(job,jobs,chunksize=8):
            for g,p,ij,n in out:
                print(g,p,ij,'solutions',n,flush=True); tot[tuple(g)]+=1
    print('feeding (family,profile,pair) count',sum(tot.values()),'families',len(tot))
