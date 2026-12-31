# Systems that go sterile after a layer: why C cannot supply the primes of D' (2026-12-31)

Question (AHMED): take a system whose last native birth is at some layer (e.g. 49) and none after; study the
words and the denominator in the layers beyond, and explain why the numerator $C$ cannot supply all the primes
of the reduced denominator, with their exponents.
Labels: **PROVED**, **COMPUTED** (exact, in the stated range), **HEURISTIC**, **OPEN**.

## 0. Setting and injected relations
Pure No-MM, $h=2$, $a,b$ odd, $\gcd(a,b)=1$. Positive side (cycle-equation space, $D>0$). Word: $d_0=0<d_1<\dots<d_{t-1}<k$,

$$C=\sum_{i=0}^{t-1}a^{\,t-1-i}\,2^{\,d_i},\qquad D=2^{k}-a^{t},\qquad n=\frac{b\,C}{D}.$$

Relations used everywhere: $C$ odd, $\gcd(C,a)=1$, $\gcd(D,2a)=1$, support $\beta=D/\gcd(D,C)$, and

$$\text{cycle on the word}\iff \beta\mid b\iff D'\mid C,\qquad D'=\frac{D}{\gcd(D,b)} .$$

So "sterile pair" means: no word of the pair has $D'\mid C$. By the Chinese remainder theorem this is one condition
per prime power $p^e\,\|\,D'$, and each $p$ is prime to $2a$.

## 1. Systems surveyed
Taken from the cutoff census (`analyses/cutoff_layer/cutoff_layers_all.csv`, complete to L=300 for a=3, 250 for a=5, 200 for a=7),
positive cycles, re-found here by tracing all odd starts below 100,000:

| system | cycles (min: t,k,L) | last native birth L* | surveyed layers |
|---|---|---|---|
| 3n+17 | 17 (1,2,3) inherited from 3n+1; 1 (2,7,9) native; 23 (18,31,49) native | 49 | 3..110 |
| 5n+31 | 31 (2,5,7), 403 and 527 (3,7,10) inherited; 91 (15,35,50) native | 50 | 3..92 |
| 7n+61 | 61 (1,3,4) inherited; 41 (13,37,50) native | 50 | 3..90 |

3n+17 is exactly the author's example (last birth at layer 49). Pairs on the rays $(jt_0,jk_0)$ of born cycles
(ruminations) are set aside below.

## 2. Method (code `anatomy.py`)
For every layer and every pair $(t,k)$ with $D>0$: factor $D'$; for each prime power $q=p^e\le10^5$ count
**exactly** (dynamic programming over positions, checked against brute force) the number $N_q$ of words with
$q\mid C$; take $S$ = product of the smallest such prime powers with $S\le10^5$ and count $N_S$ exactly; the rest
$P=D'/S$ (the large part) is beyond exact reach. Then

$$\mathbb E[\text{cycles of the pair}]=\frac{N_S}{t\,P}\quad(\text{HEURISTIC: the large part is hit uniformly}).$$

The DP counts every word of the pair (the two extreme words and words with $C\le D$ included), so an exact zero is a
proof for the middle channel too; expected values are slightly high.
Table of all 3,413 pairs after L*: `pairs_after_last_birth.csv` (cause, blocking prime, $N_S$, sizes).

## 3. PROVED
1. **Rotation closure.** For $q\mid D$, the words with $q\mid C$ form whole rotation orbits, since
   $2^{q_0}C(\mathrm{rot}\,Q)=a\,C(Q)+D$, so $C(\mathrm{rot}\,Q)\equiv a\,2^{-q_0}C(Q)\pmod q$ with a unit multiplier.
   Hence $N_q\equiv0\pmod t$ when $\gcd(t,k)=1$ (checked: 3,788 of 3,788 exact counts). A cycle is one orbit of $t$ words,
   which is why the expectation divides by $t$.
2. **Small $t$ (upper channel) is a finite check.** Every element of a cycle on pair $(t,k)$ obeys

   $$n\le \frac{b\,C_{\max}}{D},\qquad C_{\max}=2^{k-t}\,\frac{a^{t}-2^{t}}{a-2},\qquad
   \lim_{k\to\infty}\frac{b\,C_{\max}}{D}=b\,\frac{a^{t}-2^{t}}{(a-2)\,2^{t}} .$$

   So for each fixed $t$ only finitely many odd starts can close, whatever $k$ is (3n+17, $t\le6$: $n\le177$).
3. **Exact blocks are certificates.** If some $N_q=0$ (single prime power) or $N_S=0$ (joint), the pair is sterile:
   that is an exhaustive residue count, not a sample.

## 4. COMPUTED: anatomy of the layers after L*

