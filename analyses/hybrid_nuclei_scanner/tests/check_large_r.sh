#!/bin/bash
r=$1; L=$2; a=$(python3 -c "print(2**$r-1)"); tot=0; bad=0; cyc=0; err=0
for b in $(python3 -c "import math;print(' '.join(str(b) for b in range(1,400,2) if math.gcd(b,2**$r-1)==1][:40]))" 2>/dev/null || python3 -c "import math;print(' '.join([str(b) for b in range(1,400,2) if math.gcd(b,2**$r-1)==1][:40]))"); do for s in 1 -1; do
  timeout 100 /tmp/hyb33 $a $b $b $s $L >/tmp/ver/h_$r 2>/tmp/ver/e_$r; rc=$?; [ $rc != 0 ] && { err=$((err+1)); echo "r=$r b=$b s=$s rc=$rc $(tail -1 /tmp/ver/e_$r)"; }
  sort /tmp/ver/h_$r > /tmp/ver/hs_$r; python3 /tmp/ver/brute.py $a $b $s $L | sort > /tmp/ver/p_$r
  d=$(diff /tmp/ver/hs_$r /tmp/ver/p_$r|wc -l); tot=$((tot+1)); [ $d != 0 ] && bad=$((bad+1)); cyc=$((cyc+$(wc -l </tmp/ver/p_$r)))
done; done; echo "r=$r a=$a L=$L runs=$tot mismatches=$bad engine_errors=$err cycles=$cyc"
