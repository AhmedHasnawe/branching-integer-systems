---
title: "13n+1: predictions from the equations against exhaustive computation"
date: 2026-12-24
---

# 13n+1: predictions from the equations against exhaustive computation

**System.** 13n+1 on odd integers, accelerated map T(x) = (13x+1)/2^q. It is a root (b = 1). It does not appear anywhere in the handoff bundle (no string "13n+" in it) or in this project's earlier analyses (3n+1, 5n+1, 5n+27).

**Protocol.** The predictions were written to `13n+1_predictions.md` before any orbit was followed or any word was enumerated. They use only the eight-step method (method_5n1.tex). The computation came second. Each item is then marked **match**, **partial** or **not testable**.

**Status labels.** Proved = proof given (here or in method_5n1.tex, which covers every an+b). Computed = complete within the stated range. Heuristic = probabilistic, not a proof.

## 1. Result in one line

**12 predictions: 10 match, 1 partial, 1 not testable. None failed.** The main prediction, that 13n+1 most likely has no cycle at all, holds. Under the minimum-bound argument (Section 3), the computation proves it for every layer L ≤ 10,000, for positive and for negative cycles.

## 2. Item-by-item comparison

| # | Item | Predicted (from equations) | Computed | Verdict |
|---|------|---------------------------|----------|---------|
| P1 | Root and inheritance | own root; children 13n+c inherit father cycles × c | father has no cycle, so nothing is inherited. The 119 child cycles found are all native or come from other children | match (vacuous for the father) |
| P2 | Regime, drift, letter law | supercritical (13 > 4); κ0 = 3.70044; drift +1.700 bits/step; P(q=j) = 2^-j | mean growth 1.70000 bits/step over 10,000 starts × 200 steps (min 1.34, so no start decreased); P(q=1..6) = 0.4996, 0.2502, 0.1252, 0.0624, 0.0313, 0.0156; mean q = 2.0004 | match |
| P3 | Fixed points (t = 1) | none: 2^q − 13 = ±1 has no solution | none (also no word of length 1 with support 1 in the census) | match (exact) |
| P4 | Grade one | no cycle, positive or negative | exact for r ≤ 3000 (support from C); for 3000 < r ≤ 10^30, all 47 convergent denominators of log2 13 have ‖r log2 13‖ ≥ 5.37·10^-31, far above 4·2^-r | match (Proved for r ≤ 10^30) |
| P5 | Block law with x* = −1/11 | runs of 1 read from r = v2(11x+c); Σ v2(11x+c) over a cycle = Σ r_i(r_i+1)/2 | identity holds exactly for all 119 native child cycles | match |
| P6 | Slope window | positive cycles have κ > log2 13 | every child cycle has κ ≥ 3.75 > 3.70 | match |
| P7 | Grade–layer band | lower edge 1.741; max-entropy centre 6.441; upper edge 14.10 at μ = 2 | both edges hold for all 119 cycles. Grade ≥ 3: per-grade mean L/m between 5.67 and 6.20 (overall medians 5.0–6.7). But μ = mean v2(11x+c) is **1.19**, not 2 | **partial**: the centre is within about 7–10 %, the μ assumption is wrong |
| P8 | Entropy deficit | δ(κ0) = 0.1582 bits/division (3n+1: 0.050; 5n+1: 0.0139) | finite size (log2 C(k−1,t−1) − log2 D)/k = −0.1734, −0.1625, −0.1592, −0.1585 at t = 100, 400, 1600, 6400 | match |
| P9 | Heuristic cycle words (all t) | positive 0.548, negative 0.715 | t = 1 decided exactly (P3); see P10 | (absorbed in P10) |
| P10 | Heuristic after removing t = 1 | positive ≈ 0.21, negative ≈ 0.31, so 0 cycles is the most likely outcome (Poisson P(0) ≈ 0.6) | **0 positive and 0 negative cycles for L ≤ 10,000** | match |
| P11 | Birth layers | if a cycle existed: positive near L = 6, 10, 19; negative near L = 8, 9, 14 | no cycle, so nothing to place | not testable |
| P12 | Overall picture | no father cycle; children still have native cycles near L/m ≈ 6.4 | father: none. Children (c ≤ 3000): 119 native cycles, grades 1–9 | match |

## 3. The decisive computation: no cycle of 13n+1 with L ≤ 10,000

**Bound (Proved).** For a positive cycle with t letters and k divisions, multiplying 2^q_i = (13x_i+1)/x_{i+1} around the cycle gives 2^k/13^t = Π(1 + 1/(13x_i)) ≤ (1 + 1/(13 x_min))^t, so

x_min ≤ X(t,k) = 1 / (13((2^k/13^t)^{1/t} − 1)).

For a negative cycle (y = −x > 0) the same product gives y_min ≤ 1 / (13(1 − (2^k/13^t)^{1/t})).

