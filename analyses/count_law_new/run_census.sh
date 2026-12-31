#!/bin/bash
# runs hyb (native mode, L<=300) for every family; output W-lines per family/sign
cd "$(dirname "$0")"; H=${HYB_BIN:-/tmp/hyb}   # build: gcc -O2 -o /tmp/hyb ../hybrid_explorer/hyb.c -lm
run(){ $H $1 $2 $3 $4 300 native > census/c_a$1_s$4.txt 2> census/c_a$1_s$4.err; }
export -f run; export H
{ echo "3 1001 2999"; echo "5 1001 1999"; for a in $(seq 17 2 65); do echo "$a 1 999"; done; } | while read a lo hi; do for s in 1 -1; do echo "$a $lo $hi $s"; done; done | xargs -P 4 -L 1 bash -c 'run $0 $1 $2 $3'
