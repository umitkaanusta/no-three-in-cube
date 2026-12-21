#!/bin/bash
# t* certificates for all 19 classes of 4-layer coordinate slabs (heights up to h -> 6-h).
cd "$(dirname "$0")/../../.."
export D=build/a7/research/patterns/slab4; mkdir -p $D
one() {
  SEEDS=a7/research/shared/archive7.txt STOP=75/343 TLIMIT=1800 CERT=$D/$1.cert build/a7/research/venv/bin/python \
    a7/research/patterns/slab_tstar.py $1 20 3 > $D/$1.log 2>&1
  grep -h -E '^(CERT|TIMEOUT|RESULT)' $D/$1.log | sed "s/^/$1 /"
}
export -f one
python3 -c '
import itertools
seen=set()
for H in itertools.combinations(range(7),4):
    r=tuple(sorted(6-h for h in H)); c=min(H,r)
    if c not in seen: seen.add(c); print("".join(map(str,c)))' | xargs -P 4 -n 1 bash -c 'one "$0"'
