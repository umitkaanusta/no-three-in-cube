d=build/a7/special6; b=build/a7/special
# check_special_pairs on both A+1 families (12 shards each). Usage: bash a7/special_six_run.sh
start=$(date +%s)
for fam in 234 023; do
  for k in $(seq 0 11); do
    awk -v k=$k 'NR>1 && (NR-2)%12==k' $b/F.txt > $d/F.body.$k
    (wc -l < $d/F.body.$k; cat $d/F.body.$k) > $d/F.$k
    $b/check_special_pairs $d/table2_$fam.in $d/F.$k $d/surv2_$fam.$k > $d/check_$fam.$k.log 2>/dev/null &
  done
  wait
  cat $d/surv2_$fam.* > $d/surv2_$fam.txt
  echo $fam done $(( $(date +%s) - start ))
done
