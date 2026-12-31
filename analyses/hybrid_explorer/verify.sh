#!/bin/bash
# build and run every check of README section 4 (run from anywhere; the binary goes to $HYB_BIN, default /tmp/hyb,
# because some shared folders do not allow running programs)
cd "$(dirname "$0")"; export HYB_BIN=${HYB_BIN:-/tmp/hyb}
gcc -O2 -o "$HYB_BIN" hyb.c -lm || exit 1
python3 verify_r100.py
python3 verify_counts.py ../random100/random100_seed20261224.csv ../random100/random100_seed20261225_replicate.csv ../random100/random500_seed20261226.csv
python3 verify_cutoff.py
