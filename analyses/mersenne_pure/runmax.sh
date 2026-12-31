#!/bin/bash
# all pure Mersenne systems a in {3,7,15,31,63,127}, b odd <=255, gcd(a,b)=1, max <= B
B=$1
for a in ${AS:-7 15 31 63 127}; do
 out=max_${a}_B$B.txt; : > $out
 for b in $(seq 1 2 255); do
  g=$(python3 -c "import math;print(math.gcd($a,$b))"); [ $g = 1 ] || continue
  ./maxtrace $a $b $B >> $out 2>>max_err_B$B.txt
 done
 echo "a=$a done $(date +%T) cycles $(wc -l < $out)"
done
