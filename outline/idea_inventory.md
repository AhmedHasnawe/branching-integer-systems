# Inventory of Ideas in the Exploratory Library

*Every idea, law, method, theorem, tool and open question, with its source, status and place in the outline*

Ahmed Abdalmuhsin Abdalsahib, Al-Furat Al-Awsat Technical University, Samawah Technical Institute, ins.ahmd@atu.edu.iq

31 December 2026, companion to draft 3 of the outline; revised 1 January 2027

This inventory is built from a complete reading of the sources, not from samples: every library paper, every report in the analyses folder, the main research file and the other files of its bundle, the original manuscript, and the project's working notes. It holds **311 items** in 25 groups. The last column gives the article number in draft 3 of the outline, or the letter of an appendix.

**Update (31 Dec, evening):** groups X and Y add the 29 ideas of the two papers "Pair-Transfer Framework" and "Tail-Family Law". Most of their ideas were already in the library in another form (product identity, support condition, rotation, last-letter congruence, tail-residue families). New were: the four-level transfer hierarchy and the layer form of the envelope, the residue dynamic programme per pair, the worked example $15n+31$ with its conjecture, the families for any $h$ by the Chinese remainder theorem, the non-coprime case, the product fingerprint of the cycle states, the family equation with its continuous normalisation, and the two Collatz families modulo 6. They fit into existing articles, so no new article was needed.

**Update (1 January 2027):** after an external review of the library, item 286 is corrected (the upper end of the layer envelope uses the ceiling, as in the source paper; the floor could drop a valid pair, e.g. $a=3$, $b=1$, $L=3$), and item 268 now points to the corrected grade-one certificate. The status column records the status claimed by each source; it is not an independent certificate of correctness. See `ERRATA.md`.

## Key

**Status:** Proved, Computed (in a stated range), Open, Falsified, Definition, Tool / method.

**Source codes:**

- B1: main research file (bundle of 24 Dec)
- B2: latest Mersenne file in the bundle
- B3: master ledger of the saw knot
- B4: source audit ledger of the bundle
- B5: recovered mixing article
- B6: cutoff-method narrative
- B7: completion-defect bridge for 7n+5
- B8: binary re-audit of 7n+b
- S-numbers: numbered source conversations behind B6
- Other sources are named by file, paper or working note.

## Items by group

### A: Systems and their conditions

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 1 | No two consecutive multiplications for any $h$: $ar+b\equiv 0 \pmod h$ for every residue $1\le r<h$ | B1, B3, B4 | Proved | 2 |
| 2 | For $h>2$ we need $h\mid a$ and $h\mid b$; for $h=2$ equal parity is enough | B1, B3, B4 | Proved | 2 |
| 3 | Effective form for $h>2$: write $a=hA,\ b=hB$, so the step becomes $h^{d}n'=An+B$ | B3 | Proved | 2 |
| 4 | DD filter: closing the positive side before any scan when $h>2$ | B1, B3 | Proved | 2 |
| 5 | Block-collapse filter (rank one and higher ranks) to prove a system empty | B1, B3 | Proved | 2 |
| 6 | Finite residue-graph certificate that a system is empty | B1, B6 | Proved | 2 |
| 7 | Subcritical, critical and supercritical systems: comparing $a$ with $h^2$ | B1, B4, B6, conversations S022, S044, S048 | Proved | 2 |
| 8 | Layer bulk: the $t$ giving the largest $C$, and its threshold $a=h^2$ | B1, B6 | Proved | 1 |
| 9 | Cohorts of 300, 1500, 1824 and 200 systems ordered by closeness to $a=h^2$ | B4 | Computed | 2 |
| 10 | Systems with $a=h$ | B6 (S045) | Open | 2 |
| 11 | Conjugate systems: flipping the sign of $b$ flips the sign of the cycles | B1, B6 (S042, S043) | Proved | 2 |
| 12 | Systems that allow two consecutive multiplications (MM), and the comparison with them | B6 (S043) | Computed | 2 |
| 13 | Reduction of common factors, and the minimal-support system | B1 | Proved | 2 |
| 14 | Two different scalings: $(a,sb)$ and $(sa,sb)$ | B1, B6 | Proved | 6 |
| 15 | Composite-base orbits: $(15,3,3)$ gives $7\to4\to7$, and $(6,30,6)$ gives $2\to7\to2$ | B1 | Proved | 2 |
| 16 | Designing a system from $a,h$ and deriving the allowed values of $b$ | B6 (S055, S058) | Tool / method | 2 |
| 17 | Scan of 2600 systems with $2\le h\le10$: 1514 births in 762 systems | B3 | Computed | 2 |
| 18 | The effective system $3^{d}n'=8n+17$: no birth for $541\le t\le 22683221$ | B3 | Computed | 2 |

