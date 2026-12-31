#!/bin/bash
a=$1; b=$2; s=$3; c=$4; f=deep/r_${a}_${b}_${s}
for L in 10000 3000 1000; do
  if timeout 300 ./hyb $a $b $b $s $L > $f.txt 2> $f.err; then echo "$a $b $s $c $L $(grep -c '^W' $f.txt) $(grep -o 'sec=[0-9.]*' $f.err) $(grep -o 'over=[0-9]*' $f.err)"; exit; fi
done
echo "$a $b $s $c FAIL"
