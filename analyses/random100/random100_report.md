# 100 random systems an+b: sorting, and the hidden pattern

Date: 2026-12-24. Protocol and predictions were written before drawing: `00_protocol_and_predictions.md`.
Labels: PROVED, COMPUTED (complete in a stated range), SEARCH (orbit search, not complete), HEURISTIC, POST HOC.

## 1. What was done
- Draw 1: seed 20261224, rule as fixed in the protocol (a uniform on {3,5,...,15}, b odd 1..999, gcd(a,b)=1). Counts of a: 3:12, 5:16, 7:17, 9:11, 11:14, 13:23, 15:7.
- Replicate draw 2: seed 20261225, same rule, used only to test what draw 1 suggested.
- For each a: every word with layer L <= 30 (1,346,268 compositions per a) with exact D, C and support beta. Every primitive word with beta | b is a cycle of an+b (cycle equation). So **cycle counts for L <= 30 are complete (COMPUTED)**, both signs. Native = beta = b; inherited = beta a proper divisor of b.
- Orbit search per system (starts |x| <= 1001, cut 2^64 or 3000 steps) for longer cycles (SEARCH).

Files: `random100_seed20261224.csv` (one row per system, all sort keys), `random100_seed20261225_replicate.csv`, `random100_cycles_seed20261224.csv` (all 546 cycles of draw 1 with word, L, D, beta, m, mu), figure `native_vs_Enat.png`.

## 2. Draw 1 in numbers (COMPUTED, L <= 30 unless marked)
| a | systems | native L<=30 | systems with a native | native incl. search | all cycles L<=30 | mean mu of native |
|---|---|---|---|---|---|---|
| 3 | 12 | 20 | 6 | 49 | 81 | 1.87 |
| 5 | 16 | 17 | 5 | 33 | 155 | 1.68 |
| 7 | 17 | 7 | 4 | 9 | 97 | 1.40 |
| 9 | 11 | 7 | 4 | 8 | 33 | 1.23 |
| 11 | 14 | 2 | 2 | 3 | 32 | 1.68 (3 cycles) |
| 13 | 23 | 7 | 4 | 7 | 60 | 1.15 |
| 15 | 7 | 1 | 1 | 1 | 12 | 1.00 |
| all | 100 | 61 | 26 | 110 | 470 | |

74 of 100 systems have no native cycle with L <= 30. 11 have no cycle at all (census + search).

## 3. Sorting by each quantity (Spearman rank correlation with the native count L <= 30; draw 1 / draw 2)
| sort key | native L<=30 | all cycles L<=30 |
|---|---|---|
| a (= a/h^2) | -0.24 / -0.28 | -0.59 / -0.64 |
| entropy deficit delta | -0.21 / -0.25 | -0.61 / -0.65 |
| band centre | 0.02 / 0.04 | -0.30 / -0.29 |
| b | -0.38 / -0.28 | 0.11 / -0.04 |
| number of divisors of b | -0.10 / -0.01 | 0.48 / 0.52 |
| mu of native cycles | -0.25 / -0.44 | 0.30 / 0.11 |
| E as pre-registered (b/abs(D)) | 0.18 / n.c. | 0.55 / n.c. |
| size of the group <2,a> mod b | **-0.56 / -0.40** | -0.15 / -0.29 |
| E_nat (Section 4, POST HOC) | **0.77 / 0.74** | 0.35 / 0.36 |
| E_all = sum binom/t * gcd(D,b)/abs(D) (POST HOC) | 0.36 / 0.43 | **0.975 / 0.964** |

Reading: a/h^2, delta and band centre are functions of a alone, so sorting by them only regroups seven values; inside each group they say nothing. The size of b says almost nothing. The arithmetic of b against 2 and a says a lot.

## 4. The hidden pattern: native cycles live on a lattice fixed by b

**Theorem (PROVED).** If an+b has a native cycle with t odd steps and k divisions, then
  b divides 2^k - a^t, i.e. 2^k = a^t (mod b).
Proof: native means beta = b, and beta divides D = 2^k - a^t. QED.

So the pairs (t,k) that can carry a native cycle form the lattice
  Lambda_b = {(t,k) : 2^k = a^t mod b},
the kernel of (t,k) -> 2^k a^{-t} onto the subgroup G_b = <2,a> of (Z/bZ)*. Its index in Z^2 is |G_b|. A large G_b means sparse admissible pairs and a late first native layer.