### B: Word, layer and channels

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 19 | Path formula $2^k x_t=a^t x_0+C$, and computing $C$ from the division positions | original manuscript, B1 | Proved | 1 |
| 20 | Layers grow by a Fibonacci count: division leaves $C$ unchanged, multiplication changes it | original manuscript, B6 (S008) | Proved | 3 |
| 21 | Open words and closed words, each with its own ceiling | B1, B4 | Proved | 3 |
| 22 | Number of closed words in a pair, $\binom{k-1}{t-1}$, and the number of primitive necklaces | B1, B3 | Proved | 3 |
| 23 | Every word has a unique start class modulo $2^{k+1}$ (stitching and lifting) | B1, B6 | Proved | 3 |
| 24 | Fingerprint of $C$: two different words of one pair never share $C$, and the word is read back from its value | B1, B3 | Proved | 3 |
| 25 | The three channels of a layer: lower, middle and upper | original manuscript, B1, B2 | Definition | 1 |
| 26 | Local minimum and local maximum of a pair, and how they differ from the layer bounds | B1, B2 | Proved | 1 |
| 27 | Three regions of a pair: below the denominator, transitional, wholly above it | B1, B3 | Proved | 3 |
| 28 | The strip wholly above the denominator, its width $W_t$, and the ladder of first positive pairs | B1, B2 | Proved | 3 |
| 29 | Transform space and cycle-equation space | B1, the author's rule | Definition | 3 |
| 30 | Even and odd towers of layers | B1, B6 (S099) | Proved | 3 |
| 31 | Birth window $m\le b/(2^{k/t}-a)$ and its sharper form | B1, B2, B3 | Proved | 3 |
| 32 | Excursion from the minimum, and no return before a positive denominator | B1, B6 | Proved | 3 |
| 33 | Central paths, horizontal paths and the midline of the middle channel | B6 (S051, S052) | Open | 3 |
| 34 | Role of the last letter: $2^{q_t}n\equiv b \pmod a$ (general condition) | B1, B3 | Proved | 5 |
| 35 | Origin of a channel, and how repetition slides from the edge inward | B1, B2 | Proved | 1 |
| 36 | Shadow channel: the smallest carrier of the upper channel under rotation | B1, B6 (S092) | Proved | 14 |
| 37 | Negative cycles in the three channels, and where the $-5$ cycle sits | original manuscript, B6 (S013 to S015) | Proved | 1 |
| 38 | Normalising a word to start with a multiplication | B6 (S026, S033) | Proved | 3 |
| 39 | Alignment with powers of 2 | original manuscript, B6 (S022, S053) | Proved for the identity; does not prove convergence | 1 |
| 40 | Seeds of long paths and backward building from 1 (KA2 and KA3) | B6 (S007 to S012) | Open | 20 |

### C: The cycle criterion and its equivalent forms

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 41 | Cycle equation $(2^k-a^t)\,n=b\,\bar C$ | B1, all papers | Proved | 4 |
| 42 | Minimal support $\beta=\vert D\vert /\gcd(\vert D\vert ,\bar C)$; a cycle exists iff $\beta\mid b$ | B1, B2 | Proved | 4 |
| 43 | Rotation preserves $D$, the common divisor and $\beta$ | B1 | Proved | 4 |
| 44 | Repeating a word multiplies numerator and denominator by the same factor | B1, B3 | Proved | 4 |
| 45 | Rational cycle: every word has a rational fixed point $\bar C/D$ | B1, B5 | Proved | 4 |
| 46 | Formula for the common divisor in each case | B1 | Proved | 4 |
| 47 | Phase walk: product and zero-sum conditions $\prod z_i=1$ and $\sum x_i=0$ | B1, B2, B3 | Proved | 4 |
| 48 | Path $H$ and the three kinds of return: multiplicative, additive, dynamic | B1, B6 | Proved | 13 |
| 49 | Internal collision theorem in $5n+1$: only the pair $(3,7)$ | B1 | Proved | 13 |
| 50 | Matrix form: the determinant equals the denominator | B1 | Proved | 4 |
| 51 | Smith form; the order of the one-vector class equals $\beta$ | B1 | Proved | 4 |
| 52 | Height polynomial $H_q(x)=0$ when $\gcd(t,k)=1$ | B3 | Proved | 4 |
| 53 | Cyclotomic factorisation of the denominator when $\gcd(t,k)>1$ | B3 | Proved | 11 |
| 54 | Resultant between the prefix polynomial and the denominator | B2 | Proved, necessary condition | 13 |

### D: Relation injection

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 55 | Injecting prime relations into the cycle equation instead of raw coefficients | B1, B4, B6 (S059 to S062) | Proved | 5 |
| 56 | The eight families A to H for where a prime sits | B1, B4 | Proved | 5 |
| 57 | Guaranteed common factor $G_t=\gcd(a,h)^{t-1}$ and the remaining variable $Z$ | B1, B4 | Proved | 5 |
| 58 | Remaining demand $R=D/\gcd(D,bG_t)$; cycle condition $R\mid Z$ | B1, B4 | Proved | 5 |
| 59 | Exact sieve of the middle channel: the range of $Z$ and the number of admissible multiples | B1, B4 | Proved | 5 |
| 60 | Layer injection: $h^L\equiv(ah)^t \pmod p$ | B4 | Proved | 5 |
| 61 | Double injection, into the combinatorial condition and the coefficients | B6 (S080) | Proved | 5 |
| 62 | Legal family: the family head, and the general condition meeting local consistency | B1, B2, B6 | Proved | 13 |
| 63 | Number of tail-residue families: order of 2 modulo $a/\gcd(a,b)$ | B2 | Proved | 5 |

### E: Father, children and inheritance

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 64 | The father system $an+1$, and a child activates when $\beta\mid b$ | B1, B2, B6 (S101) | Proved | 6 |
| 65 | Support fibres: the child's cycles are the union of the cycles of the divisors of $b$ | B1 | Proved | 6 |
| 66 | Three meanings of inheritance: in the child, by repetition, and by carrying the numerator | B1, B3 | Proved | 6 |
| 67 | Four system roles: generator, inheriting generator, inheritor only, empty | B1 | Definition | 6 |
| 68 | The six classification axes and a classification card for each system | B1 | Definition | 6 |
| 69 | Father rigidity: the child does not change the father's words | B1 | Proved | 6 |
| 70 | Finitely many systems realise a given non-fixed cycle | B1 | Proved | 6 |
| 71 | The same cycle across different values of $a$: bounded survey | B1 | Computed | 6 |
| 72 | Registry of the children of $a=5$: $5n+3,\ 5n+9,\ 5n+11,\ 5n+15,\ 5n+17$ | B1 | Computed | 17 |
| 73 | Shadow orbits and lift towers: $61$ and $7$ share the successor 27 | B1, B2 | Proved | 6 |
| 74 | Vertical extension: adding to the last division keeps $C$ and changes the denominator | B1, B6 (S031) | Proved | 12 |
| 75 | No birth from shortening the last letter of a repeated word in $5n+1$, at any depth | B1 | Proved | 17 |
| 76 | Minimal support by excess, $M_a(d)\to\infty$ | B2 | Open | 16 |

