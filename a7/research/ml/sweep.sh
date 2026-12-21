#!/bin/bash
# sweep.sh K SECS SEEDS "ENV1=.. ENV2=.." ...  : one thread per run, 8 parallel; prints success and times
K=$1; S=$2; N=$3; shift 3
B=build/a7/research/ml/ts
for cfg in "$@"; do
  res=$(for s in $(seq 1 $N); do echo $s; done | xargs -P 8 -I{} env $cfg $B 7 $K $S {} 1 | grep -o 'FOUND t=[0-9.]*' | cut -d= -f2 | sort -n | tr '\n' ' ')
  echo "[$cfg] K=$K succ=$(echo $res | wc -w | tr -d ' ')/$N times: $res"
done
