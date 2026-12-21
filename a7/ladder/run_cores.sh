#!/bin/bash
# Core pilot. Needs build/a7/ladder/x40-* from control5.sh for the side-five check.
cd "$(dirname "$0")/../.." || exit 1
d=build/a7/ladder
clang++ -std=c++17 -O3 -mcpu=native -pthread -w a7/ladder/cores.cpp -o $d/c7 || exit 1
clang++ -std=c++17 -O3 -mcpu=native -pthread -w -DN=5 a7/ladder/cores.cpp -o $d/c5 || exit 1
cat $d/x40-* | sort -u > $d/sets40.txt
for w in 24 25 26; do K=40 MX=10 $d/c5 $w 20 8 1 $d/sets40.txt; done
for w in 33 34 35 36; do $d/c7 $w 75 8 2; done
echo "ORDERS=30"; ORDERS=30 $d/c7 33 75 8 3
