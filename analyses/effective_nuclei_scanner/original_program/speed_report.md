# Speed test: NO_MM_Nuclei_Scanner_EN.exe vs our programs (2027-01-02)

## What the exe is
PyInstaller bundle (Python 3.14 + Tkinter), SHA-256 d2dba58c…2c79. Main script `no_mm_effective_nuclei_gui_en`.
Engine "reduced-seed-deep" (h = 2, a and b odd, **positive cycles only**): for every pair (t,k) with D = 2^k - a^t > 0,
g = gcd(D,b), walk every odd u up to floor(g/(2^(k/t)-a)) for t letters (exact integers). This is the same engine as the
ChatGPT "effective nuclei scanner" already re-implemented in analyses/effective_nuclei_scanner/ (scanner_check.py).
For h > 2 it only has an exhaustive word scan ("classic", cap L = 80). No negative cycles.

## Method (COMPUTED)
The exe's own bytecode was extracted and run unchanged in CPython 3.14 on Linux (same interpreter version as the exe;
no Wine in this container). Call: `run_scan(a,b,h=2,Lmin=2,Lmax=L)`, set of primitive births (min, t, k) compared
with `hyb.c` (analyses/hybrid_explorer) sign +1 on the same system and L. One core, same machine.

| system | L | Nuclei scanner | hyb.c | cycles | same set |
|---|---|---|---|---|---|
| 3n+1 | 300 | 0.68 s | 0.004 s | 1 | yes |
| 3n+5 | 300 | 1.05 s | 0.004 s | 6 | yes |
| 3n+23 | 300 | 0.88 s | 0.005 s | 4 | yes |
| 5n+1 | 300 | 0.53 s | 0.004 s | 3 | yes |
| 5n+27 | 300 | 1.04 s | 0.011 s | 11 | yes |
| 7n+5 | 300 | 0.50 s | 0.004 s | 3 | yes |
| 7n+45 | 300 | 0.76 s | 0.008 s | 5 | yes |
| 7n+61 | 300 | 0.46 s | 0.011 s | 2 | yes |
| 15n+7 | 300 | 0.38 s | 0.006 s | 1 | yes |
| 31n+5 | 300 | 0.24 s | 0.005 s | 1 | yes |
| 127n+7 | 300 | 0.17 s | 0.005 s | 1 | yes |
| 3n+1 | 1000 | 39.2 s | 0.006 s | 1 | yes |
| 5n+27 | 1000 | 60.1 s | 0.084 s | 11 | yes |
| 7n+5 | 1000 | 30.0 s | 0.036 s | 3 | yes |
| 7n+45 | 1000 | 45.2 s | 0.30 s | 5 | yes |
| 7n+61 | 1000 | 30.1 s | 0.39 s | 2 | yes |
| 3n+1 | 2000 | 598 s | 0.006 s | 1 | yes |
hyb.c further: 3n+1 L = 10000 in 0.04 s; 5n+27 L = 2000 in 1.7 s; 7n+5 L = 2174 in 3.8 s.

## Reading
- Results: identical on all 17 runs (every positive cycle, native and inherited).
- Speed: hyb.c is 40x to 100,000x faster. The gap grows with L: the scanner's time grows about L^3.4
  (one walk per pair (t,k), about L^2/2 pairs), hyb.c grows slowly (one shared tree, each start walked once).
- Part of the gap is Python vs C (about 30-50x); the rest is the algorithm (per-pair repeat vs shared tree).
- The scanner is positive-only and h = 2 only for deep scans; hyb.c does both signs and many b in one run.
  For SPM systems MersenneScanner's peak tracer covers every length for cycles with max <= B (a different guarantee).
- The scanner's merits: readable per-word report (families G_Q, L_Q, C-defect, channel label) and an exact integer bound.
