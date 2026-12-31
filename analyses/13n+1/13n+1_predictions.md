---
title: 13n+1 - predictions written BEFORE any orbit or word census
written: 2026-12-24 ~20:10 UTC (before census code was run)
---
# 13n+1: predictions from the equations only

Choice: 13n+1 (a=13, b=1, h=2). Not in the handoff bundle (no "13n+" string anywhere in the bundle) and not in this project's analyses.
Every number below comes from evaluating formulas (method_5n1.tex steps 1-8), not from following orbits.

| # | Item | Prediction | Source |
|---|------|-----------|--------|
| P1 | Root | b=1, own root; children 13n+c, gcd(c,26)=1, inherit every father cycle times c | Inheritance prop. |
| P2 | Regime | a=13 > h^2=4: supercritical; kappa0=log2 13=3.70044; drift +1.70 bits/step (almost every orbit diverges) | Step 2 |
| P3 | Fixed points (t=1) | none: x(2^q-13)=1 needs 2^q-13=+-1 | exact |
| P4 | Grade one | no cycle at all (positive or negative) for r<=3000 (exact, beta from C); Legendre/convergent argument should extend to r<=1e30 | Gcd identity D+(13^r-2^r)=2^r(2^v-1), dual form with congruence mod 11 |
| P5 | Block law | runs of 1 are read from r=v2(11x+1); fixed point x*=-1/11 | Block law |
| P6 | Positive cycles: kappa | log2 13 < kappa <= log2 13 + log2(1+1/(13 xmin)) | product identity |
| P7 | Band | lower edge (1+k0)/(k0-1)=1.741; max-entropy centre k0(1+k0)/(k0-1)=6.441; upper edge at mu=2: 3(1+k0)=14.10 | band theorem |
| P8 | Entropy deficit | delta(k0)=0.1582 bits/division (vs 0.050 for 3n+1, 0.0139 for 5n+1) on the whole positive-cycle region | entropy prop. |
| P9 | Heuristic expected cycle words (all words) | positive 0.548, negative 0.715 (converged by L~50) | sum binom(k-1,t-1)/(t|D|) |
| P10 | Same after removing t=1 (decided exactly, P3) | positive ~0.21, negative ~0.31 | P9 minus L=5 / L=2,3,4 terms |
| P11 | Where they would be born | positive weight at L=6,10,19; negative weight at L=8,9,14 | P9 by layer |
| P12 | Overall | most likely 13n+1 has NO cycle at all, positive or negative; children 13n+c should still have native cycles (chance per word ~c/D), concentrated near L/m~6.44 | P8-P10, inheritance |
