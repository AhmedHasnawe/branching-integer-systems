# Large-scale validation of the divisor-first method (2026-12-28)

Labels: PROVED, COMPUTED (complete in the stated range).

## Method tested (`inv.c`, written independently of hyb.c)
For each pair (t,k): keep it only if some target b passes the lattice (b | 2^k - a^t) and the window
(positive: a^t < 2^k <= (a+b)^t; negative: 2^k < a^t, and 2^k >= (a-b)^t when b < a) -- both PROVED.
Then enumerate every word of the kept pair, compute C mod |D| and the support beta = |D|/gcd(|D|,C);
a word with beta = target b is a native cycle of an+b. Compared cycle by cycle (word up to rotation) with hyb.c
(minimum-bound search, native mode) at the same Lmax.

## Results (COMPUTED)
| test | systems (system x sign) | Lmax | cycles divisor-first | cycles hyb / census | mismatches |
|---|---|---|---|---|---|
| 1. all census cycles inside lattice+window | 20,268 | 300 | - | 5,010 | 0 |
| 2. a = 17..65, b <= 999 | 20,268 | 44 (+), 40 (-; 38 for 65-) | 988 | 988 | 0 |
| 3a. NEW a = 7,9,11,13,15, 67..99, b <= 999 | 17,614 | 40 (a<=15), 44 (+), 36 (-) | 1,281 | 1,281 | 0 |
| 3b. a = 3 (b 1001..2999), a = 5 (b 1001..1999) | 2,134 | 30 / 32 | 1,194 | 1,194 (= census) | 0 |

Total: 40,016 system-sign cases, 3,463 native cycles found by both methods, 0 mismatches.
Lattice+window kept 10,886 of 18,799 pairs (58%) in tests 2-3a (counted over the whole b range; for a single b the
cut is much larger, e.g. a=17, beta=999 keeps 9,168 of 2,953,552 pairs for t <= 1000).

## Sieve on the new systems (COMPUTED, same Lmax)
17,614 cases: 590 native, 3,207 fertile only by inheritance, 13,817 totally sterile. Universal fertility (G = {1})
appears exactly where t=1 gives |D| = 1: 7+ (8-7), 15+ (16-15), 9- (9-8); as PROVED. Per system: `new_systems_sieve.csv`.

## Limit
Both methods are exhaustive only up to Lmax. Word enumeration grows like 2^L, so the divisor-first method is a
checker, not a faster search, at large L; its gain is the lattice cut for a single large b.
Files: `inv.c`, `runboth.sh`, `new_systems_sieve.csv`.
