"""Independent integer checks for the family pair budgets."""
from itertools import combinations, combinations_with_replacement
from time import monotonic
from ortools.sat.python import cp_model
from a7.box_pair_budget import caps,profiles,types,weights,w
from a7.test_box_many import triples
from verify import load

def check_caps():
    # Dynamic program on seven ordered rows. Keep the minimum second
    # weight for each first weight, total size and double count.
    states={(0,0,0):0}
    for _ in range(7):
        nxt={}
        for (h,q,a),b in states.items():
            for (i,j),x,y in zip(types,weights,w):
                k=(h+i,q+j,a+x)
                nxt[k]=min(nxt.get(k,10**9),b+y)
        states=nxt
    result={}
    for (h,q,a),b in states.items():
        if a<=0 and b<=1:result[h]=max(result.get(h,-1),q)
    assert result==caps()
    return result

def check(fam,Q):
    n=2 if fam=='A' else 4
    good={(0,1,i) for i in range(2,7)} if n==2 else set(combinations(range(4),3))|{(4,5,6)}
    bad=set(triples)-good
    found=set()
    opt=[]
    branches=0
    for sizes in combinations_with_replacement(range(15),7):
        if sum(sizes)!=75:continue
        for chosen in combinations(range(7),n):
            p=tuple(sizes[i] for i in chosen)+tuple(sizes[i] for i in range(7) if i not in chosen)
            if p in found or (n==2 and p[0]<11):continue
            if any(sum(p[i] for i in t)>max(Q) for t in bad):continue
            found.add(p)
            m=cp_model.CpModel()
            e={ij:m.NewIntVar(0,14,'') for ij in combinations(range(7),2)}
            for i in range(7):m.Add(sum(v for ij,v in e.items() if i in ij)<=p[i])
            for t in bad:
                m.Add(sum(e[ij] for ij in combinations(t,2))<=Q[sum(p[i] for i in t)])
            if n==2:m.Add(e[0,1]<=6)
            m.Maximize(sum(e.values()))
            s=cp_model.CpSolver()
            s.parameters.num_workers=1
            assert s.Solve(m)==cp_model.OPTIMAL
            opt.append(round(s.ObjectiveValue()))
            branches+=s.NumBranches()
    assert found=={p for p,_ in profiles(n,Q)}
    print(fam,len(found),max(opt),branches)
    assert max(opt)<26

def control():
    _,pts=load('results/n7.txt')
    for d in range(3):
        planes=[{tuple(p[j] for j in range(3) if j!=d) for p in pts if p[d]==i} for i in range(7)]
        edges={ij:len(planes[ij[0]]&planes[ij[1]]) for ij in combinations(range(7),2)}
        assert sum(edges.values())==74-len(set.union(*planes))
        for t in triples:
            assert sum(edges[ij] for ij in combinations(t,2))==sum(len(planes[i]) for i in t)-len(set.union(*(planes[i] for i in t)))

if __name__=='__main__':
    start=monotonic()
    control()
    Q=check_caps()
    for f in 'AB':check(f,Q)
    print('seconds',monotonic()-start)