### F: Mixing

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 77 | Mixing law $C(UV)=a^{t_V}C(U)+2^{k_U}C(V)$, and the same for the denominator | B1, B4, B5 | Proved | 7 |
| 78 | The root of a composite word is a weighted mean of the roots of its parts, with signed weights | B4, B5 | Proved | 7 |
| 79 | Every non-atomic cycle is a mixture of rational cycles from earlier layers | B5 | Proved | 7 |
| 80 | Two fractional parents in 1054 of 1170 births (90.1%), of opposite signs in 892 (76.2%) | B5 | Computed | 7 |
| 81 | Claim that every cycle comes from one positive and one negative fraction | B5 | Falsified | D |
| 82 | The four mixing examples: $7n+79,\ 7n+41,\ 7n+5,\ 3n+1$ | B5 | Proved | 7 |
| 83 | Signed support, the negative side completing the positive | B1 | Proved | 7 |
| 84 | Composite and atomic births by signed support: 648 composite and 48 atomic of 696 at $a=5$ | B1 | Computed | 7 |
| 85 | Support 11 from mixing $3+3$; support 9 needs a negative block at $L=30$ | B1 | Proved | 7 |
| 86 | One-step signed atoms $2^q-a$ | B1 | Proved | 7 |
| 87 | Are atomic births finite for each system? | B1 | Open | 7 |
| 88 | Mixing all known positive cycles of $7n+5$ gives no new cycle (weight hull) | B1 | Proved | 7 |
| 89 | Weight-divisibility test for mixing two integer roots | B4 | Proved | 7 |
| 90 | A ray repeating a block with a fixed tail fails beyond a bound | B1, B6 (S082) | Proved | 14 |

### G: Denominator geometry and its primes

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 91 | Cone of positive denominators and the head machine (irrational rotation) | B1 | Proved | 11 |
| 92 | The linear chain at fixed $k$ | B1 | Proved | 11 |
| 93 | The ratio machine (Möbius map) | B1 | Proved | 11 |
| 94 | Common divisors of adjacent denominators | B1, B3 | Proved | 11 |
| 95 | Denominator renewal: a child's denominator is coprime to one parent's and shares only a divisor of $a-2$ with the other | B3 | Proved | 11 |
| 96 | Lattice where a prime appears in the denominator, and its period | B1, B4 | Proved | 11 |
| 97 | Ray law and lifting-the-exponent (LTE) | B1 | Proved | 11 |
| 98 | Atlas of denominator primes for $a=5$ | B1 | Computed | 11 |
| 99 | Primitive divisors (Zsigmondy) and their limits | B1, B4 | Proved | 11 |
| 100 | Layer where the denominator opens versus the layer of first birth, and the $b$ scan | B1 | Computed | 11 |
| 101 | Denominator fertility persists while birth fertility dies out | B1 | Computed | 16 |

### H: Numerator generation and absorption

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 102 | Numerator recursion: carried branch and added branch | B1, B3 | Proved | 12 |
| 103 | Example $11n+7$: five carried directions and one added, with nuclei $13,15,19$ | B1, B3 | Proved | 12 |
| 104 | New shells, and the number of new cuts $\binom{k-2}{t-2}$ | B1, B6 (S102) | Proved | 12 |
| 105 | Finite-state machine for numerator residues | B1, B3 | Proved | 12 |
| 106 | Fingerprint polynomial at the current denominator | B3 | Proved | 12 |
| 107 | Prime deficit profile: what the numerator lacks for each factor | B1, B3 | Proved | 12 |
| 108 | Single versus joint absorption: hitting each factor alone is not enough | B1, B3 | Proved | 12 |
| 109 | Deep $p$-adic residue distribution at $(27,63)$ | B1 | Computed | 12 |
| 110 | Tracks of root-numerator primes in increasing order | B1 | Computed | 12 |
| 111 | The $2(a-2)$ divisor law and the formal exchange of the two bases | B1, B6 | Proved | 12 |
| 112 | Support pressure $\chi=\log H/\log D$ and weighted defect $\mathcal E=D-\bar C$ | B2 | Proved for the identity | 18 |
| 113 | Repairing an old denominator creates a new demand (the word $(7,4,5,1)$) | B2 | Proved | 12 |
| 114 | Generation from the two previous layers, and the prime factory | B6 (S104) | Proved | 12 |

### I: Local and network locks

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 115 | Saw knot: why does the numerator avoid simultaneous zero beyond a bound? | B1, B2, B3 | Open | 16 |
| 116 | Local lock: a prime factor that no word hits | B3 | Proved for each pair checked | 13 |
| 117 | Network lock: each factor is hit alone, but the factors never meet in one word | B3 | Proved for each pair checked | 13 |
| 118 | Target decoder: decoding $\bar C=mM$ into a word | B1, B3 | Proved | 13 |
| 119 | Completion defect and the target budget $\Omega$ | B1, B3, B7 | Proved | 13 |
| 120 | Minimal conflict bundle and its death depth | B3, B7 | Proved for each pair checked | 13 |
| 121 | Reference example $7n+5$ at $(14,40)$: a discrete-logarithm conflict | B1, B3, B7 | Proved | 13 |
| 122 | Denominator chase in $7n+5$ up to $L=80$ | B3 | Computed | 13 |
| 123 | Inverse lock: the $a^{\ell}$ condition | B1 | Proved | 13 |
| 124 | Killing trunk, open prefix and closed prefix | B1 | Proved | 13 |
| 125 | Small-rank renewal lock | B3 | Open | 13 |
| 126 | Campaigns of 1648 and 3118 systems up to $L=300$ | B3 | Computed | 16 |
| 127 | Search for a killer for every pair beyond a bound (pair killing) | B1 | Open | 16 |

