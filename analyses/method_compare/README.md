# Method comparison: speed of finding cycles in one system an+b (2026-12-28)

`MethodCompare.exe` (Windows 10/11, Arabic window). Only the source is in this repository; `source/build.sh` builds the program. One system an+b, any of the three methods ticked
(one, two or all three), positive and/or negative cycles, all cycles or native only.
The methods run one after another on one core, so their times are comparable.

| method (window name) | source | what it reads | exact? |
|---|---|---|---|
| hybrid (الهجين) | hyb.c, engine unchanged (`hengine.hpp`) | tree nodes, walked starts, steps | exact big integers, complete |
| minimum (أصغر عنصر) | cutoff_layer/cyc.c | every odd start x <= M, steps | 128-bit; walks passing 2^120 are abandoned and counted, the run is then marked incomplete |
| divisor-first (القاسم أولًا) | sterility/inverse/inv.c | pairs (t,k) kept by lattice + window, then every word of them | exact, complete; cost grows like 2^L |

Changes against the original programs (same results, checked):
- minimum: M is the bound of hyb (best k per t, k >= t) instead of a loop over all (t,k); same M up to the looser k >= 1 of cyc.c.
- divisor-first: targets = every divisor of b (all cycles) or b (native); 64-bit arithmetic while |D| < 2^56;
  a word is tested with gcd only after one of D/beta divides C (gcd(D,C) = D/beta is needed). Speed went from about 8 to about 70 million words per second.
- cycles are compared by their smallest element (signed) after the clock stops; labelling is not timed.

Window: a, b, max L, sign, all/native, fertile examples (5n+27, 3n+5, 3n+23, 7n+45, 7n+5, 11n+7, 5n+13, 17n+251, and 5n+27 at L = 1000 without divisor-first).
Before start: estimated words for divisor-first and starts for minimum; a warning if divisor-first will be long; a warning if the
system is surely sterile to L (no pair (t,k) passes the divisor sieve, L <= 300). Table 1: time, what was scanned, steps, cycles, state per method and sign.
Table 2: every cycle with a mark per method (found / missing / not run). Verdict line: fertile or sterile in range, agreement of the complete methods, ranking by time. CSV saves both tables.
Command line: `MethodCompare.exe --cli a b L sign native methods out.csv` (e.g. `--cli 5 27 44 0 0 111 out.csv`).

## Checks (COMPUTED)
- 40 random systems (a from 3..99, b < 1000, L = 36, both signs, native or all at random): 84 cycles, all three methods found the same ones, 0 incomplete runs.
- 5n+27, 3n+5, 3n+23, 7n+45, 17n+251, 11n+7 at L = 40: same cycles in all three methods.
- 5n+27 L = 1000, 3n+5 L = 1000, 17n+251 L = 300: hybrid gives the counts of the earlier reports (11 + 3 cycles; 6 + 3; 0 + 1; 17n+251 node and walk counts equal to sterility/effort).
- Tested under Wine with the GUI and the command line; not run on real Windows. Unsigned, so SmartScreen may ask to confirm.

## Example times (Wine, one core)
| system | L | hybrid | minimum | divisor-first |
|---|---|---|---|---|
| 5n+27 | 44 | 0.15 ms | 0.07 ms | 12.3 s (828 million words) |
| 5n+27 | 1000 | 0.31 s | 0.56 s, incomplete (108,772 walks over 2^120) | not reachable |
| 17n+251 | 300 | 35 ms | 34 ms, incomplete (53,723 walks over 2^120) | not reachable |
