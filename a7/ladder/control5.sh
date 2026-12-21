#!/bin/bash
# Exact side-five control: no 41, and all 4,898 sets of 40, over every rung.
# Then the sampler on the same rungs, to compare with the exact totals.
cd "$(dirname "$0")/../.." || exit 1
d=build/a7/ladder; mkdir -p $d; export MX=10
clang++ -std=c++17 -O3 -mcpu=native -pthread -DN=5 a7/ladder/ladder.cpp -o $d/l5 || exit 1
for k in 41 40; do
  rm -f $d/x$k-*
  for w in $(seq 20 30); do echo "K=$k W=$w $(K=$k OUT=$d/x$k-$w $d/l5 exact $w 8 | tail -1)"; done
  echo "K=$k distinct sets over all rungs: $(cat $d/x$k-* | sort -u | wc -l)"
done
for w in $(seq 24 30); do echo "K=41 $(K=41 $d/l5 sample $w 6 8 1 | tail -1)"; done