**Size of the bounds (Computed).** Over all (t,k) with L = t+k ≤ 10,000, X never exceeds 136,925 for positive cycles (pair (227, 840), L = 1067, and its multiples) or 83,111 for negative cycles (pair (t,k) with L = 9650). For k outside {⌊tκ0⌋, ⌊tκ0⌋+1} the bound is at most 228.

**Search (Computed).** Every odd start x0 up to its bound was followed under 13n+1 until the orbit fell below x0 (so x0 is not the minimum), returned to x0 (a cycle), or passed the largest layer of any (t,k) whose bound admits x0. In addition, every |x0| ≤ 3001 was followed to the full layer 10,000, which covers every k. That makes 183 million positive steps and 112 million negative steps, with exact integer arithmetic. **No return was found.**

**Conclusion (Computed, complete in its range).** 13n+1 has no cycle, positive or negative, of layer L ≤ 10,000. Unlike 3n+1 (cycle 1 and negatives −1, −5, −17) and 5n+1 (1, 13, 17, −1), the root 13n+1 has no cycle in this range.

**Word census (Computed).** All primitive cyclic words with L ≤ 30 were also enumerated (D > 0 and D < 0, about 172,000 words in all). No word has support 1. The smallest positive supports by grade are 3 (word (4), L = 5), 9 ((1,3,8), L = 15), 211, 337, 899, 6119. Only 10 values ≤ 200 occur as positive supports at L ≤ 30 (3, 9, 19, 29, 49, 51, 57, 87, 115, 187). For 5n+1 the corresponding list had 23 values ≤ 100. This sparseness is what a deficit of 0.158 bits/division predicts.

## 4. Children 13n+c

For each odd c ≤ 3000 with 13 ∤ c, all odd starts < 1500 were followed (orbits cut at 2^90 or 4000 steps). Kept: cycles whose word has support exactly c (native). **119 native cycles** (Computed; not complete, since the cut-offs can miss cycles).

| grade m | cycles | mean L/m | min | max | mean κ | centre at own κ | mean μ |
|---|---|---|---|---|---|---|---|
| 1 | 16 | 11.19 | 5.00 | 20.00 | 6.25 | 8.63 | 1.34 |
| 2 | 33 | 7.47 | 5.00 | 10.00 | 4.63 | 7.18 | 1.22 |
| 3 | 37 | 6.15 | 5.00 | 10.67 | 4.03 | 6.69 | 1.17 |
| 4–5 | 27 | 5.67 | 4.75 | 7.50 | 4.09 | 6.74 | 1.09 |
| 6–9 | 6 | 6.20 | 5.43 | 7.00 | 3.89 | 6.58 | 1.22 |

The largest is a cycle of 13n+1561 with m = 9, L = 49, minimum 57.

![L/m against grade](13n1_band.png)

L/m against grade for the 119 native cycles of 13n+c (c ≤ 3000). Black diamonds are per-grade medians. The dashed line is the centre 6.44 predicted for κ0 = log2 13; the dotted line is the proved lower edge 1.74. As grade grows, the points move down from the grade-1 spread onto the predicted centre. They sit slightly below it, because μ is far below 2.

Data: `13n+c_native_cycles.json`

## 5. What the comparison teaches

1. **The method predicts correctly in a system it was not tuned on.** Its sharpest statement was the near-absence of cycles, forced by the 0.158-bit deficit. That held completely to L = 10,000.
2. **The deficit grows quickly with a.** δ(κ0) is 0.0139 for 5n+1, 0.050 for 3n+1 and 0.158 for 13n+1. The heuristic cycle count falls with it: 4.06 for 5n+1, against about 0.5 for 13n+1 (0 found).
3. **The one partial miss is μ.** The band formula uses the random value μ = 2 for the mean run valuation. Native cycles have μ ≈ 1.19 here (1.65 for 5n+c). Cycles prefer short runs of 1, and the preference is stronger when a is larger. The centre still comes out right to within about 10 %, but the upper edge 3(1+κ0) = 14.1 is far too loose for real cycles; (1+κ)(2μ−1) ≈ 6.6 would fit them. This is a new, testable regularity: **μ of cycles decreases with a**.
4. **Inheritance test.** None of the obstructions used (grade one, the minimum bound, the band edges, the deficit) excludes any of the 119 native child cycles. All of them pass.

## 6. Open

- Prove that 13n+1 has no cycle at all. Computed here to L = 10,000. Grade one is proved for r ≤ 10^30, and a Baker-type bound makes it finite for all r.
- Explain μ < 2 for cycles, and its dependence on a, from the equations.
- Extend the child census (more c and larger starts) to test the band centre for grades above 9.

## Reproducibility

Python with exact integers, run on the user's computer (sandboxed VM). Continued fraction of log2 13 with 400-digit mpmath. Each range is stated with its result. Predictions file: `13n+1_predictions.md` (written before the computations).
