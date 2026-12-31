# Why some systems an+b have cycles and most have none: the exact cause of total sterility

Date: 2026-12-27. Labels: PROVED, COMPUTED (complete in the stated range), OPEN.
Data reused: hyb census of `count_law_new/` (native mode, complete for L <= 300, 5,010 native cycles).
Script: `sterility.py`. Table: `generators_by_system.csv`.

## 1. Notation
Word w = (q_0..q_{t-1}), q_i >= 1, k = sum q_i, d_0 = 0, d_j = q_0+...+q_{j-1}.
D(w) = 2^k - a^t,  C(w) = sum_i a^{t-1-i} 2^{d_i}  (C is odd and does NOT contain b).
Support of the word: beta(w) = |D| / gcd(|D|, C).  beta depends only on the root multiplier a and on w.
S_a^+ (S_a^-) = set of all supports of words with D > 0 (D < 0).

## 2. Theorem (PROVED): the fertility criterion
For odd a, b and sign s:
(i) an+b has a cycle following the word w  <=>  beta(w) divides b.  The cycle's start is n = b*C/D.
(ii) the cycle is native (gcd(n,b) = 1)  <=>  beta(w) = b exactly.
(iii) an+b is totally sterile on sign s  <=>  no element of S_a^s divides b.

Proof of (i). If n = bC/D is an integer, a*n + b = b(aC + D)/D. In aC + D the term a^t cancels -a^t, leaving
2^{q_0} * C_1, where C_1 is the C of the rotated word (q_1..q_{t-1}, q_0) and C_1 is odd. So
(a n + b)/2^{q_0} = b*C_1/D: a rational with odd denominator that equals an integer over a power of 2, hence an odd
integer, and v_2(a n + b) = q_0 exactly. Induction over the t rotations shows n follows w and returns to itself.
Conversely every cycle satisfies n*D = b*C (the cycle equation). n = bC/D is an integer iff (|D|/gcd(|D|,C)) | b,
i.e. beta(w) | b.
Proof of (ii). Write g = gcd(|D|,C). n = (C/g) * (b/beta) up to sign. gcd(C/g, beta) = 1, so gcd(n,b) = 1 iff b/beta = 1.
(iii) is (i) taken over all words.  Inheritance is the special case: if beta | b' | b, the cycle of an+b' times b/b'
is a cycle of an+b.

Consequence: whether an+b has a cycle is decided by ONE set, S_a, that belongs to the root a alone; b only asks
"is one of my divisors in S_a?". Sterility = every divisor of b avoids S_a. Fertility = b is a multiple of a support.
The minimal elements of S_a (under divisibility) act like the primes of a sieve: they generate all fertile b.

## 3. The simplest generators (PROVED)
t = 1: C = 1, so beta = |2^k - a|. Every b divisible by |2^k - a| has the fixed point n = b/(2^k - a).
Example: a = 17, 2^5 - 17 = 15, so 17n+45 has n = 3 (17*3+45 = 96 = 32*3).
In particular 1 is in S_a when a = 2^j +- 1, and then every an+b is fertile on that sign (17, 33, 65 negative; 31, 63 positive).
a = 3 and a = 5: 1 is in S_3^+-, S_5^+- (3n+1 and 5n+1 have cycles on both signs), so no 3n+b or 5n+b is ever sterile.
t = 2: C = a + 2^q (1 <= q <= k-1), beta = |2^k - a^2| / gcd(|2^k - a^2|, a + 2^q): an exact finite list per (k).

## 4. Test on the census (COMPUTED, L <= 300, a = 17..65 odd, b <= 999 coprime to a, both signs)
- Support check: all 5,010 native cycles have beta(w) = b exactly. 0 violations (Theorem part ii).
- 20,268 system-sign cases: 595 natively fertile, 4,908 fertile ONLY by inheritance (b is a multiple of a smaller
  support), 14,765 totally sterile. So 89% of fertile systems are fertile because b is a multiple of a generator.
- 397 generators (minimal supports <= 999) in all. By the smallest word length that makes them:
  t=1: 206, t=2: 113, t=3: 36, t=4: 25, t=5: 10, t=6: 3, t=7: 1, t=8: 3.  206 of 397 are exactly |2^k - a|.
