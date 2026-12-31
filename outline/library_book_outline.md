# Outline of the Exploratory Library as a Book

*Branching integer systems: from the three channels to the saw knot*

Ahmed Abdalmuhsin Abdalsahib, Al-Furat Al-Awsat Technical University, Samawah Technical Institute, ins.ahmd@atu.edu.iq

Draft 3, 31 December 2026 (working outline, open to change)

This is an outline only; no article has been changed. Draft 3 is built on a **complete inventory** of the library's ideas (311 items, in the companion file "Inventory of Ideas"), not on excerpts. Every item in the inventory now has an article or appendix that carries it; no item is left without a place.

Ordering rule: each article answers one question and ends with the question that opens the next. Every definition or theorem is written once, in its own article, and referred to afterwards.

Status of each article: **Ready** = a written article exists and needs revision. **Merge** = its material is spread over several articles. **New** = its material is in analysis notes or the first research bundle, with no library article yet.

**Update (31 Dec, evening):** the two papers "Pair-Transfer Framework" and "Tail-Family Law" were read in full; their 29 ideas are in the inventory and placed in articles 3, 4, 5, 9, 15, 16, 18 and 20. No new article was needed.

**What is new in this draft:** the inventory showed 81 items with no explicit place in draft 2, most of them from the first research bundle. Four articles were therefore added: **Word and layer** (3), **Numerator generation and absorption** (12), **Local and network locks** (13), and **What has been closed by proof** (14). The positions article was widened to include **denominator geometry** (11), and an appendix **Comparison with the literature** was added. The series now has 20 articles.

## The series at a glance

| Art. | Title | Question it answers | Status |
|:-:|:---|:-----|:-:|
| | **Part I: Foundations** | | |
| 1 | The three-channel framework | How are the equations of each layer generated, and where do their constants lie? | Ready |
| 2 | Which systems do we study? | What are the pure No-MM systems for each $h$? | Ready |
| 3 | Word and layer | What does a word carry before we ask about cycles? | New |
| 4 | The cycle criterion | When does a word give an integer cycle? | Merge |
| 5 | The injection method | What happens when the relations between the variables are injected into the cycle equation? | Merge |
| | **Part II: The family** | | |
| 6 | The father and his children | Which cycles are native, inherited or ruminated? | Merge |
| 7 | The mixing law | How is a cycle built from smaller cycles? | New |
| 8 | The sterility and fertility sieve | Which children are fertile and which sterile? | Ready |
| 9 | The birth lattice | In which layers can a native cycle be born? | Merge |
| | **Part III: Inside the middle channel** | | |
| 10 | Blocks and grades | What separates the two edges from the middle? | Merge |
| 11 | The denominator, its divisors and the shape of the word | How do positions fix the divisors of the numerator, and how are the primes of the denominator spread? | New |
| 12 | Numerator generation and absorption | Can the numerator pay everything the denominator demands? | New |
| | **Part IV: The saw knot** | | |
| 13 | Local and network locks | Why does the numerator fail although each factor alone is possible? | New |
| 14 | What has been closed by proof | Which sectors and channels are closed at every depth? | New |
| 15 | Exhaustive search algorithms | How do we enumerate cycles completely? | Ready |
| 16 | The last fertile layer | What fixes the last fertile layer? | New |
| | **Part V: Applications** | | |
| 17 | Calibration on $5n+1$ and $13n+1$ | Do the tools get known roots right? | Merge |
| 18 | Mersenne systems | What does the form $a=2^r-1$ add? | Merge |
| 19 | Children under the microscope | How do all the tools work on one system? | Merge |
| 20 | The root $3n+1$ and the escaping word | What is the shape of the escaping word, and what remains open? | Merge |

## Part I: Foundations

### Article 1: The three-channel framework (opening article)

**Question:** how are the equations of each layer generated from the previous layer, and where do their constants lie?

$$
C=b\sum_{j=0}^{t-1}a^{\,t-1-j}\,h^{\,d_j},\qquad C_{\min}\;\le\;C\;\le\;C_{\max}
$$

and, when $a\neq h$,

$$
C_{\max}(t,k)=b\left[a^{t-1}+h^{\,k-t+2}\,\frac{a^{t-1}-h^{t-1}}{a-h}\right]
$$

