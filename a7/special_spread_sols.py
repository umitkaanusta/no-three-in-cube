"""Edge solutions of the six k=7 spread profiles (all edges <= heaviest multiplicity, E >= 26). CP-SAT listing."""
import sys; sys.path.insert(0,'.')
from itertools import combinations
from collections import Counter
from ortools.sat.python import cp_model
import a7.special_k as sk
A=((0,1,2),(0,1,3),(0,1,4),(0,1,5),(0,1,6),(0,2,3),(1,2,3))
NF=((0,1,5),(0,1,6),(0,5,6),(1,2,3),(1,2,4),(1,3,4),(2,3,4))
PROF=[(A,(12,12,12,12,9,9,9),5),(A,(13,13,10,10,9,10,10),5),(A,(13,13,11,11,9,9,9),5),(A,(13,14,10,11,9,9,9),5),(NF,(10,12,11,11,11,10,10),4)]
for fam,p,ub in PROF:
    bad=[t for t in sk.T if t not in fam]
    md=cp_model.CpModel(); e={ij:md.NewIntVar(0,ub,'') for ij in combinations(range(7),2)}
    for a in range(7): md.Add(sum(v for ij,v in e.items() if a in ij)<=p[a])
    for t in bad: md.Add(sum(e[ij] for ij in combinations(t,2))<=sk.Q[sum(p[a] for a in t)])
    md.Add(sum(e.values())>=26)
    sols=[]
    class CB(cp_model.CpSolverSolutionCallback):
        def __init__(s): super().__init__()
        def on_solution_callback(s): sols.append({k:s.Value(v) for k,v in e.items()})
    s=cp_model.CpSolver(); s.parameters.enumerate_all_solutions=True; s.parameters.num_workers=1; s.parameters.max_time_in_seconds=120
    st=s.Solve(md,CB())
    mn={ij:min(x[ij] for x in sols) for ij in e}; mx={ij:max(x[ij] for x in sols) for ij in e}
    print(p, s.StatusName(st), len(sols),'solutions; E',Counter(sum(x.values()) for x in sols))
    print('   min e:',{ij:v for ij,v in mn.items() if v>0})
    print('   pairs at 5 in every sol:',[ij for ij in e if mn[ij]>=ub])
