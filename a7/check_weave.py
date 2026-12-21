"""Integer verifier for k=7 spread certificates. Does not import an optimizer."""
from itertools import combinations,combinations_with_replacement
from pathlib import Path
import json
from time import monotonic

root=Path('build/a7/weave')
pairs=list(combinations(range(7),2))
triples=list(combinations(range(7),3))
cells=pairs+[(i,) for i in range(7)]+[()]
cases=[(12,12,12,12,9,9,9),(13,13,10,10,9,10,10),(13,13,11,11,9,9,9),
       (13,14,10,11,9,9,9),(10,12,11,11,11,10,10)]
def bad(i):
    good='015 016 056 123 124 134 234' if i==4 else '012 013 014 015 016 023 123'
    return [t for t in triples if ''.join(map(str,t)) not in good.split()]

def edges(p,ts):
    # Exact DFS with the published Q caps and maximum multiplicity five.
    Q=[x//2 for x in range(25)]+[11,10,9,7,6,5,4,3,2,0]
    left=[Q[sum(p[i] for i in t)] for t in ts]+list(p)
    use=[[k for k,t in enumerate(ts) if a in t and b in t]+[len(ts)+a,len(ts)+b] for a,b in pairs]
    vals=[0]*21
    nodes=0
    def rec(todo,n):
        nonlocal nodes
        nodes+=1
        if not todo:
            if n>=26:yield tuple(vals)
            return
        caps=[(min(5,*(left[i] for i in use[e])),e) for e in todo]
        if n+sum(v for v,e in caps)<26:return
        m,e=min(caps)
        rest=[j for j in todo if j!=e]
        for v in range(m+1):
            vals[e]=v
            for j in use[e]:left[j]-=v
            yield from rec(rest,n+v)
            for j in use[e]:left[j]+=v
    out=set(rec(list(range(21)),0))
    print('edge DFS',p,nodes,len(out),flush=True)
    return out

def histograms(prefix):
    result={}
    for s in range(27,34):
        q=35-s+(s==27)
        h=set()
        for line in (root/f'{prefix}{s}').read_text().splitlines():
            m=[tuple(map(int,row)) for row in line.split()]
            assert len(m)==7 and all(len(r)==7 for r in m)
            assert sum(map(sum,m))==s and sum(r.count(2) for r in m)==q
            h.add(tuple(sorted(10*sum(v)+v.count(2) for v in m+list(zip(*m)))))
        assert h
        result[s,q]=h
    return result

def verify(p,ts,e,proof,cat):
    # Each of the 49 sites has a nonempty set of one or two x labels.
    assert sum(e)==26
    single=[p[i]-sum(x for ij,x in zip(pairs,e) if i in ij) for i in range(7)]
    stock=list(e)+single+[0]
    assert min(stock)>=0 and sum(stock)==49
    ws,terms=proof
    assert len(ws)==29 and all(type(v)==int for v in ws)
    upper=2*sum(n*b for n,b in zip(stock,ws))
    tables=[]
    for t in ts:
        counts=[len(set(t)&set(c)) for c in cells]
        key=(sum(a*n for a,n in zip(counts,stock)),sum(n for a,n in zip(counts,stock) if a==2))
        if key not in cat:continue
        score={int(k):v for k,v in terms[len(tables)].items()}
        assert all(type(v)==int for v in score.values())
        upper+=max(sum(score[x] for x in hist) for hist in cat[key])
        tables.append(([10*v+(v==2) for v in counts],score))
    assert len(terms)==len(tables)

    # Independent enumeration: choose a multiplicity per site type.
    # Test degree, then compute slab row codes by summing the contributions
    # of each site (one double contributes 21, one singleton 10).
    indices=sorted((i for i,n in enumerate(stock) if n),key=lambda i:-stock[i])
    available=[2]*7
    chosen=[]
    best=None
    visits=0
    def rec(j,need,cost):
        nonlocal best,visits
        if not need:
            for row,score in tables:
                v=score.get(sum(row[i] for i in chosen))
                if v is None:return
                cost+=v
            visits+=1
            best=cost if best is None else min(best,cost)
            return
        if j==len(indices):return
        i=indices[j]
        n=min(need,stock[i],*(available[x] for x in cells[i]))
        for a in range(n+1):
            rec(j+1,need-a,cost+a*ws[i])
            if a==n:break
            chosen.append(i)
            for x in cells[i]:available[x]-=1
        if n:
            del chosen[-n:]
            for x in cells[i]:available[x]+=n
    rec(0,7,0)
    assert best is None or 14*best>upper,(p,e,best,upper)
    return visits,None if best is None else 14*best-upper

if __name__=='__main__':
    start=monotonic()
    cat=histograms('m')
    assert cat==histograms('c')
    for i,p in enumerate(cases):
        ts=bad(i)
        proofs=dict((tuple(e),proof) for e,proof in map(json.loads,(root/f'proof{i}.jsonl').read_text().splitlines()))
        assert set(proofs)==edges(p,ts)
        data=[verify(p,ts,e,pr,cat) for e,pr in proofs.items()]
        print('verified',len(data),'planes',sum(v for v,g in data),'min gap',min(g for v,g in data if g is not None),monotonic()-start,flush=True)
