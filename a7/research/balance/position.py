"""python3 -m a7.research.balance.position. Uses the solved-cube census."""
from pathlib import Path
from model import cube_group, apply
from a7.research.elegant.nearsym import optima

def orbit(A,n):
    return {tuple(sorted(apply(g,p,n) for p in A)) for g in cube_group()}

def index(p):
    return 25*p[0]+5*p[1]+p[2]

def score(A,weights):
    total=0
    for g in cube_group():
        S=[index(apply(g,p,5)) for p in A]
        for p in S:
            if p in weights:
                f=[weights[p][q] for q in S if q!=p]
                total+=39*sum(f)**2-sum(a*a for a in f)
    return total

def main():
    three=optima(3,16)
    assert len(three)==2
    for A in three:
        differences=[]
        for p in A:
            types=[tuple(sorted(abs(x-y) for x,y in zip(q,p))) for q in A if p!=q]
            assert types.count((0,0,1))==types.count((0,2,2))
            differences.append(types.count((0,0,1)))
        assert sum(differences)>0
    weights={}
    for line in Path(__file__).with_name('position5.txt').read_text().splitlines():
        i,*w=map(int,line.split())
        assert len(w)==125
        weights[i]=w
    todo=set(optima(5,40));assert len(todo)==4898
    results=[]
    while todo:
        S=next(iter(todo))
        images=orbit(S,5)
        assert images<=todo
        todo-=images
        results.append(score(S,weights))
    print(len(results),min(results),max(results))
    assert max(results)<0

if __name__=='__main__':
    main()