| system | pairs after L* | single prime power blocks | joint small-prime blocks | large part only | largest $t$ with an exact block |
|---|---|---|---|---|---|
| 3n+17 (L 50..110) | 1,830 | 137 | 17 | 1,676 | 6 |
| 5n+31 (L 51..92) | 872 | 97 | 13 | 762 | 5 |
| 7n+61 (L 51..90) | 711 | 89 | 16 | 606 | 5 |

1. **Exact blocks live only at the edge, $t\le6$.** Most are $q>N$ (more residues than words; e.g. 3n+17, $L=50$,
   $t=1$: $C=1$ cannot carry $19\cdot4967$). A few are structural ($q\le N$, no word reaches 0), e.g. $L=29$, $(t,k)=(2,27)$,
   $p=23$: $C=3+2^{d}$ and $-3$ is not in $\langle2\rangle\bmod23$ (order 11). In the middle of the layer no small prime
   ever blocks.
2. **In the middle, small primes are supplied at the fair rate.** For $t\ge10$ and $p\le10^5$,
   $N_p\,p/N$ has median 1.000 and 98% of values in 0.97..1.09 (3n+17, 2,978 primes); 5n+31 and 7n+61 the same.
3. **Exponents are not the obstacle.** Lifting $p\to p^e$ costs the fair factor: $(N_{p^e}/N_p)\,p^{e-1}$ has median 1.000
   (range 0.92..1.03, 134 cases, 3n+17). A prime reachable while its power is not happened only at tiny $t$ (18 cases, all $N<40{,}000$).
4. **The obstacle is the large part of $D'$.** After L*, the largest prime of $D'$ alone exceeds the number of necklaces $N/t$
   in 46% (3n+17), 56% (5n+31), 58% (7n+61) of pairs. Median expected cycles per pair: $10^{-5.9}$, $10^{-7.5}$, $10^{-8.6}$.
   Nearest misses: 3n+17 $(20,38)$: $D'\approx10^{10.2}$, $N/t=8.8\cdot10^{8}$, $N_S/t$ survivors face a large part $10^{5.8}$, expected 0.054;
   7n+61 $(16,45)$: $D'$ is one prime $\approx10^{12.3}$ against $1.4\cdot10^{10}$ necklaces, expected 0.007.

![Expected vs observed births](expected_vs_observed_births.png)

Expected new cycles per layer (sum over pairs of $N_S/(tP)$, ruminations removed), with observed native births.

5. **What the counting says about L\*.**

| system | expected cycles up to L* | observed native | expected after L* | observed after |
|---|---|---|---|---|
| 3n+17 | 1.03 | 2 | 1.56 (L 50..110) | 0 |
| 5n+31 | 0.41 | 1 | 0.28 (L 51..92) | 0 |
| 7n+61 | 0.11 | 1 | 0.03 (L 51..90) | 0 |

   - 5n+31, 7n+61: after L* the large part of $D'$ beats the word count by more digits each layer (entropy deficit
     $>0$ for $a\ge5$, cutoff report sec. 6). Sterility is the expected state.
   - 3n+17: the expectation does **not** fall after 49; it stays at 0.01..0.07 cycles per layer (the ridge $k\approx2t$, $a<4$).
     Zero births over 61 layers has chance about $e^{-1.56}\approx0.21$ under this model. The birth at 49 itself was a
     0.064-expectation event: pair $(18,31)$, $D'=239\cdot433193$, $N=1.2\cdot10^{8}$ words, $N_{239}=501{,}336$, and one
     orbit of 18 words also carried 433193. So L*=49 is not a wall forced by the denominator; it is where luck ran out.

## 5. Answer
- Splitting $D'=S\cdot P$: the numerator always supplies the small primes and their exponents at the fair rate
  ($\approx1/q$ of the words, whole rotation orbits), except near the edge $t\le6$, where an exact block is common
  and provable. What fails after L* is the large part $P$: a single prime or a product of primes larger than the
  number of surviving necklaces $N_S/t$.
- No word shape is involved in the middle of the layer: the positional law makes each small prime a periodic condition
  on positions mod $\mathrm{ord}_p2$, and the counts show those conditions are met by about $1/p$ of words
  (consistent with the earlier finding that born words look like typical words, cutoff report sec. 7, 11).
- For $a\ge5$ this explains sterility after L* quantitatively. For $a=3$ it does not: 3n+17's silence after 49 is within chance.

## 6. OPEN
- A proof that the large part is hit at most at the uniform rate (or less). The a=3 deep deficit (cutoff report sec. 6)
  would be a below-uniform rate on large primes; this survey cannot see it, because those primes are beyond the exact DP.
- Exact verification of the large part for middle pairs (needs a meet-in-the-middle over residues mod $D'$, feasible to about L=60).
- Sterility for all layers: the census proves it only to L=300 (a=3) / 250 / 200.

Files: `anatomy.py` (survey, run: `python3 anatomy.py a b L0 L1 out.json 100000`), `pairs_after_last_birth.csv`,
`expected_vs_observed_births.png`. Run on the linked computer's VM.