1. The branching system and the No-MM rule
2. Deriving $C$ from $t=1,2,3$, and the tree of the first six layers
3. How layers grow: division leaves $C$ unchanged, multiplication changes it, and the count follows Fibonacci ($A_1=A_2=1$)
4. The three channels, the closed forms of the two bounds, and the case $a=h$
5. Converting a word that starts with a division into one that starts with a multiplication
6. The two edges are one condition: both reduce to $D\mid 2^{k-t}-1$
7. The cycle equation, with two examples: $3n+1$ and $5n+1$
8. Alignment with powers of 2: what it proves and what it does not
9. What is proved, and what remains in the middle channel

**Source:** three_channel_framework (from the original manuscript, which stays untouched), with its marked repairs.

**Hands over to 2:** the framework works on a triple $(a,b,h)$; which triples deserve study?

### Article 2: Which systems do we study?

**Question:** what are the pure No-MM systems for each divisor $h$ chosen by the user?

$$
\bigl(h=2,\ \ a\equiv b \!\!\pmod 2\bigr)\quad\lor\quad\bigl(h\mid a,\ \ h\mid b\bigr)
$$

$$
\mathrm{Cycles}(a,b,h)=p\cdot\mathrm{Cycles}\!\left(a,\frac{b}{p},h\right),\qquad p\mid a,\ p\mid b,\ \gcd(p,h)=1
$$

1. The two branches of No-MM, and the effective form $a=hA,\ b=hB$ for $h>2$
2. Reducing common factors, and why the factors of $h$ cannot be removed
3. Definition of a pure system (P1 and P2), its production rule, and the unique pure partner
4. Two scalings, and the composite-base orbits $(15,3,3)$ and $(6,30,6)$
5. Classifying systems by comparing $a$ with $h^2$: subcritical, critical, supercritical
6. The DD filter and the residue-graph certificate before any scan
7. Designing a system from $a,h$, and the effective system $3^{d}n'=8n+17$

**Source:** no_mm_selection_conditions, the general legality chapter of the research bundle, and the cutoff-method narrative.

**Hands over to 3:** the system is chosen; what is the word for which we write the cycle equation?

### Article 3: Word, layer and the cycle-equation space (new)

**Question:** what does a word carry by itself, before we ask whether it closes a cycle?

$$
2^{k}x_t=a^{t}x_0+C,\qquad N(t,k)=\binom{k-1}{t-1}
$$

1. The path formula; open words and closed words
2. The number of words in a pair, and the number of primitive necklaces
3. Every word has a unique start class modulo $2^{k+1}$
4. The fingerprint of $C$: the word is read back from its numerator
5. The three regions of a pair, and the strip wholly above the denominator with width $W_t$
6. Transform space and cycle-equation space: we work where $D>0$ and $C>D$
7. The birth window, and the excursion from the minimum
8. Even and odd towers; central and horizontal paths
9. Pair transfer: $F_L$ formal paths, then $F_{L-1}$ completed words, then the envelope, then the active pairs

**Source:** the word and layer chapters of the research bundle, the master ledger of the saw knot, and the cycle-equation space rule (31 Dec).

**Why added:** these tools are used in every part and had no single home.

**Hands over to 4:** we know the word; when does it close an integer cycle?

### Article 4: The cycle criterion

**Question:** when does a word give an integer cycle?

$$
C=b\,\bar C,\qquad D=2^{k}-a^{t},\qquad \beta(w)=\frac{|D|}{\gcd\left(|D|,\bar C\right)}
$$

The word gives an integer cycle if and only if

$$
\beta(w)\mid b
$$

and the product identity links numerator and denominator through the elements of the cycle:

$$
2^{k}=\prod_{i=0}^{t-1}\left(a+\frac{b}{n_i}\right),\qquad \frac{\bar C(Q_i)}{D}=\frac{n_i}{b}
$$