### J: What was closed by proof

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 128 | Local extremes of every positive system hit finitely many pairs (Matveev) | B1, B6 | Proved | 14 |
| 129 | Extremes of $5n+1$ hit $L=7,10$; extremes of $7n+5$ hit $L=4,8$ | B1, B6 | Proved | 14 |
| 130 | $3n+5$: no cycle in the wedge $5/3<k/t<2$ at any depth | B1, B3 | Proved | 14 |
| 131 | All lines $\Delta=2t-k>0$ in $3n+5$: the last is $L=8\Delta$ | B3 | Proved | 14 |
| 132 | $15n+31$: every $k/t\ge 211/54$ closed | B1 | Proved | 14 |
| 133 | $5n+13$: the 13-lattice, and the five cycles up to $L=1000$ | B1 | Proved for the lattice, Computed for the cycles | 14 |
| 134 | Cutting the upper and lower channels in $3n+7$ and $3n+11$ | B4 | Proved | 14 |
| 135 | Twenty Mersenne systems with $b=1$: edges cut at every depth, census up to $L=3000$ | B1 | Proved for the edges, Computed for the census | 14 |
| 136 | For each fixed $t$, finitely many pairs | B2 | Proved | 14 |
| 137 | No uniform cutoff for all $b$: the family $b=D$ | B1, B2 | Proved | 16 |
| 138 | Fixed prime screens cannot prove a cutoff, nor a prime bound growing linearly with the layer | B1 | Proved | 16 |
| 139 | Large-divisor route and $S$-unit equations | B1 | Open | 16 |
| 140 | Route through the discrepancy of numerator residues | B1 | Open | 16 |
| 141 | Why we do not look for one universal cutoff equation | B1 | Definition | 16 |
| 142 | A channel cutoff is not a system cutoff | B1, B6 | Proved | 14 |
| 143 | Open question: finiteness of the closing rays | B3 | Open | 16 |

### K: Mersenne in the bundle

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 144 | The inherited fixed point and the balanced two-step roots | B1, B2 | Proved | 18 |
| 145 | Family $b\mid 2^{r+1}-1$ at $k=rt$: only constant or two-step words | B1, B2 | Proved | 18 |
| 146 | Example $7n+169$ at $k=9$ breaks the classification when $b$ is free | B1, B6 | Proved | 18 |
| 147 | Birth of $7n+5$ at $L=42$ off the ray ($k=3t-2$) | B1, B2, B3 | Proved | 18 |
| 148 | Layer divisor $G=\gcd(2^L-(-1)^t,\,2^{r+1}-1)$ | B2, B3 | Proved | 18 |
| 149 | Family barrier, system barrier and the reduced orbit | B2 | Proved | 18 |
| 150 | Carry chain and rigidity of the balanced pair | B2, B3 | Proved | 18 |
| 151 | The minimal state is preceded by a letter $q_t\ge r$ | B2 | Proved | 18 |
| 152 | Scan of 63,178 systems and 67 nuclei | B1, B2 | Computed | 18 |
| 153 | Binary atlas of $7n+b$ up to $L=600$ and the activation gate | B2, B8 | Computed | 18 |
| 154 | Family $h^r-1$ with $h>2$: 88 systems | B2, B3 | Computed | 18 |
| 155 | Sterility of the formal upper channel for Mersenne systems | B2 | Open | 18 |
| 156 | Step-by-step displacement from balance | B2 | Open | 18 |
| 157 | The system $15n+31$ and its balanced core | B1, B2 | Proved | 18 |

