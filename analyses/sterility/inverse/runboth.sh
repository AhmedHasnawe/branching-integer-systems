#!/bin/bash
./inv $1 $2 $3 $4 $5 > invout/i_$1_$4_$5.txt 2> invout/i_$1_$4_$5.err
./hyb $1 $2 $3 $4 $5 native > invout/h_$1_$4_$5.txt 2> invout/h_$1_$4_$5.err
