"""Split aggregate for P* = (14,14,10,10,9,9,9) of A+{023,123} at m=3 (exact certificates).
W = B4+B5+B6 and X = B2+B3 with per-cell indicators, window cuts from box ceilings, and the
exact doubling counts of each edge solution. Usage: python3 -m a7.special_split IN OUT
(OUT lists pairs not refuted for some edge solution)."""
import sys
from itertools import combinations
from collections import Counter
from multiprocessing import Pool
from ortools.sat.python import cp_model
from a7.special_cert import unpack, refute, CELLS, W as WIN
import a7.special_fastcert as _fast
_fast.install()   # same exact certificates, cached GLOP models
from a7.special_k import Q, T
from a7.test_box_many import types
from a7.test_box_recurrence import weights as WREC
from a7.test_box_neighbors import w as WNB
good={(0,1,2),(0,1,3),(0,1,4),(0,1,5),(0,1,6),(0,2,3),(1,2,3)}
bad=[t for t in T if t not in good]; P=(14,14,10,10,9,9,9)
def sols():
    md=cp_model.CpModel()
    e={ij:md.NewIntVar(0,14,'') for ij in combinations(range(7),2)}
    for a in range(7): md.Add(sum(v for ij,v in e.items() if a in ij)<=P[a])
    for t in bad: md.Add(sum(e[ij] for ij in combinations(t,2))<=Q[sum(P[a] for a in t)])
    md.Add(e[0,1]==3); md.Add(sum(e.values())>=26)
    out=[]
    class CB(cp_model.CpSolverSolutionCallback):
        def __init__(s): super().__init__()
        def on_solution_callback(s): out.append({k:s.Value(v) for k,v in e.items()})
    s=cp_model.CpSolver(); s.parameters.enumerate_all_solutions=True; s.Solve(md,CB())
    return out
SOLS=sols()
# the aggregate only sees these sums, so one solution per signature suffices
_sig={}
for _e in SOLS:
    _sig.setdefault((_e[0,2]+_e[0,3], _e[1,2]+_e[1,3], _e[2,3],
                     sum(_e[i,k] for i in (2,3) for k in (4,5,6)), _e[4,5]+_e[4,6]+_e[5,6]), _e)
SIGS=list(_sig.values())
def system(U,F,G,Fp,Gp,e):
    A=[];b=[];lo={};hi={}
    for c in CELLS:
        u=U[c[0]][c[1]]
        lo['W',c]=0; hi['W',c]=2 if u==0 else 0
        lo['X',c]=0; hi['X',c]=2-u
        if u==0:
            for n in ('w2','x2','d'): lo[n,c]=0; hi[n,c]=1
            A.append({('W',c):1,('X',c):1,('d',c):-1}); b.append(1)      # W+X <= 1+d
            A.append({('W',c):-1,('X',c):-1,('d',c):1}); b.append(-1)    # W+X >= 1+d (occupied)
            A.append({('W',c):-1,('w2',c):2}); b.append(0)               # W >= 2 w2
            A.append({('W',c):1,('w2',c):-1}); b.append(1)               # W <= 1 + w2
            A.append({('X',c):-1,('x2',c):2}); b.append(0)
            A.append({('X',c):1,('x2',c):-1}); b.append(1)
    U0=[c for c in CELLS if U[c[0]][c[1]]==0]
    def eq(row,val): A.append(row); b.append(val); A.append({k:-v for k,v in row.items()}); b.append(-val)
    eq({('W',c):1 for c in CELLS},27); eq({('X',c):1 for c in CELLS},20)
    eq({('w2',c):1 for c in U0}, e[4,5]+e[4,6]+e[5,6])
    eq({('x2',c):1 for c in U0}, e[2,3])
    eq({('d',c):1 for c in U0}, e[4,5]+e[4,6]+e[5,6]+e[2,3]+sum(e[i,k] for i in (2,3) for k in (4,5,6)))
    eq({('X',c):1 for c in CELLS if Fp[c[0]][c[1]]}, e[0,2]+e[0,3])
    eq({('X',c):1 for c in CELLS if Gp[c[0]][c[1]]}, e[1,2]+e[1,3])
    for i in range(7):
        for lab,cap in (('W',6),('X',4)):
            A.append({(lab,(i,j)):1 for j in range(7)}); b.append(cap)
            A.append({(lab,(j,i)):1 for j in range(7)}); b.append(cap)
    for R in WIN:
        u=sum(U[i][j] for i,j in R); f=sum(F[i][j] for i,j in R); g=sum(G[i][j] for i,j in R); h=max(f,g)
        a=min(6,9-u)
        wR={('W',c):1 for c in R}; xR={('X',c):1 for c in R}
        A.append(wR); b.append(min(3*a,(3*(9-h))//2,9))
        A.append(xR); b.append(min(2*a,9-h))
        A.append({**{k:3 for k in xR},**{k:1 for k in wR}}); b.append(27)
        A.append({**{k:3 for k in xR},**{k:4 for k in wR}}); b.append(54)
        A.append({**{k:3 for k in xR},**{k:2 for k in wR}}); b.append(6*(9-h))
    if SLABCERT:
        # slab {4,5,6} is bad and W is its projection: both certificates on rows and columns
        U0set=set(U0)
        for orient in (0,1):
            rec={}; nb={}
            for y in range(7):
                line=[(y,j) if orient==0 else (j,y) for j in range(7)]
                ts=[]
                for k,(h,q) in enumerate(types):
                    v=('t',orient,y,k); lo[v]=0; hi[v]=1; ts.append((v,h,q,k))
                eq({v:1 for v,_,_,_ in ts},1)
                row={v:h for v,h,_,_ in ts}; row.update({('W',c):-1 for c in line}); eq(row,0)
                row={v:q for v,_,q,_ in ts}; row.update({('w2',c):-1 for c in line if c in U0set}); eq(row,0)
                for v,_,_,k in ts: rec[v]=WREC[k]; nb[v]=WNB[k]
            A.append(rec); b.append(0); A.append(nb); b.append(1)
    return A,b,lo,hi
SLABCERT=False   # the slab rows did not cut node counts and double the LP size
def job(line):
    row=tuple(map(int,line.split())); U,F,G,Fp,Gp=unpack(row)
    for k,e in enumerate(SIGS):
        n=[0]
        if not refute(*system(U,F,G,Fp,Gp,e),n,cap=3000): return row,k
    return row,None
if __name__=='__main__':
    lines=open(sys.argv[1]).read().split('\n')[:-1]
    c=Counter(); left=[]
    with Pool(12) as p:
        for row,k in p.imap_unordered(job,lines,chunksize=4):
            c[k]+=1
            if k is not None: left.append(row)
    print(len(SOLS),'edge solutions,',len(SIGS),'signatures; first unrefuted solution index (None=all refuted):',sorted(c.items(),key=str))
    open(sys.argv[2],'w').write(''.join(' '.join(map(str,r))+'\n' for r in left))