### L: The escaping word, blocks and grades

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 158 | Inheritance test: every property proved for the father passes to the children, so we study the native root alone | escaping_word_3n+1.md, paper escaping_word_3n1 | Proved | 6 |
| 159 | Rumination: a repeated word $Q^m$ gives back the same cycle by a computed mechanism | escaping_word_3n+1.md, B1 | Proved | 4 |
| 160 | Word types P and A, and the support census | escaping_word_3n+1.md | Computed | 10 |
| 161 | Mersenne block law: the chain length is read from $v_2((a-2)x+b)$ for any $an+b$ | escaping_word_3n+1.md, method_5n1 | Proved | 10 |
| 162 | Dual formula $D\,s_1=S_m$: the denominator divides a weighted sum of Mersenne numbers | escaping_word_3n+1.md | Proved | 10 |
| 163 | An extra mod-3 condition when $a\ne3$ | method_5n1 | Proved | 10 |
| 164 | Drift, and the condition $a<h^2$ | escaping_word_3n+1.md | Proved | 10 |
| 165 | Grades, the $s$-form, and the grade-2 census and windows | escaping_word_3n+1.md | Computed | 10 |
| 166 | Band law $L/m$: bounds $4.42\le L/m\le 2.585(2\mu-1)$, centre 7 in $3n+1$ and 5.83 in $5n+1$ | escaping_word_3n+1.md, method_5n1 | Proved for the bounds, Computed for the centre | 10 |
| 167 | $\mu$ in actual cycles falls as $a$ grows: 2, then 1.65, then 1.19 | prediction_13n1 | Computed | 17 |
| 168 | Word count $\binom{k-1}{t-1}$ against denominator size: a gap of 0.050 per division in $3n+1$, 0.0139 in $5n+1$, 0.158 in $13n+1$ | escaping_word_3n+1.md, method_5n1, prediction_13n1 | Proved for the count | 10 |
| 169 | Open question: is residue 0 special for $C \bmod D$ in the father? | escaping_word_3n+1.md | Open | 20 |
| 170 | The escaping word: every word in the Collatz space meets a power of 2; if it never does, it lies outside that space (the author's idea) | working notes | Open | 20 |
| 171 | $C$ is never divisible by 3, and the word fixes the start modulo $3^t$, so multiples of 3 have no predecessor | 3n+1_full_analysis | Proved | 20 |
| 172 | The largest $C$ in a layer settles at $t=3$ from $L=12$, with $4C_{\max}=5D+171$ | 3n+1_full_analysis | Proved | 20 |
| 173 | Barina's bound $2^{71}$ with the product equation: any other positive cycle lies above layer $1.86\times10^{11}$ | 3n+1_full_analysis, saw-knot notes | literature + Proved | 20 |

### M: Counting law, cutoff layer and visual studies

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 174 | Counting law for native cycles per pair | 7n+61/expectation_counts.py, counting-law | Computed | A |
| 175 | Flaw of the law: it overcounts weak pairs; at $t=1$ a fixed point exists iff $\vert D\vert =b$ | count_law_new | Proved for $t=1$, Computed for the rest | A |
| 176 | Proposed fix: exact counting for small $t$ | count_law_new | Open | A |
| 177 | Test on 11,283 new systems; the single birth sits at the heaviest pair in 92% | count_law_new | Computed | A |
| 178 | The author's conjecture: every system has a cutoff layer $L^*$ after which there are only ruminations | working notes, cutoff_layer_report | Open | 16 |
| 179 | $L^*$ exists in the computed range but is not monotone: $3n+23$ gives births at 7 and 69 | cutoff_layer_report | Computed | 16 |
| 180 | Deep births such as $7n+433$ at $L=69$ | cutoff_layer_report | Computed | 16 |
| 181 | The ridge $k=2t$ and the layer dissection | cutoff_layer_report | Computed | 16 |
| 182 | Circle rotation, the two growth moves, concentric circles and the coset law | cutoff_layer_report | Proved | 16 |
| 183 | Fertile rays | cutoff_layer_report | Computed | 16 |
| 184 | M and D circles, necklaces, radial reading, outer rings and the common sector grid | cutoff_layer_report | Computed | 16 |
| 185 | D-block edges in $3n+5$ and their length differences do not single out born cycles | cutoff_layer_report §17, 3n+5 notes | Computed | 19 |
| 186 | Idea of a binary representation of the system (queued, then realised for Mersenne) | working notes, mersenne_all_tools | Proved for Mersenne | 18 |

### N: Sterility sieve and inverse search

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 187 | Total-sterility criterion: the system is sterile up to $L$ iff no support $\beta$ of the root $a$ divides $b$ | sterility.md, paper sterile_systems_sieve | Proved | 8 |
| 188 | Support generators for each root, and their table | generators_by_system.csv | Computed | 8 |
| 189 | Inverse search from the divisors of $b$, and its validation | sterility/inverse | Computed | 8 |
| 190 | Why sterility follows the last birth: the numerator cannot supply the primes of $D'$ | sterile_after_last_birth.md, sterility_cause.md | Proved for the relations, Computed for the anatomy | 16 |
| 191 | The deep 13 study | sterility/deep13 | Computed | 17 |
| 192 | Effort comparison in MD words: the hybrid reads about one word in $10^{186}$ in $17n+251$ | sterility/effort | Computed | 15 |
| 193 | Diagrams of the three methods on $17n+251$ | scan_methods_17n251.png | Tool / method | 15 |

### O: Birth lattice

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 194 | A native cycle needs $b\mid 2^k-a^t$, so births lie on a lattice whose index is the size of $\langle 2,a\rangle$ modulo $b$ | paper birth_lattice, random100_report | Proved | 9 |
| 195 | No birth before the first lattice point; 31 of 76 are born exactly there ($3n+703$ at 54) | random100_report | Proved for the first, Computed for the second | 9 |
| 196 | Counting on lattice points, $E_{nat}$, and predictions registered before each draw (100, 100, 500) | random100_report | Computed | A |
| 197 | $a$, $\delta$, band centre and size of $b$ do not rank systems | random100_report | Computed | 9 |
| 198 | At $b=1$ the lattice is every pair: it explains differences between children but gives no obstruction for the father | random100_report | Proved | 9 |

### P: Pure Mersenne systems

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 199 | Mersenne identity $a(b+2^r u)+b=2^r(au+b)$ and self-similarity | mersenne_all_tools, paper mersenne_pure_systems | Proved | 18 |
| 200 | Letter law $q=v_2(n-b)$ when it is less than $r$ | mersenne_all_tools | Proved | 18 |
| 201 | Binary picture: $-b/a$ is $b$ repeated in blocks of $r$ bits | mersenne_all_tools | Proved | 18 |
| 202 | Single descent class: the largest element of a cycle is $\equiv b \pmod{2^r}$, plus the rule for the negative side | mersenne_all_tools, mersenne_scanner | Proved | 18 |
| 203 | Ray theorem $k=rt$ | mersenne_all_tools | Proved | 18 |
| 204 | Closed form of $\beta$ on two-letter ray words | mersenne_all_tools | Proved | 18 |
| 205 | Divisibility condition for the primes of $2^r+1$ | mersenne_all_tools | Proved | 18 |
| 206 | Peak tracer: always stops, and is complete for every cycle whose peak is below the bound | mersenne_all_tools | Proved | 15 |
| 207 | Peak bound per layer, $b\,C_{\max}/\vert D\vert $ | pure Mersenne notes | Proved | 15 |
| 208 | Law of fertile layers $L=t(r+1)+e$ and the window for $e$ | fertile_layers_vs_r.md | Proved | 18 |
| 209 | The first positive fertile layer is always $r+1$ (one more for each $r$) | fertile_layers_vs_r.md | Proved | 18 |
| 210 | Share of the ray rises from 27% to 99% | fertile_layers_vs_r.md | Computed | 18 |
| 211 | Negative fertility for $a=63,127$ only at multiples of $2^r-1-2^j$ | mersenne_all_tools | Computed | 18 |
| 212 | Census of 587 systems and 1,985 cycles; no cycle between 300 and 1000 | mersenne_all_tools | Computed | 18 |
| 213 | Table of Eliahou's condition for Mersenne systems | paper mersenne_pure_systems | Computed | 18 |
| 214 | Layer-first scanning | pure Mersenne notes | Tool / method | C |
| 215 | Open: cycles whose peak is above the bound while their minimum is below it | mersenne_all_tools | Open | 18 |

### Q: Injection for any divisor $h$

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 216 | Reduced map $U(n)=(An+B)/h^{e}$ with $e\ge0$, $D=h^t\Delta$, and full cancellation of $h^t$ | injection_general_h | Proved | 5 |
| 217 | The three branches: coprime, blocked and shared | injection_general_h | Proved | 5 |
| 218 | The blocked branch has only the fixed point $B/(1-A)$ | injection_general_h | Proved | 5 |
| 219 | Zero-run condition $h\nmid B(1+A+\dots+A^{m-1})$ | injection_general_h | Proved | 5 |
| 220 | Length law $G_0/\gcd(G_0,B)\mid t$ with $G_0=\gcd(h-1,A-1)$ | injection_general_h | Proved | 5 |
| 221 | Resonance case $\vert A\vert ^t=h^K$ | injection_general_h | Proved | 5 |
| 222 | Examples $(15,3,3)$, $(14,35,7)$, $(6,30,6)$ and $(21,210,7)$ | injection_general_h, worked-example notes | Computed | 5 |
| 223 | The six steps before analysis | worked-example notes | Tool / method | 5 |
| 224 | In $(21,70,7)$ the factor 2 never leaves the support | word_shape_from_divisors | Proved | 11 |
| 225 | Open: closed form for the shared part of $\hat\beta$, and the law for the power of 2 in $\hat C$ | injection_general_h, word_shape_from_divisors | Open | 5 |
| 226 | Reversing the direction of injection: $\beta$ from the root instead of reducing $D$ by $b$ | injection_method_v2 | Proved | 5 |

### R: Purity and producing systems

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 227 | Production rule for pure systems for any $a,b,h$ | no_mm_selection_conditions | Proved | 2 |
| 228 | Every No-MM system has one pure partner; cycles scale by $b/b^{*}$ | no_mm_selection_conditions | Proved | 2 |
| 229 | Factors of $h$ cannot be removed: dividing them out spoiled the cycles in 2,210 of 2,274 cases | no_mm_conditions_test | Computed | 2 |
| 230 | Historical correction: the condition $\gcd(a,b)=1$ wrongly removed every $h\ge3$ | no_mm_selection_conditions | Definition | D |

### S: Word shape from divisors

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 231 | Fixing the divisors shrinks the denominator: $\hat\beta\mid B$ iff $\Delta'\mid\hat C$ | word_shape_from_divisors | Proved | 11 |
| 232 | Every allowed divisor is a child system $U_d(m)=(Am+d)/h^e$ | word_shape_from_divisors | Proved | 6 |
| 233 | Phase walk for each prime power: only the visit histogram decides | word_shape_from_divisors, divisor_m_word_shape | Proved | 11 |
| 234 | All primes together form a finite automaton on $\hat C \bmod \Delta'$ | word_shape_from_divisors | Proved | 11 |
| 235 | Shift law $\hat C(w')-\hat C(w)=(h-1)A^{t-1-j}h^{s_j}$ | layer_positions | Proved | 11 |
| 236 | Divisor forced on the layer, $\gcd(\Delta,\hat C,h-1)$, equal to 1 when $h=2$ | layer_positions | Proved | 11 |
| 237 | Position equation: $s_j$ is fixed modulo $\mathrm{ord}_p(h)$ | layer_positions | Proved | 11 |
| 238 | Example $7n+b$ at $t=3,k=9$: the only word is $(3,3,3)$ | layer_positions | Computed | 11 |
| 239 | A repeated word inherits the support of its base | layer_positions | Proved | 11 |
| 240 | Rule for $m\mid C$ for any odd $m$; the last letter does not enter $C$ | divisor_m_word_shape | Proved | 11 |
| 241 | A prime dividing $a$ never divides $C$ | divisor_m_word_shape | Proved | 11 |
| 242 | Hexagon rule for 7 with $a=3$: $M_0+3M_1+2M_2\equiv0 \pmod 7$ | divisor_m_word_shape | Proved | 11 |
| 243 | The number 49: about one in seven of the 7-words lifts to it | divisor_m_word_shape | Computed | 11 |
| 244 | For $m$ to leave the support we need $2^k\equiv a^t \pmod m$ | divisor_m_word_shape | Proved | 11 |
| 245 | Open: the number of words in a layer whose numerator is divisible by $p$ | layer_positions | Open | 11 |
| 246 | Rule of the cycle-equation space: $D>0$, $C>D$, middle channel | working notes | Definition | 3 |

### T: Structural saw knot

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 247 | Product identity $2^k=\prod(a+b/n_i)$ and $C(Q_i)/D=n_i/b$ | saw_knot_structural_cutoff | Proved | 4 |
| 248 | Window inequality $t\log_2 a<k\le t\log_2(a+b/m)$ | saw_knot_structural_cutoff | Proved | 16 |
| 249 | Split into two cases by a bound $B$: full tracing of minima below $B$, Diophantine candidate layers above it | saw_knot_structural_cutoff | Proved | 16 |
| 250 | Definition of a fertile layer: it holds a new primitive cycle | saw_knot_structural_cutoff | Definition | 16 |
| 251 | $3n+17$: fertile layers 3, 9 and 49 only, up to 122,703; candidates at steps of 665 | saw_knot_structural_cutoff | Computed | 19 |
| 252 | Check of the identity and the window on 5,070 pure systems and 6,527 cycles | saw_knot_structural_cutoff §7 | Computed | 16 |
| 253 | $3n+1$: positive side only layer 3 up to 492,531; negative side 2, 5 and 18 up to 287,453 | saw_knot_structural_cutoff §8 | Computed | 20 |
| 254 | The saw knot is Eliahou's argument; his three smallest lengths come out exactly | algorithms_comparison | Proved | 16 |
| 255 | Open: case 2 on all candidate layers, and stopping the tracing when $a\ge5$ | saw_knot_structural_cutoff | Open | 16 |

### U: Programs and algorithms

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 256 | Search from the smallest element, cyc.c | cutoff_layer | Tool / method | 15 |
| 257 | Necklace explorer: Lyndon words only, with the Möbius count | necklace_explorer | Proved | 15 |
| 258 | Hybrid tree: one tree for every $b$ | hybrid_explorer | Tool / method | 15 |
| 259 | Divisor-first with meet-in-the-middle | relation_injection_scanner | Tool / method | 15 |
| 260 | Injection scanner: reduction, skipping $\gcd(x,a)>1$, rotation by the largest letter | relation_injection_scanner | Tool / method | 15 |
| 261 | Method comparison program, MethodCompare | method_compare | Tool / method | C |
| 262 | Phone page, Cycle Explorer | android_app | Tool / method | C |
| 263 | Windows programs: hybrid, necklace and Mersenne scanner | hybrid_explorer, necklace_explorer, mersenne_scanner | Tool / method | C |
| 264 | Effective-nuclei scanner from the AI-assisted source study | effective_nuclei_scanner | Tool / method | 18 |
| 265 | Comparing our algorithms with published ones | algorithms_comparison | Definition | F |
| 266 | Baker's method is not used here, and the problem of combining it with the support sieve | algorithms_comparison | Open | F |

### V: Applied systems

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 267 | The eight-step method | 5n+1_method_test | Tool / method | 17 |
| 268 | $5n+1$: cycles 1, 13, 17 and the point $-1$; rank one settled up to $r\le10^{30}$ (certificate corrected 2027-01-01: bound $2^{-102}$, not $2^{-25}$) | method_5n1 | Proved | 17 |
| 269 | The rank-two window in $5n+1$ closes near $L=24$ | method_5n1 | Computed | 17 |
| 270 | $13n+1$: twelve predictions, no cycle up to $L=10000$, and the bound $x_{\min}\le136925$ | prediction_13n1 | Proved for the bound, Computed for the scan | 17 |
| 271 | $5n+27$: eleven cycles up to $L=3000$ | 5n+27_full_analysis | Computed | 19 |
| 272 | $7n+45$ with every tool | system_7n45 | Computed | 19 |
| 273 | $7n+61$: one native cycle at $(13,37)$; $k\equiv49t \pmod{60}$ so the layer is a multiple of 10 | system_7n61 | Proved | 19 |
| 274 | $7n+79$: $D=79$, so every word of that pair closes | system_7n61 | Proved | 19 |
| 275 | Residue 0 is not avoided at a single prime ($7n+61$ breaks the $7n+45$ rule) | system_7n61 | Computed | 19 |
| 276 | $3n+5$: natives 1, 19, 187 and 347, 23 from mixing, and $\vert D\vert =5$ in layers 4 and 8 | cutoff_layer_report | Proved | 19 |

### W: The three-channel paper (Word)

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 277 | General formula for the largest $C$ for any $a,b,h$, and the case $a=h$ | original manuscript, three_channel_framework | Proved | 1 |
| 278 | Converting a word that starts with a division into one that starts with a multiplication | original manuscript | Proved | 1 |
| 279 | Deriving $C$ from $t=1,2,3$, and the tree of the first six layers | original manuscript | Definition | 1 |
| 280 | Channel-by-channel analysis of $5n+1$ | original manuscript | Proved with correction | 17 |
| 281 | Corrections: the $(10,5,5)$ example gives $-1$, $A_2=1$, the 13-cycle sits on the edge, $-17$ lies in the middle channel | three_channel_framework | Proved | 1 |
| 282 | Both edge channels reduce to $D\mid 2^{k-t}-1$, so one theorem closes both | three_channel_framework | Proved | 1 |

### X: Pair transfer (paper of July 2026)

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 283 | Pair transfer as the mandatory first stage: $F_L$ formal paths, then $F_{L-1}$ completed words, then the envelope $E_L$, then the active pairs $A_L$, then primitive nuclei | Pair_Transfer_Framework | Proved | 3 |
| 284 | Formal paths at $(t,k)$ allowed to end with M number $\binom{k}{t-1}$ and sum to $F_L$; completed words sum to $F_{L-1}$ | Pair_Transfer_Framework §3 | Proved | 3 |
| 285 | Closed pair envelope $a^t<2^k\le(a+b)^t$ from positivity and the product identity, with its count at fixed $t$ | Pair_Transfer_Framework §5.1 | Proved | 4 |
| 286 | Layer form of the envelope, $\lceil L/(1+\log_2(a+b))\rceil\le t\le\lceil L/(1+\log_2 a)\rceil-1$, and its explicit size (ceiling on the right; corrected 2027-01-01) | Pair_Transfer_Framework §5.2 | Proved | 9 |
| 287 | Adaptive envelope once the least nucleus is known to be at least $M$ | Pair_Transfer_Framework §5.3 | Proved | 16 |
| 288 | Exact active-pair set: $N=D/\gcd(D,b)$ divides $S_Q$ for some word | Pair_Transfer_Framework §6 | Proved | 4 |
| 289 | Pair support spectrum $\Sigma_a(t,k)$ meets the divisors of $b$ | Pair_Transfer_Framework §6.1 | Proved | 8 |
| 290 | Rotation identity $aS_Q+D=2^{q_1}S_{\rho(Q)}$ and exact transfer: the support condition always gives a genuine positive odd cycle | Pair_Transfer_Framework §7 | Proved | 4 |
| 291 | A pair is a container, not an orbit: it may be empty or hold several primitive cycles | Pair_Transfer_Framework §11 | Definition | 4 |
| 292 | Residue dynamic programme $R_{j,s}$ modulo $N$ for each pair, with back-pointers to witness words | Pair_Transfer_Framework §8 | Tool / method | 15 |
| 293 | Layer-by-layer scan order: envelope, residue test, witnesses, rotations, primitive and inherited status | Pair_Transfer_Framework §8 | Tool / method | 15 |
| 294 | Guaranteed Mersenne backbone: the ray $\{(m,rm)\}$ is always active | Pair_Transfer_Framework §9 | Proved | 18 |
| 295 | $15n+31$ through layer 20: fixed point 31 at $(1,4)$; at $(2,8)$ $D=31=b$ so all seven words close (three 2-cycles); $(3,12)$ only through $(4,4,4)$; no new primitive in layers 11 to 20 | Pair_Transfer_Framework §10 | Computed (rechecked: only ray pairs active up to $L=40$) | 18 |
| 296 | Conjecture $A_{15,31}=\{(m,4m)\}$ | Pair_Transfer_Framework §12 | Open | 18 |

### Y: Tail-family law (paper of 28 July 2026)

| # | Idea | Source | Status | Art. |
|:-|:----------------------------|:----------|:-----|:--|
| 297 | Tail law $h^{q_t}m\equiv b \pmod a$ for every rotational state | Tail_Family_Law §3.1 | Proved | 5 |
| 298 | Effective tail period $\omega_{\mathrm{eff}}=\mathrm{ord}_{a/\gcd(a,b)}(h)$ | Tail_Family_Law §3.2 | Proved | 5 |
| 299 | Families for any $h$ by the Chinese remainder theorem modulo $ah$, at most $(h-1)\omega_{\mathrm{eff}}$ lines | Tail_Family_Law §3.2 | Proved | 5 |
| 300 | Non-coprime case: solvable only if $\gcd(h^{q_t},a)\mid b$, then classes modulo $\mathrm{lcm}(a/g_q,h)$ | Tail_Family_Law §3.3 | Proved | 5 |
| 301 | Product fingerprint of the cycle states $\prod n_i\equiv b^t h^{-k} \pmod a$ | Tail_Family_Law §4 | Proved | 4 |
| 302 | Fingerprint $C_Q\equiv b\,h^{k-q_t} \pmod a$, the same read from both sides of the cycle equation | Tail_Family_Law §5 | Proved | 5 |
| 303 | Family equation $C_Q=(h^k-a^t)(ahs+\rho)$ | Tail_Family_Law §6 | Proved | 5 |
| 304 | Continuous normalisation $H_{Q,r}=s$: legal families become horizontal integer levels | Tail_Family_Law §6, §10 | Definition | 16 |
| 305 | Algorithm and table of binary tail families for $(3,1),(5,1),(7,5),(9,3),(15,1)$ | Tail_Family_Law §8 | Tool / method | 5 |
| 306 | Collatz: exactly two families, $m\equiv1$ or $5 \pmod 6$, by the parity of $q_t$ | Tail_Family_Law §9 | Proved | 20 |
| 307 | Collatz fingerprints: $C_Q\equiv1$ or $5 \pmod 6$, and $\prod n_i\equiv2^{-k} \pmod 3$ | Tail_Family_Law §9.5 | Proved | 20 |
| 308 | Mersenne $a=2^r-1$ with $\gcd(a,b)=1$: exactly $r$ binary tail families | Tail_Family_Law §12 | Proved | 18 |
| 309 | Research direction: scanner that generates tail families before words, and splitting the $C$-spectrum by tail phase | Tail_Family_Law §12 | Open | 15 |
| 310 | Research direction: distance between real branches and the integer levels after the last fertile layer | Tail_Family_Law §12 | Open | 16 |
| 311 | Research direction: a mixing law that preserves the tail family of the last block | Tail_Family_Law §12 | Open | 7 |

## Items that had no place in draft 2

In draft 2, **81 items** had no explicit place. Draft 3 therefore adds four articles and an appendix, and widens one article:

- Article 3: Word and layer: items 20, 21, 22, 23, 24, 27, 28, 29, 30, 31, 32, 33, 38, 246.
- Article 11: The denominator, its divisors and the shape of the word (widened from the positions article): items 53, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 224, 231, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245.
- Article 12: Numerator generation and absorption: items 74, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 113, 114.
- Article 13: Local and network locks: items 48, 49, 54, 62, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125.
- Article 14: What has been closed by proof: items 36, 90, 128, 129, 130, 131, 132, 133, 134, 135, 136, 142.
- Appendix F: Comparison with the literature: items 265, 266.

After these additions, **no item is left without a place**.

## Number of items per article

| Article | Items |
|:-:|:-:|
| 1 | 12 |
| 2 | 19 |
| 3 | 16 |
| 4 | 17 |
| 5 | 26 |
| 6 | 12 |
| 7 | 13 |
| 8 | 4 |
| 9 | 5 |
| 10 | 8 |
| 11 | 26 |
| 12 | 13 |
| 13 | 14 |
| 14 | 12 |
| 15 | 12 |
| 16 | 28 |
| 17 | 9 |
| 18 | 35 |
| 19 | 8 |
| 20 | 9 |
| A | 5 |
| C | 4 |
| D | 2 |
| F | 2 |
