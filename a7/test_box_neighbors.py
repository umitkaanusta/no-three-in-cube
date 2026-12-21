"""Verify two dense boxes must share four points under ceiling nine."""
from itertools import combinations_with_replacement
from subprocess import check_output,run
from a7.test_box_many import root,types,graphs,boards,plane_minima

w=[-12266,-25000,-15381,-9919,-9919,-5493,-5443,-469,5176,-21,5450,10449,8186,11419,15000,15000]

if __name__=='__main__':
    weights=dict(zip(types,w))
    cost=plane_minima(graphs(7),weights)
    assert cost==plane_minima(boards(),weights)
    best=min((sum(cost[i] for i in p),p) for p in combinations_with_replacement(range(15),7)
             if sum(p)==75)
    print(cost,best)
    assert best[0]>35
    data=' '.join(map(str,w))
    fast=check_output([root/'nb','-4','1000000'],text=True,input=data)
    print(fast)
    assert fast.strip().endswith('found') and fast.splitlines()[-2].endswith(' 1')
    for b in (0,1):
        proc=run([root/'check_many','1000000'],text=True,input=f'9 0 {b} '+data,capture_output=True)
        print(b,proc.stdout)
        assert proc.returncode==1-b
    # Regression for the octal column order. Two rows of weight 141,
    # one of weight 39 and four of weight -72 can score 33 with N=0.
    probe='9 1000 0 -90 -235 -90 -72 -72 -50 -49 -17 39 5 37 72 47 90 122 141'
    hit=run([root/'many','1000000'],input=probe,text=True,capture_output=True)
    assert hit.returncode==1 and int(hit.stdout.splitlines()[-2].split()[-1])>=33
