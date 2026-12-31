# Scan effort of the cycle-search methods (2026-12-28)

Positive cycles, all cycles (native and inherited), complete in L <= Lmax unless marked.
Units: words = words (t,k) that a word method must test; steps = odd steps walked by a start-value method.
"Divisor-first" for TOTAL sterility must cover every divisor beta of b, beta = 1 included.

| system | Lmax | all words | divisor-first words (share) | cyc: starts / steps (overflowed walks) | hyb: tree nodes / walks / steps | hyb steps / all words |
|---|---|---|---|---|---|---|
| 13n+1 | 40 | 1.17e+07 | 1.74e+06 (0.15) | 4 / 48 | 4 / 4 / 25 | 2.1e-06 |
| 13n+1 | 100 | 8.72e+18 | 4.01e+18 (0.46) | 10 / 267 | 16 / 8 / 121 | 1.4e-17 |
| 13n+1 | 300 | 3.69e+58 | 2.28e+58 (0.62) | 40 / 2,484 (34 overflow: incomplete) | 60 / 35 / 1,821 | 4.9e-56 |
| 13n+1 | 1000 | 1.01e+198 | 9.70e+197 (0.96) | 1,182 / 64,525 (983 overflow: incomplete) | 1,768 / 1,008 / 197,755 | 2.0e-193 |
| 17n+1 | 40 | 4.67e+06 | 4.19e+05 (0.09) | 1 / 13 | 1 / 1 / 7 | 1.5e-06 |
| 17n+1 | 100 | 1.82e+18 | 4.19e+17 (0.23) | 12 / 357 | 16 / 11 / 98 | 5.4e-17 |
| 17n+1 | 300 | 6.32e+56 | 2.62e+56 (0.41) | 156 / 7,935 (144 overflow: incomplete) | 245 / 146 / 7,563 | 1.2e-53 |
| 17n+1 | 1000 | 3.48e+192 | 3.23e+192 (0.93) | 1,075 / 52,576 (984 overflow: incomplete) | 1,912 / 994 / 159,332 | 4.6e-188 |
| 17n+251 | 40 | 4.67e+06 | 4.19e+05 (0.09) | 178 / 2,341 | 244 / 160 / 465 | 1.0e-04 |
| 17n+251 | 100 | 1.82e+18 | 4.19e+17 (0.23) | 2,905 / 91,294 (3 overflow: incomplete) | 3,804 / 2,671 / 16,845 | 9.2e-15 |
| 17n+251 | 300 | 6.32e+56 | 2.62e+56 (0.41) | 39,083 / 1,815,095 (35,672 overflow: incomplete) | 60,223 / 35,837 / 1,740,568 | 2.8e-51 |
| 17n+251 | 1000 | 3.48e+192 | 3.23e+192 (0.93) | 269,758 / 12,202,979 (246,204 overflow: incomplete) | 480,192 / 246,745 / 38,884,780 | 1.1e-185 |
| 65n+7 | 40 | 2.38e+05 | 0.00e+00 (0) | 1 / 13 | 1 / 0 / 0 | 0.0e+00 |
| 65n+7 | 100 | 2.40e+15 | 7.82e+14 (0.33) | 2 / 59 (2 overflow: incomplete) | 2 / 2 / 27 | 1.1e-14 |
| 65n+7 | 300 | 3.75e+48 | 1.40e+48 (0.37) | 53 / 1,518 (52 overflow: incomplete) | 64 / 53 / 2,027 | 5.4e-46 |
| 65n+7 | 1000 | 3.89e+165 | 2.97e+165 (0.76) | 3,778 / 102,303 (3,712 overflow: incomplete) | 4,039 / 3,719 / 475,151 | 1.2e-160 |
| 41n+1 | 40 | 7.58e+05 | 0.00e+00 (0) | 1 / 16 | 1 / 0 / 0 | 0.0e+00 |
| 41n+1 | 100 | 1.66e+16 | 8.87e+12 (0.00054) | 3 / 100 (2 overflow: incomplete) | 4 / 3 / 31 | 1.9e-15 |
| 41n+1 | 300 | 2.34e+51 | 1.31e+51 (0.56) | 13 / 458 (13 overflow: incomplete) | 16 / 12 / 476 | 2.0e-49 |
| 41n+1 | 1000 | 2.38e+174 | 1.59e+174 (0.67) | 269 / 8,806 (258 overflow: incomplete) | 501 / 260 / 37,842 | 1.6e-170 |

## What each method scans in a system an+b (positive sign, depth L)
- All words: every word with q_i >= 1 and a^t < 2^k, t+k <= L; for each, test whether beta(w) divides b.
- Divisor-first (inv.c): only pairs (t,k) where some divisor beta of b divides D and k <= t log2(a+beta); all words of those pairs.
- cyc.c (minimum bound): every odd start x <= M (M from the window of every pair), coprime to a, walked until it returns, drops below x, or passes L. 128-bit numbers: walks that exceed 2^120 are abandoned (overflow), so it is incomplete for L >= 100 here.
- hyb.c (minimum bound + word tree): the same starts, grouped by residue class of their first letters; whole classes are cut when no cycle can have its minimum there; exact multi-limb walks (complete).

## Findings (COMPUTED)
- Divisor-first barely cuts words for TOTAL sterility: beta = 1 must be included and its window keeps the heaviest pairs (just above k = t log2 a), so the kept share rises with depth (17n+251: 0.09 at L=40, 0.41 at L=300, 0.93 at L=1000). Its large cuts (1e-3..1e-6) apply only to the native question for one large beta.
- Start-value methods are astronomically cheaper than any word method: at L=300, 17n+251 needs 1.74M hyb steps against 6.3e56 words (ratio 3e-51); at L=1000, 39M steps against 3.5e192 words.
- hyb vs cyc on one system: similar number of starts (hyb walks 0.9 of cyc starts at L=300 for 17n+251); hyb's gains are exactness (no overflow) and the shared tree when many b are scanned at once.
- Between systems: the effort is set by the minimum bound, i.e. by b and by how close k/t can get to log2 a; 41n+1 and 65n+7 are cheapest, 17n+251 (large b) is the most expensive.
