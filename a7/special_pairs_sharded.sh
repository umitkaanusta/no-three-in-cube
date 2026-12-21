#!/bin/bash
# Run special_pairs over an H list in N shards (round robin by H type).
# Usage: bash a7/special_pairs_sharded.sh TABLE HLIST OUTDIR [N=12]
# Writes OUTDIR/pairs.<k>.log, OUTDIR/surv.<k>; then OUTDIR/surv.txt and OUTDIR/pairs.log.
t=$1; h=$2; o=$3; n=${4:-12}; b=build/a7/special
mkdir -p $o; start=$(date +%s)
for k in $(seq 0 $((n-1))); do
  awk -v k=$k -v n=$n 'NR>1 && (NR-2)%n==k' $h > $o/H.body.$k
  (wc -l < $o/H.body.$k; cat $o/H.body.$k) > $o/H.$k
  $b/special_pairs $t $o/surv.$k < $o/H.$k > $o/pairs.$k.log &
done
wait
cat $o/surv.[0-9]* > $o/surv.txt
cat $o/pairs.[0-9]*.log | grep '^H' > $o/pairs.log
echo "shards $n wall $(( $(date +%s) - start )) s; survivors $(wc -l < $o/surv.txt)"
grep '^H' $o/pairs.log | awk '{split($7,a,"=");split($8,b,"=");P+=a[2];S+=b[2]} END{print "pairs",P,"pass",S}'
