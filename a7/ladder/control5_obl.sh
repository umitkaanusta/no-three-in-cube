#!/bin/bash
# Side-five exact control with oblique plane bounds: no 41, all 4,898 sets of 40.
cd "$(dirname "$0")/../.." || exit 1
d=build/a7/ladder; export MX=10 OBL=${OBL:-2}
for k in 41 40; do
  rm -f $d/o$k-*
  for w in $(seq 20 30); do echo "OBL=$OBL K=$k W=$w $(K=$k OUT=$d/o$k-$w $d/l5 exact $w 8 | tail -1)"; done
  echo "OBL=$OBL K=$k distinct sets over all rungs: $(cat $d/o$k-* | sort -u | wc -l)"
done