1. Separating $b$ from the numerator: the root numerator $\bar C$ belongs to the father alone
2. Every word gives a rational cycle; the integer ones are those whose denominator collapses
3. The rotation law; repetition multiplies numerator and denominator by the same factor
4. Matrix form: the determinant equals the denominator, and the Smith form has order $\beta$
5. The phase walk: product and zero-sum conditions
6. The height polynomial when $\gcd(t,k)=1$
7. The product identity, the closed pair envelope $a^t<2^k\le(a+b)^t$, and the window inequality
8. Exact transfer: the rotation identity $aS_Q+D=2^{q_1}S_{\rho(Q)}$ turns the support condition into a genuine odd cycle; a pair is a container, not an orbit
9. The product fingerprint of the states, $\prod n_i\equiv b^t h^{-k} \pmod a$

**Source:** sterile_systems_sieve (section 3), Pair_Transfer_Framework, Tail_Family_Law (section 4), the rational-cycle and matrix chapters of the research bundle, and saw_knot_structural_cutoff (section 2).

**Hands over to 5:** the criterion compares $\beta$ with $b$; what do the relations between the variables impose before any word is chosen?

### Article 5: The injection method

**Question:** what happens when we inject the shared relations among $a,b,h,C,D,\beta$ into the cycle equation?

$$
\beta\mid b\iff \frac{|D|}{\gcd(|D|,b)}\ \Big|\ \bar C,\qquad \gcd(\bar C,2a)=\gcd(D,2a)=\gcd(\beta,2a)=1
$$

$$
\Delta=h^{K}-A^{t},\qquad n=\frac{B\,\hat C}{\Delta},\qquad \frac{G_0}{\gcd(G_0,B)}\ \Big|\ t,\quad G_0=\gcd(h-1,A-1)
$$

1. The idea of injection, and the table of positions A to H for each prime
2. Reversing the direction: $\beta$ from the root instead of reducing $D$ by $b$
3. The fixed relations: $\bar C\equiv 2^{d_{t-1}} \pmod a$ and $\gcd(x,a)=1$
4. The layer rule $p\mid D\iff 2^k\equiv a^t \pmod p$, and lifting the exponent along a ray
5. The exact sieve of the middle channel, and layer injection
6. Generalisation to every $h$: the three branches, the blocked branch, and resonance
7. The zero-run condition and the length law
8. The six steps, with the worked example $(21,210,7)$
9. The tail-family law $h^{q_t}m\equiv b \pmod a$: effective period $\mathrm{ord}_{a/\gcd(a,b)}(h)$, families modulo $ah$, the non-coprime case, and the family equation
10. The limit of the method: it locates the difficulty but does not close it

**Source:** injection_general_h, injection_method_v2, Tail_Family_Law, the cutoff-method narrative, and the prime-injection chapter of the research bundle.

**Its role in the book:** every later article opens with a paragraph stating the relations injected into its equations.

**Hands over to 6:** the relations belong to the root first, and $b$ enters only through its divisors; what is the kinship between systems sharing a root?

## Part II: The family

### Article 6: The father and his children

**Question:** which cycles are native, and which are inherited or ruminated?

A native cycle:

$$
\beta=b
$$

An inherited cycle, which is the cycle of the smaller child $an+\beta$ multiplied by $b/\beta$:

$$
\beta\mid b,\qquad \beta<b
$$

1. The root $an+1$ and its children; every allowed divisor is a child system
2. Native and inherited, and three meanings of inheritance
3. Rumination: repeating a word changes neither the start nor the support
4. Roles: generator, inheriting generator, inheritor only, empty; and the six axes
5. Father rigidity, lift towers ($61\to27$) and vertical extension
6. The registry of children of $a=5$, and a survey across values of $a$
7. The inheritance test: any proof for $3n+1$ must use $b=1$

**Source:** the support and classification chapters of the research bundle, escaping_word_3n1 (section 3), method_5n1, and word_shape_from_divisors.

**Hands over to 7:** an inherited cycle comes from a smaller system; where does the word of a native cycle come from?

### Article 7: The mixing law

**Question:** how is a cycle built from smaller cycles, and when does mixing give an integer?

$$
C(UV)=a^{t_V}\,C(U)+2^{k_U}\,C(V),\qquad D(UV)=a^{t_V}\,D(U)+2^{k_U}\,D(V)
$$

$$
n_{UV}=\frac{\lambda_U\,n_U+\lambda_V\,n_V}{\lambda_U+\lambda_V},\qquad \lambda_U=a^{t_V}D(U),\quad \lambda_V=2^{k_U}D(V)
$$

