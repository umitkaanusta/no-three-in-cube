"""Stratified Knuth pilot. Runs may be concatenated for the same M and J."""
from collections import defaultdict,Counter
import sys
from pathlib import Path


def report(paths):
    groups=defaultdict(list)
    inputs=set()
    for path in paths:
        lines=Path(path).read_text().splitlines()
        assert lines[-1].startswith('PROBE ')
        for line in lines[:-1]:
            tag,m,j,seed,v,b,w,*rest=line.split()
            assert tag=='P'
            inputs.add((m,j))
            groups[int(v),int(b)].append(tuple(float(x)*int(w) for x in rest))
    assert len(inputs)==1
    print('M,J',*next(iter(inputs)),'probes',sum(map(len,groups.values())))
    wins=sum(sum(r[1] for r in g)>=3*sum(r[3] for r in g) for g in groups.values())
    print('strata at least 3x faster',wins,'of',len(groups))
    for col in range(4):
        parts={key:sum(r[col] for r in rows)/len(rows) for key,rows in groups.items()}
        total=sum(parts.values())
        print(('base nodes','base time','budget nodes','budget time')[col],f'{total:.4g}')
        if col%2==0:
            continue
        by_size=Counter()
        for key,weight in parts.items():
            by_size[key[0]]+=weight/total
        print('share by size',[(v,round(s,3)) for v,s in by_size.items()])
        edge=sum(t for (v,b),t in parts.items() if v in (12,13) and b in (0,1,6))
        print('size 12/13 at heights 0,1,6 (exploratory)',round(edge/total,3))
        ranked=sorted(parts,key=parts.get,reverse=True)
        print('top three strata',[(k,round(parts[k]/total,3)) for k in ranked[:3]])
        largest=max(r[col]/len(rows) for rows in groups.values() for r in rows)
        print('largest single probe share',round(largest/total,3))


if __name__=='__main__':
    report(sys.argv[1:])
