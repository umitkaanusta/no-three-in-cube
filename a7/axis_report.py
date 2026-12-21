"""Aggregate the three-axis pilot. Inputs and timings are samples."""
from pathlib import Path
from collections import Counter
from a7.budget_report import report
root=Path("build/a7/switch")
for j in [1,0]:
    for depth in [1,2]:
        rows=[l.split() for f in root.glob(f"a*-{j}") if f.name.startswith(('a89','a97','a101'))
              for l in f.read_text().splitlines() if int(l.split()[1])==depth]
        axes=[sum(int(r[k]) for r in rows) for k in [3,5,7]]
        print("snapshots J depth count X Y Z minimum",j,depth,len(rows),*axes,
              sum(min(map(int,r[3::2])) for r in rows))
for mode in ['raw','norm','parallel','both']:
    c=Counter()
    for line in (root/f'control-{mode}').read_text().splitlines():
        if line.startswith('5 DONE'):
            r=line.split()
            c[int(r[2])]+=int(r[5])
        elif line.startswith('TRACE'):
            c[line.split()[1]]+=1
    print(mode,c)
    report([root/f'{mode}-{s}-1' for s in (89,97,101)])
