"""Small independent counts and the sizes of mixed plane unions."""
from collections import Counter
from itertools import combinations, permutations, product
from pathlib import Path
from subprocess import check_output
from time import monotonic
from a7.profile_check import read
from a7.test_seeds import controls
from verify import check, load, collinear

root=Path('build/a7/anchor')


def boards(n,k):
    # Build in point order, rejecting every new collinear triple.
    cells=list(product(range(n),repeat=2))
    def visit(prefix,avail):
        if len(prefix)==k:
            yield prefix
            return
        while len(prefix)+len(avail)>=k:
            p,*avail=avail
            keep=[q for q in avail if all((q[0]-p[0])*(r[1]-p[1])!=(q[1]-p[1])*(r[0]-p[0]) for r in prefix)]
            yield from visit(prefix+[p],keep)
    yield from visit([],cells)


def small(n,k):
    side=[[] for _ in range(n)]
    front=[[[] for j in range(n)] for i in range(n)]
    total=0
    for board in boards(n,k):
        total+=1
        first=[z for x,z in board if x==0]
        other=[z for x,z in board if x==1]
        if len(first)!=1:
            continue
        i=first[0]
        side[i].append(board)
        if len(other)==1:
            front[i][other[0]].append(board)
    # Direct collinearity against every possible off-axis cell of C.
    forbidden={(x,z):{(t,q) for t in range(2,n) for q in range(n)
                      if any(collinear((x,0,z),(0,t,q),(a,1,b))
                             for a in range(1,n) for b in range(n))}
               for x in range(1,n) for z in range(n)}
    rows={}
    for i,group in enumerate(side):
        for j,fs in enumerate(front[i]):
            good=0
            for b in group:
                bad=set().union(*(forbidden[x,z] for x,z in b if x))
                for f in fs:
                    if bad.isdisjoint(f):
                        good+=1
                        fixed={(0,y,z) for y,z in f}|{(x,0,z) for x,z in b}
                        for c in side[j]:
                            assert check(n,fixed|{(x,1,z) for x,z in c})==3*k-2
            rows[i,j]=(len(fs),len(group),len(side[j]),good)
    return total,rows


def counts(n,k):
    out=check_output([root/f'a{n}',str(k)],text=True,timeout=60)
    (root/f't{n}-{k}').write_text(out)
    *lines,last=out.splitlines()
    print(last,flush=True)
    _,nn,kk,total,_,pairs,raw,good,_=last.split()
    rows={}
    for line in lines:
        i,j,*data=map(int,line.split()[1:])
        rows[i,j]=tuple(data)
    assert (int(nn),int(kk),len(rows))==(n,k,n*n)
    assert sum(a*b*c for a,b,c,v in rows.values())==int(raw)
    assert sum(v*c for a,b,c,v in rows.values())==int(good)
    assert sum(v for a,b,c,v in rows.values())==int(pairs)
    if n<=5:
        assert (int(total),rows)==small(n,k)
    else:
        assert int(total)=={11:4399596,12:471860}[k]


def measure(s):
    q=[Counter(p[d] for p in s) for d in range(3)]
    counts=[]
    best=0
    largest=max(max(v.values()) for v in q)
    for a,b in permutations(range(3),2):
        line=Counter((p[a],p[b]) for p in s)
        hits=0
        for i,v in q[a].items():
            for j,k in combinations(range(7),2):
                sizes=(v,q[b][j],q[b][k])
                if min(sizes)<11 or max(sizes)!=largest:
                    continue
                size=sum(sizes)-line[i,j]-line[i,k]
                best=max(best,size)
                hits+=size>=31
        counts.append(hits)
    return best,counts


if __name__=='__main__':
    controls()
    start=monotonic()
    for n,k in [(3,4),(4,6),(5,8),(7,11),(7,12)]:
        counts(n,k)
    n,w=load('results/n7.txt')
    assert check(n,w)==74
    print('saved 74',measure(w))
    data=[measure(s) for _,s in read(Path('a7/profile_masks.txt'))]
    assert min(min(c) for _,c in data)>=2
    print('profiles',Counter(b for b,_ in data),'hit range',min(sum(c) for _,c in data),max(sum(c) for _,c in data))
    print('elapsed after controls',monotonic()-start)