1. The space of rational cycles, and activation
2. The concatenation law and the signed mixing law
3. Atoms $n_{(q)}=b/(2^q-a)$, and decomposing every cycle into atoms
4. Examples: $7n+79$, $7n+41$, $7n+5$ and $3n+1$
5. Composite and atomic by signed support (648 composite against 48 atomic)
6. The falsified strong claim: mixing alone is not enough for a birth
7. Hull exclusion in $7n+5$, the weight-divisibility test, and the ray of a block with a fixed tail
8. Open: finiteness of support atoms

**Source:** the manuscript on rational cycles and the mixing law in the research bundle, the fractional mixing study, and section 16 of cutoff_layer_report.

**Hands over to 8:** mixing makes every word; the rare event is the collapse of the denominator. In which systems does it happen?

### Article 8: The sterility and fertility sieve

**Question:** what separates a totally sterile system from a fertile one?

$$
\{\,d:\ d\mid b\,\}\cap S_a=\varnothing,\qquad S_a=\{\beta(w)\}
$$

1. The support set $S_a$ belongs to the root alone
2. The fertility and sterility theorem, and the smallest generators $|2^k-a|$
3. Inverse search from the divisors of $b$ to the word, and its validation
4. The check on 20,268 cases, then the deep check
5. What remains open: avoiding the sieve at every length

**Source:** sterile_systems_sieve, sterility_cause, sterility/inverse.

**Hands over to 9:** we know who gives birth; where?

### Article 9: The birth lattice

**Question:** at which pairs $(t,k)$ can a native cycle be born?

$$
2^{k}\equiv a^{t}\!\!\pmod b,\qquad t\log_2 a<k\le t\log_2(a+b)
$$

1. The lattice and its index: the size of the group $\langle 2,a\rangle$ modulo $b$
2. No birth before the first lattice point
3. Primes along a single ray
4. Two examples: $7n+45$ and $7n+61$
5. Why the lattice is complete when $b=1$, so it forbids nothing in $3n+1$
6. The layer form of the pair envelope and its explicit size

**Source:** birth_lattice_random_systems, and the lattice theorems in system_7n45 and system_7n61.

**Hands over to 10:** the lattice fixes the layer; which word inside the layer?

## Part III: Inside the middle channel

### Article 10: Blocks and grades

**Question:** what structurally separates the two edges from the middle?

$$
r=v_2\bigl((a-2)x+b\bigr),\qquad D\,s_1=S_m
$$

$$
\frac{1+\kappa}{\kappa-1}\ \le\ \frac{L}{m}\ \le\ (1+\kappa)(2\mu-1),\qquad \kappa=\frac{k}{t}
$$

1. The block law for every $an+b$, and the extra mod-3 condition when $a\ne3$
2. The dual formula: the denominator divides a weighted sum of Mersenne numbers
3. The grade $m$, the $s$-form, and the grade-2 census and windows
4. The two bound words are rotations of one grade-1 word
5. The $L/m$ band, and the fall of $\mu$ as $a$ grows
6. Word count against denominator size

**Source:** escaping_word_3n1, method_5n1, prediction_13n1.

**Hands over to 11:** inside the middle, words differ only by positions; what do positions do to the denominator and its divisors?

### Article 11: The denominator, its divisors and the shape of the word (widened)

**Question:** how are the primes of the denominator spread, and how do letter positions fix the divisors of the numerator?

