"""Exact counts of labelled one-axis size profiles, not counts of cubes."""
from collections import Counter
from itertools import combinations, combinations_with_replacement, permutations
from pathlib import Path
from time import monotonic
from a7 import test_budget
from verify import check, load


def profiles(n, k):
    # Each labelled vector occurs once after removing repeats due to ties.
    for p in combinations_with_replacement(range(2*n+1),n):
        if sum(p)==k:
            yield from set(permutations(p))


def totals(p):
    for a,c in combinations(range(len(p)),2):
        if (a+c)%2==0:
            yield p[a]+p[c], p[a]+p[(a+c)//2]+p[c]


def census():
    counts=Counter()
    shapes=Counter()
    for p in profiles(7,75):
        rows=list(totals(p))
        assert max(t for _,t in rows)>=33
        best=max((t for ends,t in rows if ends>=23),default=0)
        counts[max(p),min(best,33)]+=1
        if not best:
            shapes[tuple(sorted(p[::2])),tuple(sorted(p[1::2]))]+=1
    from math import comb
    assert sum(counts.values())==comb(29,6)-7*comb(14,6)
    assert sum(shapes.values())==53
    for m in range(11,15):
        print(m,[(k,counts[m,k]) for k in (0,31,32,33)])
    print('exception shapes',sorted(shapes.items()))
    assert all(k in (0,31,32,33) for m,k in counts)


def controls():
    test_budget.root=Path('build/a7/ties3')
    for n,k,num in [(3,16,2),(4,28,14),(5,40,4898)]:
        assert not test_budget.solve(n,k+1)
        solutions=test_budget.solve(n,k)
        assert len(solutions)==num
        if n==5:
            assert solutions==set().union(*(test_budget.orbit(s) for s in test_budget.search(40,2)))
        for target in (k,k+1):
            ps=set(profiles(n,target))
            from itertools import product
            assert ps=={p for p in product(range(2*n+1),repeat=n) if sum(p)==target}
            for p in ps:
                assert sorted(totals(p))==sorted((p[i]+p[i+2*d],p[i]+p[i+d]+p[i+2*d])
                    for d in range(1,n) for i in range(n-2*d))
            if target==k:
                for s in solutions:
                    for d in range(3):
                        assert tuple(sum(q[d]==h for q in s) for h in range(n)) in ps
    n,s=load('results/n7.txt')
    assert check(n,s)==74
    for d in range(3):
        p=tuple(sum(q[d]==h for q in s) for h in range(n))
        print('known 74',p, max(t for e,t in totals(p) if e>=23))


if __name__=='__main__':
    controls()
    start=monotonic()
    census()
    print('census elapsed',monotonic()-start)
