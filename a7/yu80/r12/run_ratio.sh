#!/usr/bin/env bash
# Exhaust one gap ratio at target 75 in chunks of representatives.
# For each chunk: r12 (stage 1 + exact sections + propagation + exact
# completion) writes its starts; replay re-solves every start independently;
# the start counts must agree; the chunk file is then deleted.
# Usage: run_ratio.sh A:B [chunk] [threads]
# Resumable: chunks with a complete log line are skipped.
set -euo pipefail
R=$1; CH=${2:-16}; T=${3:-8}
B=build/a7/yu80/r12
TAG=${R/:/-}
P=$B/profiles-$TAG.txt
L=$B/ratio-$TAG.log
[ -s "$P" ] || python3 a7/yu80/r12/profiles.py "$R" > "$P"
touch "$L"
for ((a = 0; a < 1954; a += CH)); do
  b=$((a + CH)); ((b > 1954)) && b=1954
  grep -q "^CHUNK $a $b " "$L" && continue
  S=$B/chunk-$TAG-$a.txt
  END=$(RATIO=$R PROP=1 EXACT=1 COMPLETE=1 $B/r12 "$P" $a $b "$T" "$S" 2>/dev/null | tee -a $B/ratio-$TAG.found | grep '^END')
  if grep -q FOUND $B/ratio-$TAG.found 2>/dev/null; then echo "FOUND in chunk $a" | tee -a "$L"; exit 3; fi
  for ((i = 0; i < T; i++)); do RATIO=$R $B/replay replay "$P" "$S" "$T" $i > "$S.r$i" & done
  wait
  REP=$(cat "$S".r* | awk '/^FOUND/{print; f=1} /^REPLAY/{s+=$3; g+=$5; n+=$7} END{print "REPLAY starts", s, "found", g, "nodes", n}')
  rm -f "$S" "$S".r*
  passQ=$(echo "$END" | sed -E 's/.* passQ ([0-9]+).*/\1/')
  rs=$(echo "$REP" | awk '/^REPLAY/{print $3}')
  if [ "$passQ" != "$rs" ]; then echo "MISMATCH chunk $a: passQ $passQ replay $rs" | tee -a "$L"; exit 4; fi
  if echo "$REP" | grep -q '^FOUND'; then echo "$REP" | tee -a "$L"; exit 3; fi
  echo "CHUNK $a $b $END | $REP" >> "$L"
done
awk '/^CHUNK/{for(i=1;i<=NF;i++){if($i=="triples")t+=$(i+1); if($i=="passQ")q+=$(i+1); if($i=="found"&&!f1){} } n++} END{print "DONE chunks", n, "triples", t, "starts", q}' "$L" | tee -a "$L"
