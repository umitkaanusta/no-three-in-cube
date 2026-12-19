"""Audit logged shells using only the x, y, z masks and integer triples."""
from collections import Counter
from itertools import combinations,product
from a7.test_shell import cases,root
from verify import collinear

def audit():
    counts=Counter()
    totals=Counter()
    for case in cases():
        name='aligned.log' if case==(2,2,2,0) else 'run'+''.join(map(str,case))
        lines=(root/name).read_text().splitlines()
        assert 'LIMIT' not in lines
        sizes=list(map(int,lines[0].split()))
        fields=lines[-1].split()
        assert fields[0]=='nodes' and int(fields[1])==sizes[0]*sizes[1]
        assert int(fields[14])==len(lines)-2
        for i,v in enumerate(fields[1:15],2):
            totals[i]+=int(v)
        totals['seconds']+=float(fields[-1])
        high=[(0,6,1,5,h) for h in case[:3]]
        for row in lines[1:-1]:
            label,*values=row.split()
            assert label=='MATCH' and len(values)==15
            s=[]
            for p in product(range(7),repeat=3):
                bits=set()
                for d in range(3):
                    if p[d] in high[d]:
                        m=int(values[5*d+high[d].index(p[d])])
                        bits.add(m>>(7*p[(d+1)%3]+p[(d+2)%3])&1)
                assert len(bits)<=1
                if bits=={1}:
                    s.append(p)
            assert all(sum(p[d]==h for p in s)==11 for d in range(3) for h in high[d])
            # One triple is sufficient to reject every completion.
            assert any(collinear(*t) for t in combinations(s,3))
            counts[len(s)]+=1
    print(totals,counts)
    assert sum(counts.values())==totals[15]

if __name__=='__main__':
    audit()
