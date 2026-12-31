#!/bin/bash
a=$1; b=$2; s=$3; c=$4; f=deep/q_${a}_${b}_${s}
if timeout 600 ./hyb $a $b $b $s 3000 > $f.txt 2> $f.err; then echo "$a $b $s $c 3000 $(grep -c '^W' $f.txt) $(grep -o 'sec=[0-9.]*' $f.err) $(grep -o 'over=[0-9]*' $f.err)"; else echo "$a $b $s $c FAIL"; fi
