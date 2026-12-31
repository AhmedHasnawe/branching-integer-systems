#!/bin/bash
# explore.sh MODE a b Lmax [sign] [jobs]  -- run neck.c layer by layer in parallel, then post.py
# MODE = sys (necklaces) or brute (all words). Output CSV on stdout, timing on stderr.
MODE=$1; a=$2; b=$3; Lmax=$4; sg=${5:-0}; J=${6:-4}
BIN=${NECK_BIN:-/tmp/neck}; DIR=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
s0=$(date +%s.%N)
seq "$Lmax" -1 2 | xargs -P "$J" -I{} sh -c "$BIN $MODE $a $b {} {} $sg > $tmp/L{}.out 2> $tmp/L{}.err"
s1=$(date +%s.%N)
cat $tmp/L*.out | python3 "$DIR/post.py"
awk '{for(i=1;i<=NF;i++){split($i,p,"="); if(p[1]=="nodes")n+=p[2]; if(p[1]=="leaves")l+=p[2]; if(p[1]=="sec")s+=p[2]}} END{printf "TOTAL nodes=%d leaves=%d cpu_sec=%.2f ", n,l,s}' $tmp/L*.err >&2
echo "wall_sec=$(echo "$s1 - $s0" | bc)" >&2
rm -rf $tmp