$$
\hat C(w')-\hat C(w)=(h-1)\,A^{\,t-1-j}\,h^{\,s_j},\qquad m\mid \bar C\iff\sum_{i=0}^{t-1}a^{-i}\,2^{\,d_i}\equiv0\!\!\pmod m
$$

1. Denominator geometry: the cone, the head machine, the ratio machine, and the chain at fixed $k$
2. Denominator renewal, and common divisors of adjacent denominators
3. The lattice where a prime appears, lifting the exponent, Zsigmondy's limits, and the atlas for $a=5$
4. Cyclotomic factorisation when $\gcd(t,k)>1$
5. The shift law and the divisor forced on the layer
6. The position equation for each prime, and the phase walk: the visit counts decide
7. The shape of words for 7, 49 and any odd number, and the finite automaton for all primes together
8. The layer where the denominator opens versus the layer of first birth: "denominator fertility persists; native fertility dies"

**Source:** the denominator-geometry chapter of the research bundle, and the three word_shape notes.

**Hands over to 12:** the denominator demands its primes; can the numerator pay them?

### Article 12: Numerator generation and absorption (new)

**Question:** how is the numerator generated from layer to layer, and when does it absorb all the primes of the denominator at once?

The weighted defect between denominator and numerator:

$$
E=D-\bar C
$$

1. The numerator recursion: carried branch and added branch, with the example $11n+7$
2. New shells and their number $\binom{k-2}{t-2}$, and the finite-state machine
3. The fingerprint polynomial at the current denominator
4. The prime deficit profile
5. Single and joint absorption: hitting each factor alone is not enough
6. The $2(a-2)$ divisor law and the formal exchange of the two bases
7. Support pressure $\chi$ and the weighted defect; an old repair creates a new demand (the word $(7,4,5,1)$)
8. The prime factory and the tracks of numerator primes

**Source:** the numerator-generation chapter of the research bundle, the master ledger of the saw knot, and the latest Mersenne file of the bundle.

**Why added:** this is the other side of the cycle equation, and it was buried in the bundle.

**Hands over to 13:** when the numerator fails, what shape does the failure take?

## Part IV: The saw knot

### Article 13: Local and network locks (new)

**Question:** why does a word fail to close even though each prime factor of the denominator can be hit alone?

1. The local lock: a factor that no word hits
2. The network lock: the factors never meet in one word
3. The target decoder $\bar C=mM$
4. The completion defect $\Omega$, the minimal conflict bundle and its death depth
5. The reference example $7n+5$ at $(14,40)$, and the denominator chase up to $L=80$
6. The inverse lock, the killing trunk, and the small-rank renewal lock
7. The path $H$ and the three returns, and the collision theorem in $5n+1$

**Source:** the master ledger of the saw knot, the completion-defect bridge for $7n+5$, and the local-lock conversation.

**Hands over to 14:** where a lock holds at every depth, the sector closes; what has closed?

### Article 14: What has been closed by proof (new)

**Question:** which channels and sectors are closed at every depth, and why is there no single universal cutoff?

1. Local extremes hit finitely many pairs (Matveev)
2. $3n+5$: the wedge $5/3<k/t<2$, and all $\Delta$ lines, the last being $L=8\Delta$
3. $15n+31$: closing $k/t\ge211/54$; $5n+13$; $3n+7$ and $3n+11$
4. Twenty Mersenne systems with $b=1$
5. For each fixed $t$, finitely many pairs; the shadow channel
6. Sieve limits: no uniform cutoff for all $b$, and fixed prime screens are not enough
7. A channel cutoff is not a system cutoff

**Source:** the closure chapters of the research bundle, and the master ledger.

**Hands over to 15:** what is not closed by proof is enumerated by computation; how do we enumerate completely?

### Article 15: Exhaustive search algorithms

**Question:** how do we enumerate cycles completely, and what was known before us and what is new?

$$
n_{\min}\ \le\ \frac{b}{2^{k/t}-a}
$$

1. Search from the smallest element
2. Necklaces: Lyndon words and the Möbius count
3. The hybrid tree: one tree for all values of $b$
4. Divisor-first with meet-in-the-middle, and the relation-injection scanner
5. The peak tracer and the peak bound per layer
6. The residue dynamic programme for each pair, and the layer-by-layer scan order
7. Effort comparison in MD words

**Source:** algorithms_comparison, mersenne_pure_systems, sterility/effort.

**Hands over to 16:** the search stops at a layer; what happens after it?

### Article 16: The last fertile layer

**Question:** what link between $C$ and $D$ fixes the last fertile layer $L^{*}$?

$$
0<k-t\log_2 a<t\log_2\!\left(1+\frac{b}{aB}\right)
$$

1. Definition of a fertile layer, and the author's conjecture that $L^{*}$ exists for every system
2. The data: $L^{*}$ is not monotone ($3n+23$ gives births at 7 and 69)
3. The visual studies: circles, rays, necklaces and the sector grid
4. Why sterility follows the last birth: the numerator cannot supply the primes of $D'$
5. The two cases: a small minimum is traced, or every element is large
6. Example $3n+17$: below $122{,}703$ the fertile layers are only $3,9,49$
7. The check on 5,070 pure systems, and the link with Eliahou's argument
8. Continuous normalisation: legal tail families as horizontal integer levels
9. The open core: residue zero

**Source:** saw_knot_structural_cutoff, sterile_after_last_birth, cutoff_layer_report, mersenne_systems_sawknot.

**Hands over to 17:** the tools are complete; do they get it right where the answer is known?

## Part V: Applications

### Article 17: Calibration on $5n+1$ and $13n+1$

1. The eight-step method
2. $5n+1$: cycles 1, 13, 17 and $-1$; rank one settled up to $10^{30}$
3. $13n+1$: predictions before computation, and no cycle up to layer 10,000
4. What the difference between the two roots teaches

**Source:** method_5n1, prediction_13n1, deep13.

### Article 18: Mersenne systems

$$
a\,(b+2^{r}u)+b=2^{r}\,(au+b),\qquad L=t\,(r+1)+e
$$

1. The Mersenne identity, the letter law and the binary picture
2. The descent class, and the peak of a cycle for both signs
3. The ray theorem and the balanced classification; the barrier and the layer divisor
4. The law of fertile layers and the rule "first layer $=r+1$"
5. The decisive example $7n+5$ at $L=42$; nuclei and their scanner
6. The census of 587 pure systems, and the large scan of 63,178 systems
7. The guaranteed backbone ray, $r$ tail families, and $15n+31$ through layer 40 with the conjecture $A_{15,31}=\{(m,4m)\}$

**Source:** mersenne_pure_systems merged with mersenne_systems_sawknot and the latest Mersenne file of the bundle.

### Article 19: Children under the microscope

1. $5n+27$: ten inherited cycles and one native
2. $7n+45$, $7n+61$ (layers are multiples of 10) and $7n+79$
3. $3n+5$: natives 1, 19, 187 and 347, and 23 from mixing
4. $3n+17$ and its candidate layers
5. A working template for any new system

**Source:** 5n+27_full_analysis, system_7n45, system_7n61, cutoff_layer_report, saw_knot_structural_cutoff.

### Article 20: The root $3n+1$ and the escaping word

$$
\beta(w)=1\iff D\mid \bar C(w)
$$

1. Where $3n+1$ stands in each of the previous parts
2. $C$ is never divisible by 3; the two tail families $1$ and $5 \pmod 6$; the known cycles $1,-1,-5,-17$
3. the author's idea: every word in the Collatz space meets a power of 2
4. Birth windows for each grade
5. Fertile layers settled: $\{3\}$ on the positive side below $492{,}531$, and $\{2,5,18\}$ on the negative side below $287{,}453$
6. The map of what is open across the whole book

**Source:** escaping_word_3n1, 3n+1_full_analysis, saw_knot_structural_cutoff (section 8).

## Appendices

| Appendix | Content |
|:-:|:---|
| A | The counting law and its flaw; experiments on random systems (estimates, not proofs) |
| B | Unified dictionary of symbols |
| C | Programs, apps and data |
| D | Routes tried and dropped, and the twelve falsified hypotheses |
| E | The original of the opening article as it stands (unpublished manuscript) |
| F | Comparison with the literature: what is known and what is new (new) |

## What must be unified before writing

1. **Meaning of "channel":** "channel" for the layer, "edge" for the pair.
2. **The symbol $C$:** we write $C=b\,\bar C$.
3. **The condition $C>D$:** it means $n>1$ with $C$, and $n>b$ with $\bar C$.
4. **Support:** keep $\beta$ alone and drop $\mu_Q$.
5. **The letter $D$:** for the denominator only.
6. **The word "atomic":** "atom" for a word with one multiplication, "support-atomic" for the other meaning.
7. **The value $h\ge3$:** each article states at its start whether its material holds for every $h$ or only for the family $h=2$.

## Points for discussion

1. **Place of $3n+1$:** at the end, because every part adds a tool used there.
2. **Size of the series:** 20 articles. It can be cut to 17 by merging 8 with 9, 13 with 14, and 17 with 19.
3. **What to write first:** the dictionary of symbols, then revise article 1 against it, then proceed in order.
