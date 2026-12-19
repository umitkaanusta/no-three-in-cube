"""Integer certificates for the dense-box counts, specific to side seven."""
from itertools import combinations, combinations_with_replacement
from pathlib import Path
from subprocess import check_output, run
from time import monotonic

from a7.box_planes import graphs
from a7.test_box_shift import unpack
from verify import load

root = Path('build/a7/boxes')
triples = list(combinations(range(7),3))
types = [(h,q) for h in range(7) for q in range(h//2+1)]
# cap (0 means unrestricted), scale, bound, row weights by (sum, number of twos)
certificates = [
    (0, 1, -2, [-9,-9,-12,-8,-6,-4,-3,-1,-1,0,3,5,5,7,10,13]),
    (9, 1000, 4, [-10269,-10250,-9675,-8609,-8054,-4944,-4767,-336,
                  3520,56,5271,9702,8183,11702,15000,15000]),
]

def plane_minima(planes, weights):
    # In the y-plane take three x levels. A shared z contributes one double.
    cost = [None]*15
    for graph in planes:
        assert len(set(graph))==len(graph)
        assert all(0<=i<7 and 0<=j<7 for i,j in graph)
        assert all(sum(e[d]==h for e in graph)<=2 for d in (0,1) for h in range(7))
        value = 0
        for t in triples:
            ends = [z for x,z in graph if x in t]
            value += weights[len(ends),len(ends)-len(set(ends))]
        n = len(graph)
        if cost[n] is None or value<cost[n]:
            cost[n]=value
    return cost

def boards():
    # Independent plane check. Rows are sorted by degree, then lexicographically.
    # Columns with equal prefixes can also be ordered lexicographically.
    opts=[tuple(combinations(range(7),n)) for n in range(3)]
    def rec(rows,counts,groups,degree):
        if len(rows)==7:
            yield [(x,z) for x,row in enumerate(rows) for z in row]
            return
        for d in range(degree,-1,-1):
            for row in opts[d]:
                if rows and d==degree and row<rows[-1]:continue
                if any(counts[z]==2 or (z and groups[z-1]==groups[z] and z-1 not in row)
                       for z in row):continue
                yield from rec(rows+[row],[c+(i in row) for i,c in enumerate(counts)],
                               [2*g+(i in row) for i,g in enumerate(groups)],d)
    yield from rec([], [0]*7, [0]*7, 2)

def check(cert):
    cap,scale,bound,w=cert
    assert len(w)==len(types)
    weights=dict(zip(types,w))
    data=' '.join(map(str,[cap,scale,bound,*w]))
    for name in ('many','check_many'):
        result=check_output([root/name,'1000000'],input=data,text=True)
        print(name,cap,result.strip())
        assert result.strip().endswith('excluded')
        # Positive control. A zero matrix violates a sufficiently low bound.
        test=' '.join(map(str,[cap,scale,7*w[0]-1,*w]))
        hit=run([root/name,'1000000'],input=test,text=True,capture_output=True)
        assert hit.returncode==1 and ('found' in hit.stdout or 'counterexample' in hit.stdout)
    cost=plane_minima(graphs(7),weights)
    assert cost==plane_minima(boards(),weights)
    total,profile=min((sum(cost[i] for i in profile),profile)
                      for profile in combinations_with_replacement(range(15),7)
                      if sum(profile)==75)
    answer=(total-35*bound+scale-1)//scale
    print('minimum by plane size',cost,'minimum',total,profile,'boxes',answer)
    return answer

if __name__=='__main__':
    start=monotonic()
    assert [check(c) for c in certificates]==[118,177]
    pts=unpack(Path('a7/box_ten_example.txt').read_text(),75)
    for label,s in [('relaxed 75',pts),('saved 74',load('results/n7.txt')[1])]:
        masks=[[sum(1<<i for i,p in enumerate(s) if p[d] in t) for t in triples] for d in range(3)]
        n=sum((a&b&c).bit_count()>=9 for a in masks[0] for b in masks[1] for c in masks[2])
        print(label,n)
        assert n==(885 if len(s)==75 else 1662)
    print('seconds',monotonic()-start)
