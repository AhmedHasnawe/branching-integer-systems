---
title: 100 random systems - protocol and predictions, written BEFORE drawing
written: 2026-12-24 ~20:30 UTC, before any random number was drawn or any system computed
---
# Protocol (fixed before drawing)

**Framework.** Accelerated No-MM map T(x) = (a x + b)/2^{v2(ax+b)} on odd integers (positive and negative), h = 2, a and b odd, gcd(a,b) = 1.

**Sampling rule.** a uniform on {3,5,7,9,11,13,15}; b uniform on the odd integers 1..999; reject a pair if gcd(a,b) > 1 or if it was already drawn; stop at 100 distinct pairs.
Generator: numpy.random.default_rng(20261224); each draw is a = choice(A), then b = 2*integers(0,500)+1.
**Seed: 20261224.** A second independent draw for testing any pattern found uses seed 20261225 with the same rule.

**Taxonomy kept apart.** For each drawn system an+b:
- a word Q gives a cycle of an+b iff its support beta(Q) divides b (cycle equation x0 = bC/D);
- **native** cycles: beta = b; **inherited** cycles: beta | b, beta < b (they come from the child an+beta, scaled by b/beta);
- b = 1 draws are roots (everything native).

**What is computed per system (eight steps).**
1. Root: divisors of b; father an+1.  2. Class: a vs h^2 = 4, kappa0 = log2 a, drift log2 a - 2.
3. Grade one / fixed points: exact (t = 1 words: fixed point x = b/(2^q - a)).
4. Rumination: primitive (Lyndon) words only.  5. Blocks around x* = -b/(a-2): mu = mean v2((a-2)x+b) on each cycle, grade m = #letters >= 2.
6. **Exact census of all primitive cyclic words with layer L <= 30** (both signs of D) per a; every word with beta | b is a cycle of an+b. This is complete for L <= 30. Plus an orbit search (starts |x| <= 1001, cut at 2^64 or 3000 steps) to catch longer cycles (not complete).
7. Entropy deficit delta(kappa0) = 1 - h(kappa0)/kappa0; heuristic count E(a,b) = sum over (t,k), L <= 30, of binom(k-1,t-1)/t * min(1, b/|D|).
8. Inheritance: native count of an+b vs sum over divisors.

**Sort keys.** a, b, a/h^2, delta, band centre kappa0(1+kappa0)/(kappa0-1), number of native cycles, total cycles, mu, number of divisors of b, E(a,b).

# Predictions (from the equations, before drawing)

P1 (exact). a/h^2, kappa0, delta, band centre and drift depend on a only. Sorting by them only regroups the 7 values of a; they cannot reveal anything inside a group. delta is not monotone in a: its minimum is at kappa = 2 (a = 4), so delta orders a as 5 < 3 < 7 < 9 < 11 < 13 < 15 (0.0139, 0.0500, 0.0517 ...). Any pattern must come from b (its size and its divisors) or from the pair (a,b).
P2 (exact). Every support is odd and coprime to a, since beta | D = 2^k - a^t.
P3 (exact). Fixed points: an+b has a native fixed point iff b = |2^q - a| for some q >= 1, and an inherited one for every q with |2^q - a| a proper divisor of b.
P4 (exact). Total cycles of an+b = sum over d | b of native cycles of an+d (divisor-fibre decomposition). So total count rises with the number of divisors of b; native count does not have to.
P5 (heuristic). Native + inherited count grows with b (chance per word about b/|D|) and, at equal b, falls with delta: a = 5 and a = 3 richest, a = 13, 15 poorest.
P6 (heuristic). a = 3 (the only subcritical value) behaves differently: orbits fall, so the orbit search finds every cycle with small elements; supercritical systems with a >= 9 have few cycles, many with none at all.
P7 (heuristic). For native cycles, mu < 2 and falls with a (seen: 1.65 for a = 5, 1.19 for a = 13); L/m near kappa(1+kappa)/(kappa-1) for large grades.
P8 (guess). Number of native cycles will correlate with E(a,b) much better than with a or b alone; no single-variable sort will give a clean monotone order.
