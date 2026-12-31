#!/bin/bash
a=$1; b=$2; s=$3; c=$4; f=deep/x_${a}_${b}_${s}
if timeout 420 ./hyb $a $b $b $s 10000 > $f.txt 2> $f.err; then echo "$a $b $s $c 10000 $(grep -c '^W' $f.txt) $(grep -o 'sec=[0-9.]*' $f.err) $(grep -o 'over=[0-9]*' $f.err)"; else echo "$a $b $s $c TIMEOUT"; fi
