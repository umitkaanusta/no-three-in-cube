"""SAMPLING ONLY (CP-SAT): per-plane model of the five remaining planes for pairs the aggregate leaves open.
Usage: python3 a7/special_planes5_probe.py PAIRS.txt  (runs special_cert.job first, probes only unrefuted pairs)."""
import sys,json,time; sys.path.insert(0,'.')
from itertools import combinations
from ortools.sat.python import cp_model
import a7.special_cert as sc
import a7.special_fastcert as fc; fc.install()
j=json.load(open('build/a7/special7/tb/cross_heavy7.json'))
C={tuple(map(int,k.split(','))):[tuple(t) for t in v] for k,v in j.items()}
def five(row,trip,tl=60):
    U,F,G,Fp,Gp=sc.unpack(row); p0,p1,m=row[:3]; c0,c1,E=trip
    md=cp_model.CpModel(); K=range(5)
    B=[{c:md.NewBoolVar('') for c in sc.CELLS} for _ in K]
    for c in sc.CELLS:
        u=U[c[0]][c[1]]; s=sum(B[k][c] for k in K)
        md.Add(s<=2-u)
    occ=[]
    for c in sc.CELLS:
        if U[c[0]][c[1]]==0:
            o=md.NewBoolVar(''); occ.append(o)
            md.Add(sum(B[k][c] for k in K)>=1).OnlyEnforceIf(o)
            md.Add(sum(B[k][c] for k in K)==0).OnlyEnforceIf(o.Not())
    md.Add(sum(occ)==len(occ)-(E-26))
    md.Add(sum(B[k][c] for k in K for c in sc.CELLS)==75-p0-p1)
    md.Add(sum(B[k][c] for k in K for c in sc.CELLS if Fp[c[0]][c[1]])==c0)
    md.Add(sum(B[k][c] for k in K for c in sc.CELLS if Gp[c[0]][c[1]])==c1)
    for k in K:
        for i in range(7):
            md.Add(sum(B[k][i,j] for j in range(7))<=2); md.Add(sum(B[k][j,i] for j in range(7))<=2)

    for R in sc.W:
        u=sum(U[i][j] for i,j in R); f=sum(F[i][j] for i,j in R); g=sum(G[i][j] for i,j in R)
        bs=[sum(B[k][c] for c in R) for k in K]
        for k in K: md.Add(bs[k]<=9-u)
        for a,b in combinations(K,2): md.Add(bs[a]+bs[b]<=9-max(f,g))
        for a,b,c in combinations(K,3): md.Add(bs[a]+bs[b]+bs[c]<=9)
    for k in range(4): md.Add(sum(B[k].values())>=sum(B[k+1].values()))
    s=cp_model.CpSolver(); s.parameters.num_workers=8; s.parameters.max_time_in_seconds=tl
    return s.StatusName(s.Solve(md))
rows=[tuple(map(int,l.split())) for l in open(sys.argv[1])]
for r in rows:
    if sc.job(r,C)[1] is not None: continue
    t=time.time(); res=[five(r,tr) for tr in C[r[:3]]]
    print(r[:3], res, '%.1fs'%(time.time()-t), flush=True)