Consequences checked on 200 systems:
- **Lattice minimum layer** L_lat = least t+k on Lambda_b. The first native layer is always >= L_lat (PROVED; 0 violations in 76 systems with a native, census + search). Equality in 31 of 76: the first native is often born at the very first lattice point (e.g. 3n+703: L_lat = 54, first native at L = 54).
- Systems with L_lat > 30: 55 of 200, **none** has a native with L <= 30 (PROVED by the theorem; census agrees).
- By L_lat: (0,10]: 18 of 36 systems have a native L<=30; (10,20]: 27 of 70; (20,30]: 3 of 39; >30: 0 of 55.
- Counting only lattice pairs, E_nat = sum over (t,k) in Lambda_b, L <= 30, of binom(k-1,t-1)/t * b/abs(D) (HEURISTIC; formula chosen after draw 1, so POST HOC, then tested blind on draw 2):

| E_nat | systems (d1+d2) | with a native L<=30 |
|---|---|---|
| < 0.1 | 127 | **0** |
| 0.1 - 0.5 | 22 | 3 |
| 0.5 - 1 | 10 | 6 |
| > 1 | 41 | **39** |

- Where do natives sit on the lattice? |D|/b over the 124 native cycles L <= 30 of both draws: |D| = b in 34, then 5b (13), 7b and 111b (9 each), 23b and 11b (7 each), and a long tail up to 29179b.
- Exact power differences: if b = |2^k - a^t| for some pair with L <= 30, a native exists in every such system of both draws except 7n+335 (drawn twice): its pair (3,3) carries only the word (1,1,1), a rumination of (1), so it has no primitive word. The t = 1 case is P3 (fixed points), confirmed 100/100.
- Divisor-fibre identity (P4): all cycles of an+b with L <= 30 = sum over d | b of native cycles of an+d with L <= 30, exact 100/100. With search-found cycles it fails in 9 systems, only because the search is incomplete.

## 5. Predictions against results
| # | prediction | result |
|---|---|---|
| P1 | a-only keys cannot sort within a group; delta not monotone | match |
| P2 | supports odd and coprime to a | match (theorem) |
| P3 | native fixed point iff b = abs(2^q - a) | match 100/100 |
| P4 | total = sum of natives over divisors | match exactly for L<=30 |
| P5 | counts grow with b, fall with delta | partial: fall with a (and delta for a>=5) yes; grow with b **no** (rho about 0) |
| P6 | a = 3 different; a >= 9 mostly no native | match: 42 of 55 systems with a >= 9 have none; 29 of 49 natives of a = 3 are beyond L = 30 (search) |
| P7 | mu < 2, falls with a | match except a = 11 (3 cycles only) |
| P8 | a heuristic beats single keys | the pre-registered form failed (0.18); the lattice form E_nat works (0.77, replicated 0.74) |

## 6. What it means for the father 3n+1
For b = 1 the congruence is empty: Lambda_1 = Z^2 and G_1 is trivial. The lattice explains why children differ from one another (b decides where they may have natives), but it gives **no** obstruction for the root. This is the inheritance test at work: the pattern uses b, and at b = 1 it says nothing. It also confirms that the size of b is the wrong variable; the order structure of 2 and a modulo b is the right one.

## 7. Open
- Prove a quantitative form: number of native words on Lambda_b up to layer L versus E_nat.
- Is the first native always within a bounded distance (in layers) of L_lat when E_nat > 1?
- Extend the census beyond L = 30 for a = 3, where many natives are long.

## 8. Test at 500 systems (seed 20261226; predictions frozen first in `500_preregistration.md`)
500 distinct pairs, same rule (37 of them also occur in draws 1-2). Counts of a: 3:54, 5:82, 7:75, 9:61, 11:99, 13:90, 15:39. 605 native cycles in all (397 with L <= 30). Data: `random500_seed20261226.csv`.

| # | frozen prediction | result | verdict |
|---|---|---|---|
| Q1 | every native has b \| D; first native >= L_lat | 0 violations (605 natives, 160 systems) | match (theorem) |
| Q2 | L_lat > 30 -> no native L <= 30 | 136 systems, 0 with a native | match (theorem) |
| Q3 | E_nat < 0.1 -> no native, >= 97% | 342 of 343 (one exception: 13n+223, E_nat = 0.034, native at L = 22, word (1,1,3,2,5,4), D = -21351 b) | match |
| Q4 | E_nat > 1 -> native, >= 90% | 68 of 75; the 7 misses all have E_nat between 1.03 and 1.59 | match, at the edge |
| Q5 | rho(E_nat, natives) in [0.65, 0.85]; rho(E_all, all) > 0.95 | 0.673; 0.964 | match |
| Q6 | a, delta, band centre, b each below 0.4 | -0.14, -0.15, -0.07, -0.29 | match |

Middle band 0.1 <= E_nat <= 1: 21 of 82 systems have a native. First native exactly at the first lattice point: 63 of 160.
The divisor-fibre identity for L <= 30 holds in 500 of 500.
