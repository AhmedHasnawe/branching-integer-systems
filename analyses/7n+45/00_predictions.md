---
title: 7n+45 - predictions written BEFORE any orbit or word search
written: 2026-12-25T21:39Z
---
# Why 7n+45
Chosen before any cycle search, from the equations only: a = 7 (supercritical, a > 4, prime, Mersenne a = 2^3-1),
b = 45 = 3^2 * 5 composite with six divisors 1, 3, 5, 9, 15, 45, so 7n+45 inherits from six systems at once,
among them the root 7n+1 (never studied) and 7n+5 (studied: period-11 cycle at L = 42). Also a-2 = 5 divides b,
so the 2-adic fixed point of the letter 1, x* = -b/(a-2) = -9, is an integer. No other system studied so far had this.

# Predictions (from the equations; the counts use expectation_counts.py, no orbit was followed)
P1 (proved). Every cycle of 7n+d, d | 45, appears in 7n+45 multiplied by 45/d (Inherited). Native cycles have support exactly 45.
P2 (proved). a = 7 > h^2 = 4: supercritical; kappa0 = log2 7 = 2.8074; mean drift +0.807 bits per step.
P3 (proved). Fixed points x = 45/(2^q - 7): q = 1,2,3,4 give -9, -15, 45, 5. None is Native
   (2^q - 7 = +-45 impossible): 45 <- 1 of 7n+1, 5 <- 1 of 7n+9, -9 <- -1 of 7n+5, -15 <- -1 of 7n+3.
P4 (proved). Birth lattice: a Native cycle at (t,k) needs 45 | 2^k - 7^t, i.e. t = k (mod 12) and t even.
   Hence every Native cycle has L = 0 (mod 4); the earliest possible positive Native is (t,k) = (2,14), L = 16;
   the earliest possible negative Native is (8,20), L = 28 (t = k gives only the rumination 1^t).
P5 (proved). Block law: runs of the letter 1 are read from r = v2(5x+45) = v2(x+9). Because x* = -9 is a real
   cycle (fixed point), long runs of 1s happen only near -9 in the 2-adic sense; a positive cycle element x with a run
   of length r satisfies x = -9 (mod 2^r).
P6 (proved, T1 of the saw-knot note). No positive cycle has a rotation in the official upper channel (a >= 5).
P7 (proved). Minimum bound m <= 45/(2^(k/t) - 7); the search to L = 1000 is complete with the hybrid explorer.
P8 (heuristic count). Native expectation: positive 0.475 (0.42 in L 13-42), negative 0.18. Prediction: 7n+45 has
   at most one Native cycle, most likely positive, in L 16-44; very likely none negative.
P9 (heuristic count). All cycles of 7n+45 = Native cycles of the six divisor systems: expected about 9 positive and
   10 negative (these sums include t = 1 words that P3 settles exactly). Prediction: 12 to 25 cycles in total,
   at least 4 of them fixed points (P3), and the 7n+5 cycles x 9 (including 27 x 9 = 243 at L = 42).
P10 (heuristic count). Births after L = 100: total expectation over all divisors about 0.04; after L = 300 below 0.001.
   Prediction: last birth layer of 7n+45 (all cycles) <= 50 and no cycle in 100 < L <= 1000.
P11 (saw-knot, proved T2). Any late birth (L > 30) sits in the wedge: eps/t = (k - t log2 7)/t below about 0.05.
P12 (structure). Native cycles of 7n+45 (if any) are Atomic, because a Composite needs blocks with support < 45,
   i.e. a split into cycles of the divisor systems; we predict at least half of Natives are Atomic.