- Every |2^k - a| <= 999 of the right sign is in the census (0 missing), as Section 3 proves.
- Full per-system list: `generators_by_system.csv`.

## 5. Why sterility is the usual case (counting fact, PROVED as arithmetic; the last step is OPEN)
A support beta | b at pair (t,k) needs beta | D and C == 0 mod |D|/beta: one residue class out of |D|/beta,
while the pair has only C(k-1,t-1) words. For a >= 5 the word count grows like 2^{k H(t/k)} with H < 1 on the
line k ~ t log2 a, while |D| grows like 2^k (Baker's theorem keeps |2^k - a^t| from being very small).
Computed for 300 < L <= 2000, b up to 999: sum over pairs of words * b / |D| is
6.4e-13 (17+), 7.0e-13 (17-), 3.7e-14 (19+), 3.3e-14 (19-), 3.0e-20 (33+), 7.0e-20 (33-), 2.7e-25 (65+), 6.9e-26 (65-);
the largest single pair is below 2^-42. So beyond L = 300 the words are far too few to cover the residues.
OPEN: this is a count, not a proof that no word lands on the residue. Proving that a given b avoids S_a at ALL
lengths is equivalent to proving that an+b has no cycle at all, which no finite computation can settle
(for 13n+1 positive: 1 not in S_13^+ for L <= 10000).

## 6. Answer to the question
Total sterility of an+b has an exact cause: b has no divisor equal to a support |2^k - a^t|/gcd(2^k - a^t, C(w))
of the root a. Fertile systems are exactly those where b is a multiple of such a support; most fertility comes from
the smallest generators, the numbers |2^k - a| (t = 1) and the t = 2 list. Nothing in b "causes" fertility except
divisibility by the root's supports; the root a fixes the whole sieve.

## 7. Deep confirmation (COMPUTED, hyb all-cycles search, added 2026-12-27)
Sample fixed before runs: per odd a = 17..65 and sign, the 4 smallest sieve-sterile b, the smallest native b and the
smallest inherited-only b: 180 predicted sterile + 100 fertile controls (`deep/list.txt`).
- L <= 3000, all 280: 180/180 sterile have no cycle; 100/100 controls have cycles, all with L <= 13 (`deep/res3k.txt`).
- L <= 10000: 57 distinct sterile systems, incl. all 45 roots an+1 the sieve calls sterile, have no cycle
  (`deep/res10k.txt`, `deep/res10k_mixed.txt`); 9 controls keep their cycles. over = 0 everywhere.
- Search cost grows with b (minimum bound ~ b), so the deepest runs use small b.

## 8. Inverse search: fix the carrier beta first, then look for words (added 2026-12-28)
- Lattice (PROVED): beta | D iff 2^k == a^t (mod beta). Length t is possible only if a^t lies in <2> mod beta; then k runs
  in one class mod ord_beta(2). Example a=17, t<=1000, positive window: beta=11 keeps 36,029 of 360,305 pairs, beta=999
  keeps 9,168 of 2,953,552.
- Window (PROVED): a cycle of an+beta with elements n_i satisfies 2^k = prod (a + beta/n_i). Positive (n_i >= 1):
  t log2 a < k <= t log2(a+beta). Negative (n_i = -m_i): 2^k = prod (a - beta/m_i), so k < t log2 a (and k >= t log2(a-beta)
  if beta < a). So for each fixed t only finitely many k, each with finitely many words: every single t is decidable.
- t=1 and t=2 decided for all k. a=17, t=2 supports <= 999 (complete): positive 15,35,47,111,147,223,239,245,495,735;
  negative 1,9,11,13,15,23,33,75,161,225,257,273,281.
- Limit (OPEN): t is unbounded, so the inverse search decides "no support of length <= T divides b" for any finite T,
  never all t at once (that equals proving an+b has no cycle). hyb already is this inverse search (it fixes b and searches
  words under the minimum bound); L<=10000 for 17n+1 means t <= ~1930.
