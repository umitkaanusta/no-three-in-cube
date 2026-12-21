"""Compare special_pairs and check_special_pairs per-key counts for a six-triple family.
Usage: python3 -m a7.special_six_compare 234|023 pairs_b.log|pairs_a.log"""
import sys; from pathlib import Path; from collections import Counter
from a7.test_special_pair import counts
d=Path('build/a7/special6'); fam,log=sys.argv[1],sys.argv[2]
one=counts((d/log).read_text(),'first'); two=Counter()
for f in sorted(d.glob(f'check_{fam}.*.log')):
    for k,v in counts(f.read_text(),'second').items(): two[k]+=v
assert one==dict(two), (set(one.items())^set(two.items()))
assert not any(k[2]>=12 for k in two)
print(fam,'enumerators agree on',sum(k[3]=='t' for k in one),'keys; pairs',sum(v for k,v in one.items() if k[3]=='t'),'survivors',sum(v for k,v in one.items() if k[3]=='p'))
