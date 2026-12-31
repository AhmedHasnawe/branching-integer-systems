# Pure Mersenne systems with all tools (2026-12-31)
Report: mersenne_all_tools.md.
census/c_A_S.txt : hyb.c output (W a b sign t k word), b<=255 odd coprime to a; Lmax 300 (a=3) / 1000 (a>=7).
max_A_B1000000000.txt : maxtrace output (C b min max t k word-from-min), positive side, max<=1e9.
Run the scripts from inside this folder: they read `census/` and the `max_*` files here.
Build: gcc -O2 -o maxtrace maxtrace.c ; ./runmax.sh 1000000000 ; gcc -O2 -o hyb ../hybrid_explorer/hyb.c -lm
