---
title: 500 random systems - frozen predictions, written BEFORE drawing
written: 2026-12-24 ~20:32 UTC
---
Same sampling rule as 00_protocol_and_predictions.md (a uniform on {3,...,15} odd, b odd 1..999, gcd(a,b)=1, distinct pairs). **Seed 20261226** (new; not used before). Same exact census L <= 30.

Frozen rule (unchanged from random100_report.md): E_nat(a,b) = sum over (t,k), t+k <= 30, b | 2^k - a^t, of binom(k-1,t-1)/t * b/|D|.

Predictions:
Q1 (theorem): no native cycle at any (t,k) with b not dividing 2^k - a^t; first native layer >= L_lat. Zero violations expected.
Q2 (theorem): every system with L_lat > 30 has no native with L <= 30.
Q3 (frozen heuristic): E_nat < 0.1 -> no native with L <= 30, in at least 97% of such systems (draws 1-2: 127 of 127).
Q4 (frozen heuristic): E_nat > 1 -> at least one native with L <= 30, in at least 90% of such systems (draws 1-2: 39 of 41).
Q5: rank correlation of E_nat with native count L <= 30 between 0.65 and 0.85 (draws 1-2: 0.77, 0.74); E_all with all cycles above 0.95.
Q6: a-only keys (a, delta, band centre) and size of b each below 0.4 in absolute value against native count.
