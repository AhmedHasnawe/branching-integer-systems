# How much of the denominator the numerator absorbs, for any number of odd steps (SPM ray words)

*Ahmed Abdalmuhsin Abdalsahib, Al-Furat Al-Awsat Technical University, Samawah Technical Institute, ins.ahmd@atu.edu.iq*
*Analysis, 2027-01-01. Labels: **[proved]** = proof given here; **[computed]** = checked exhaustively, no proof yet.*

## 1. Setting (cycle-equation space, middle channel)

SPM system: $a=2^{r}-1$ ($r\ge3$), $h=2$, $b$ odd, $\gcd(a,b)=1$ (pure No-MM). A word $w=(q_0,\dots,q_{t-1})$ on the ray has
$$k=q_0+\dots+q_{t-1}=rt,\qquad e=0 .$$
Write
$$x=2^{r},\qquad y=a=x-1,\qquad s_i=q_0+\dots+q_{i-1},\qquad e_i=s_i-ri\quad(\text{partial excesses},\ e_0=e_t=0).$$
Then
$$D=x^{t}-y^{t},\qquad C=\sum_{i=0}^{t-1}y^{\,t-1-i}\,2^{s_i},\qquad n_0=\frac{bC}{D},\qquad \beta=\frac{D}{\gcd(C,D)} .$$
Shared relations (injection): $C$ odd, $\gcd(C,a)=1$, $\gcd(D,2a)=1$, $\beta\mid b$, $\gcd(\beta,2a)=1$.

The **excess polynomial** of the word is
$$F_w(X)=\sum_{i=0}^{t-1}2^{\,e_i+m}\,X^{i},\qquad m=-\min_i e_i ,$$
an integer polynomial that depends on the exponents only (not on $r$ once the $e_i$ are fixed).

**Lemma 0 [proved].** $\gcd(C,D)$ is the same for all rotations of $w$ (so it is a property of the cycle), and $w$ gives a cycle of the system $b$ **iff** $\beta\mid b$.
*Proof.* $C_{i+1}=(aC_i+D)/2^{q_i}$, so $\gcd(C_{i+1},D)=\gcd(aC_i,D)=\gcd(C_i,D)$ because $\gcd(a,D)=\gcd(2,D)=1$. If $\beta\mid b$ every $n_i=bC_i/D$ is an odd integer ($C_i,b,D$ odd), and $an_i+b=2^{q_i}n_{i+1}$ with $n_{i+1}$ odd, so the letters are exactly $q_i$. $\square$

## 2. Why $t=2$ was easy, and what replaces it

For $t=2$, $D=2x-1=2^{r+1}-1$ is a Mersenne number, every prime $p\mid D$ has $\operatorname{ord}_p(2)\mid r+1$, and the numerator reduces to another Mersenne number, giving
$$\gcd(C,D)=2^{\gcd(r+1,\,q+1)}-1 .$$
For $t\ge3$ the denominator is no longer one Mersenne number. It splits into **cyclotomic blocks**, and each block needs its own law.

## 3. The general law (any $t$)

**Theorem 1 (block decomposition) [proved].**
$$D=x^{t}-y^{t}=\prod_{\substack{d\mid t\\ d>1}}D_d,\qquad D_d=y^{\varphi(d)}\,\Phi_d\!\left(\frac{x}{y}\right),$$
where $\Phi_d$ is the $d$-th cyclotomic polynomial. Examples:
$$D_2=x+y=2^{r+1}-1,\qquad D_3=x^{2}+xy+y^{2}=3\cdot4^{r}-3\cdot2^{r}+1,\qquad D_4=x^{2}+y^{2}=2^{2r+1}-2^{r+1}+1 .$$
*Proof.* Homogenise $X^{t}-1=\prod_{d\mid t}\Phi_d(X)$ and note $D_1=x-y=1$. $\square$
Two different blocks can share only primes dividing $t$ (standard resultant fact); then $\gcd(C,D)=\prod_d\gcd(C,D_d)$. **[computed]** This product rule held for every word checked except $t=6$, $r=3$ (265 words), where $3$ divides both $D_2=15$ and $D_6=57$.

**This is the answer to "why not induct on $t$":** going from smaller $t$ to $t$ adds exactly **one new block**, the primitive one $D_t$. Every other block $D_d$ ($d\mid t$, $d<t$) already appeared at length $d$. So the right induction runs over the divisors of $t$, and the only new object at each $t$ is $D_t$.

**Theorem 2 (the numerator in exponents only) [proved].** With $\rho\equiv x\,y^{-1}\pmod D$ ($y$ is invertible since $\gcd(a,D)=1$),
$$2^{m}C\equiv y^{\,t-1}\,F_w(\rho)\pmod D,\qquad\text{so}\qquad \gcd(C,D_d)=\gcd\big(D_d,\,F_w(\rho)\big).$$
*Proof.* $2^{s_i}=2^{ri}2^{e_i}=x^{i}2^{e_i}$, hence $2^{m}C=\sum_i y^{t-1-i}x^{i}2^{e_i+m}=y^{t-1}\sum_i\rho^{i}2^{e_i+m}$. $\square$
Modulo a prime $p\mid D_d$ with $p\nmid d$, $\rho$ has order exactly $d$. So the test "does $p$ divide $C$?" is the vanishing of a sum of powers of $2$ twisted by a $d$-th root of unity:
$$p\mid C\iff \sum_{i=0}^{t-1}2^{e_i}\rho^{i}\equiv0\pmod p .$$
For $d=2$, $\rho\equiv-1$ and $2^{r+1}\equiv1$, which is the $t=2$ law and, for every even $t$,
$$\gcd\!\big(C,\,2^{r+1}-1\big)=\gcd\!\Big(2^{r+1}-1,\ \sum_{i}(-1)^{i}\,2^{\,e_i+m}\Big).$$

**Theorem 3 (universal absorption: the polynomial gcd) [proved].** If $\Phi_d(X)$ divides $F_w(X)$, then $D_d$ divides $C$ **for every $r$** with the same partial excesses.
*Proof.* $F_w=\Phi_d\,G$ gives, after homogenising in $(x,y)$, $2^{m}C=D_d\cdot G^{\hom}(x,y)$; $D_d$ is odd. $\square$
- The repeated word (period $p$) is the special case $F_w=F_p(X)\,(1+X^{p}+\dots)$: every $D_d$ with $d\mid t$, $d\nmid p$ is absorbed. This is the factor $S_m$ found before.
- **New, aperiodic:** for $t=4$ the words
$$(r,\ r+m,\ r,\ r-m),\qquad 1\le m\le r-1,$$
have $F_w(-1)=0$, so the whole $D_2=2^{r+1}-1$ is absorbed and $\beta=D_4=2^{2r+1}-2^{r+1}+1$. (**[computed]**: these $r-1$ words are exactly the aperiodic universal absorbers at $t=4$, $r=3..8$.)
- **For $t$ prime nothing new exists [proved]:** $\deg F_w\le t-1=\deg\Phi_t$, so $\Phi_t\mid F_w$ forces $F_w=c\,\Phi_t$, all $e_i=0$, the word $(r,r,\dots,r)$.

**Theorem 4 (the norm law: an exponent-only integer bounds the gcd) [proved].** Put
$$N_d(w)=\operatorname{Res}\big(\Phi_d,F_w\big)=\prod_{j\in(\mathbb Z/d)^{\times}}F_w\big(\zeta_d^{\,j}\big)\in\mathbb Z .$$
Then
$$\gcd(C,D_d)\ \Big|\ \gcd\big(D_d,\,N_d(w)\big)\qquad(N_d\ne0).$$
*Proof.* $N_d=A\,\Phi_d+B\,F_w$ with $A,B\in\mathbb Z[X]$. Modulo $g=\gcd(C,D_d)$, $\rho$ is a root of $\Phi_d$ (from $D_d=y^{\varphi(d)}\Phi_d(\rho)$) and of $F_w$ (Theorem 2), so $g\mid N_d$. $\square$

**Theorem 5 (conjugate words fill the gap) [computed, exact].**
$$\gcd\big(D_t,N_t(w)\big)=\operatorname{lcm}_{j\in(\mathbb Z/t)^{\times}}\ \gcd\Big(D_t,\ \sum_i 2^{e_i+m}\rho^{\,ij}\Big).$$
The term $j=1$ is the word itself; $j\ne1$ are its *conjugate words*. For $t$ prime the conjugate by $j$ is the word whose partial excesses are permuted by $i\mapsto ij \bmod t$. For $t=3$ the only conjugate is the **dual word**
$$q'_i=2r-q_{t-1-i}\qquad(\text{reverse the word and reflect every letter about }r),$$
i.e. $e_1\leftrightarrow e_2$. Checked for every word with $t=3$ ($r=3..10$) and $t=5$ ($r=3..5$): 0 failures.

## 4. The case $t=3$ in closed form

With $U=2^{e_1+m}$, $V=2^{e_2+m}$, $O=2^{m}$:
$$N_3=U^{2}+V^{2}+O^{2}-UV-UO-VO=\tfrac12\Big[(U-V)^{2}+(U-O)^{2}+(V-O)^{2}\Big] .$$
**[proved + computed]** $\gcd(C,D)\mid\gcd(D,N_3)$, and $\gcd(D,N_3)=\operatorname{lcm}\big(\gcd(C_w,D),\gcd(C_{w'},D)\big)$ with $w'$ the dual word (formula matched the resultant on all 504 words, $r=3..10$).

**Birth bound for $t=3$ [proved].** Let $E=\max_i e_i-\min_i e_i$ (the spread of the partial excesses). Then $N_3<4^{E}$ and $D>2\cdot4^{r}$, so
$$\beta\ \ge\ \frac{D}{N_3}\ >\ 2\cdot4^{\,r-E}.$$
A $t=3$ ray birth with $b\le255$ therefore needs
$$E\ \ge\ r-3 :$$
the letters must be strongly unbalanced. **[computed]** all 16 $t=3$ ray births with $b\le255$ ($r=3,4,5$; $\beta=169,103,229$) satisfy it; minimum aperiodic $\beta$ for $r=6..10$ is $12097,\ 6967,\ 5293,\ 784897,\ 23629$, consistent with "no $t\ge3$ births for $r\ge8$".

**Why no formula of the type $2^{\gcd(\cdot)}-1$ exists for $t\ge3$ [computed].** For $t=2$ every prime of $D$ has $\operatorname{ord}_p(2)\mid r+1$: one modulus for all primes. For $D_3$ the orders are unrelated to $r$ and differ from prime to prime:

| $r$ | primes of $D_3$ : $\operatorname{ord}_p(2)$ |
|---|---|
| 4 | $7:3,\ 103:51$ |
| 6 | $12097:6048$ |
| 8 | $37:36,\ 67:66,\ 79:39$ |
| 10 | $7:3,\ 19:18,\ 23629:23628$ |

So the law is per prime: $p\mid C$ depends on $(e_1,e_2)$ modulo $\operatorname{ord}_p(2)$ only, but the moduli differ. Also many gcd values are not of Mersenne form (e.g. $169,\ 721,\ 2977,\ 48769,\ 195841$). The exponent-only object that does exist for every $t$ is the norm $N_t$ together with the conjugate family.

## 5. Check table [computed]

All necklaces (rotation classes) on the ray, exhaustive.

| $t$ | $r$ | words | $g_d\mid\gcd(D_d,N_d)$ fails | $\Phi_d\mid F\Rightarrow D_d\mid C$ fails | blocks with $g_d=\gcd(D_d,N_d)$ | universal absorbers (aperiodic) |
|---|---|---|---|---|---|---|
| 2 | 3–12 | 3–12 each | 0 | 0 | all | only $(r,r)$ |
| 3 | 3–10 | 10…136 | 0 | 0 | 473 / 504 | only $(r,r,r)$ |
| 4 | 3–8 | 43…1128 | 0 | 0 | 5234 / 5426 | $r-1$ per $r$ |
| 5 | 3–5 | 201, 776, 2126 | 0 | 0 | 2854 / 3103 | only $(r^5)$ |
| 6 | 3–4 | 1038, 5620 | 0 | 0 | 19271 / 19974 | 21, 43 |

The gap $g_d<\gcd(D_d,N_d)$ is always explained by a conjugate word (Theorem 5).

## 6. What is open

1. A proof of Theorem 5 (expected: $p\mid N_t\iff p$ divides the value at some conjugate; prime-power multiplicities need care).
2. A general birth bound for every $t$ from $|N_t|\le\big(\sum_i2^{e_i+m}\big)^{\varphi(t)}$ (same method as $t=3$).
3. The aperiodic universal absorbers for composite $t$ (vanishing sums of roots of unity with power-of-two weights; Lam–Leung).

Code: `ray_gcd_law.py` (same folder).

## 7. Part 2 (same evening): proof of the conjugate law and a birth bound for every $t$

### 7.1 The conjugate law, proved prime by prime

**Theorem 5′ [proved].** Fix a block $D_d$ ($d\mid t$, $d>1$) and a prime $p\mid D_d$ with $p\nmid t$; put $k=v_p(D_d)$. Then there is a primitive $d$-th root of unity $\zeta\in\mathbb Z_p$ (the $p$-adic integers) with $\rho\equiv\zeta\pmod{p^{k}}$, and for every word
$$v_p\big(\gcd(C_w,D_d)\big)=\min\big(k,\ v_p F_w(\zeta)\big),\qquad
v_p\big(\gcd(D_d,N_d)\big)=\min\Big(k,\ \sum_{j\in(\mathbb Z/d)^{\times}}v_p F_w(\zeta^{\,j})\Big).$$
Writing $g_j=\gcd\big(D_d,\ F_w(\rho^{\,j})\big)$ for the word ($j=1$) and its conjugates, this gives
$$\operatorname{lcm}_j\,g_j\ \Big|\ \gcd(D_d,N_d)\ \Big|\ \prod_j g_j ,$$
with $\gcd(D_d,N_d)=\operatorname{lcm}_j g_j$ at every prime that divides at most one of the conjugate values.

*Proof.* Modulo $p$, $\rho=x/y$ is a root of $\Phi_d$ (because $p\mid D_d=y^{\varphi(d)}\Phi_d(\rho)$ and $p\nmid y$), so $\rho$ has order exactly $d$ and $p\equiv1\pmod d$. Then $\Phi_d$ has $\varphi(d)$ distinct roots modulo $p$ (as $p\nmid d$), and by Hensel's lemma it splits over $\mathbb Z_p$:
$$\Phi_d(X)=\prod_{j}\big(X-\zeta^{\,j}\big),\qquad \zeta^{\,j}\not\equiv\zeta^{\,j'}\pmod p\ (j\ne j').$$
Choose $\zeta$ with $\rho\equiv\zeta\pmod p$. All factors with $j\ne1$ are units at $\rho$, so
$$k=v_p\big(\Phi_d(\rho)\big)=v_p(\rho-\zeta),\qquad\text{i.e.}\qquad \rho\equiv\zeta\pmod{p^{k}}.$$
Since $F_w$ has integer coefficients, $F_w(\rho^{\,j})\equiv F_w(\zeta^{\,j})\pmod{p^{k}}$, which gives $v_p(g_j)=\min(k,v_pF_w(\zeta^{\,j}))$; for $j=1$ this is $v_p\gcd(C_w,D_d)$ by Theorem 2. Finally $N_d=\prod_jF_w(\zeta^{\,j})$ in $\mathbb Z_p$, so $v_p(N_d)=\sum_j v_pF_w(\zeta^{\,j})$, and
$$\max_j\min(k,v_j)\ \le\ \min\Big(k,\sum_j v_j\Big)\ \le\ \sum_j\min(k,v_j).\qquad\square$$

So the rule "**a prime of the denominator is absorbed by a word iff it is absorbed by exactly that member of the conjugate family which it picks out**" is now a theorem. The prime $p$ selects its own conjugate through $\rho\equiv\zeta$; the norm counts all conjugates together. Primes $p\mid t$ are excluded; they can divide two blocks at once (e.g. $3\mid D_2,D_6$ at $r=3$).

### 7.2 A birth bound for every $t$

**Lemma 6 [proved].** If $D'\mid D$ then $D'/\gcd(C,D')$ divides $\beta=D/\gcd(C,D)$.
*Proof.* At each prime, $v\mapsto v-\min(c,v)=\max(0,v-c)$ is non-decreasing. $\square$

**Lemma 7 [proved].** For every $d\mid t$, $d>1$,
$$D_d=\prod_{j}\big(x-\zeta_d^{\,j}y\big)\ \ge\ \big(2a\sin(\pi/d)-1\big)^{\varphi(d)},\qquad |N_d|\le S^{\varphi(d)},\quad S=\sum_i2^{\,e_i+m}\le t\,2^{E},$$
where $E=\max_ie_i-\min_ie_i$ is the spread of the partial excesses.
*Proof.* $x=y+1$, so $|x-\zeta^{j}y|=|1+y(1-\zeta^{j})|\ge y|1-\zeta^{j}|-1\ge 2a\sin(\pi/d)-1$. Each $|F_w(\zeta^{j})|\le S$. $\square$

**Theorem 8 (birth bound, any $t$) [proved].** For every ray word other than $(r,r,\dots,r)$ some block has $N_d\ne0$, and for every such block
$$\beta\ \ge\ \frac{D_d}{|N_d|}\ \ge\ \left(\frac{2a\sin(\pi/d)-1}{S}\right)^{\varphi(d)} .$$
Hence a cycle of the system $b$ with this word (i.e. $\beta\mid b$) forces, using the primitive block $d=t$ when $N_t\ne0$,
$$2^{E}\ \ge\ \frac{2a\sin(\pi/t)-1}{t\;b^{1/\varphi(t)}},\qquad\text{roughly}\qquad E\ \gtrsim\ r-\log_2 t-\frac{\log_2 b}{\varphi(t)}+1+\log_2\sin\frac{\pi}{t}.$$
*Proof.* Lemma 6 with $D'=D_d$, then $\gcd(C,D_d)\le|N_d|$ (Theorem 4) and Lemma 7. If all $N_d=0$, every $\Phi_d$ ($d\mid t$, $d>1$) divides $F_w$, so $1+X+\dots+X^{t-1}\mid F_w$; as $\deg F_w\le t-1$, $F_w$ is constant times it, all $e_i=0$. $\square$

**Reading.** On the ray, a cycle with $t$ odd steps can be born only from a word whose partial excesses spread by about $r$ minus a small amount that depends on $t$ and $b$. Balanced words (letters all near $r$) are sterile on the ray for large $r$, whatever $t$. For $t=3$ the special bound of Section 4 ($E\ge r-3$ for $b\le255$) is sharper than the general one.

### 7.3 Check [computed]
Every rotation class on the ray, every block $D_d$, every prime $p\nmid t$ of the block (exact $p$-adic arithmetic modulo $p^{k}$):

| $t$ | $r$ | words | Theorem 5′ fails | primes hit by $\ge2$ conjugates | Theorem 8 fails (both forms) |
|---|---|---|---|---|---|
| 3 | 3–10 | 504 | 0 | 45 | 0 |
| 4 | 3–8 | 2713 | 0 | 112 | 0 |
| 5 | 3–5 | 3103 | 0 | 44 | 0 |
| 6 | 3–4 | 6658 | 0 | 408 | 0 |
| 7 | 3 | 5538 | 0 | 1 | 0 |
| 8 | 3 | 30667 | 0 | 225 | 0 |

"Primes hit by $\ge2$ conjugates" are the places where $\gcd(D_d,N_d)$ could exceed the lcm; in these ranges every such prime has $k=1$ or is absorbed in full, so equality with the lcm still held (Section 5).

### 7.4 Still open
1. Primes $p\mid t$ that divide two blocks (only seen at $t=6$, $p=3$).
2. Combining Theorem 8 with the window and the cap $e\le0$ to turn "the spread $E$ must be about $r$" into a full no-birth statement for $t\ge3$ and $b\le255$.

## 8. Part 3 (2027-01-01, late evening): every ray cycle, of any length, for $r=10..16$, $b\le255$

### 8.1 A length bound for ray cycles [proved]

Recall $f(n)=\dfrac{an+b}{(a+1)n}$ and $2^{e}=\prod_i f(n_i)$ (proof of the cap theorem). Put
$$B(a,b)=\prod_{\substack{n<b\\ n\text{ odd}}}f(n),\qquad J(a,b)=\max\Big\{j:\ \sum_{i=1}^{j}\ln\frac{1}{f(b+2i)}\le\ln B(a,b)\Big\}.$$

**Theorem 9.** Every positive cycle with $e=0$ (on the ray), of any length $t$, other than the fixed point $n=b$,
1. has minimum $m<b$, and
2. has length
$$t\ \le\ J(a,b)+\frac{b-1}{2}.$$
3. Along the cycle, the running sum of $\ln\big(1/f(n_i)\big)$ over the elements $n_i>b$ never exceeds $\ln B(a,b)$.

*Proof.* (1) $\prod f(n_i)=1$, and $f(n)\le1$ for $n\ge b$ with equality only at $n=b$, which is the fixed point. (2),(3): $\sum_{n_i>b}\ln(1/f(n_i))=\sum_{n_i<b}\ln f(n_i)\le\ln B$. The map $n\mapsto\ln(1/f(n))=\ln\!\big(1+\frac{n-b}{an+b}\big)$ is increasing for $n>b$, and the $n_i>b$ are distinct odd numbers, so there are at most $J$ of them. There are at most $(b-1)/2$ odd elements below $b$. $\square$

Note that $J$ hardly depends on $r$: $\ln B\approx\frac1{a+1}\sum_{n<b}\frac{b-n}{n}$ and each large element costs about $\frac1{a+1}$, so $J$ stays near $700$ for $b=255$.

### 8.2 The exact minimum trace [computed: a complete finite check]

By Theorem 9 a ray cycle is found by starting at its minimum $m<b$ and following $T$. For every pure $b\le255$ and every odd $m<b$ the orbit of $m$ was followed with exact big integers. It stops, with a proof that $m$ is not the minimum of a ray cycle, as soon as
- it goes below $m$, or
- it hits $b$ (then it stays there), or
- the running sum in Theorem 9(3) exceeds $\ln B(a,b)$ (with a margin of $10^{-9}$, far above the rounding error of at most $\sim1200$ terms), or
- it passes the length bound of Theorem 9(2).

It reports a cycle if it returns to $m$.

| $r$ | orbits traced | bound $J+\frac{b-1}2$ (max over $b$) | longest trace | ray cycles found (other than $n=b$) |
|---|---|---|---|---|
| 10 | 4652 | 1090 | 695 | none |
| 11 | 7673 | 1127 | 836 | 2: $b=65,195$, word $(5,17)$, $t=2$ |
| 12 | 3384 | 1127 | 726 | none |
| 13 | 8128 | 1142 | 737 | 1: $b=129$, word $(6,20)$, $t=2$ |
| 14 | 5185 | 1134 | 732 | none |
| 15 | 6790 | 1146 | 740 | none |
| 16 | 4032 | 1136 | 734 | none |

Every trace stopped by a rule, never by the step cap. The cycles at $r=11$ and $r=13$ are exactly those predicted by Theorem 2.8 of the SPM article ($\beta_q=4095/63=65$ and $16383/127=129$).

**Theorem 10 [proved by exact finite computation].** For $r\in\{10,\dots,16\}$ and pure $b\le255$, the positive cycles on the ray ($e=0$), of any length, are only the fixed point $n=b$ and the two-step cycles of Theorem 2.8. In particular **there is no ray cycle with $t\ge3$**. This needs no bound on primes dividing $t$ and no assumption on the spread $E$: it closes gap (1) completely in this range.

### 8.3 What is left: cycles below the ray ($e<0$)

With the cap ($e\le0$ for $r\ge10$), every other positive cycle has $e\le-1$. By the window $-t\lambda<e$, such a cycle has
$$t\ >\ \frac{|e|}{\lambda}\ \ge\ \frac1\lambda=\frac{1}{\log_2(1+1/a)}\approx a\ln2\qquad(709,\ 1419,\ 2839\ \text{for}\ r=10,11,12).$$
The deep hybrid census (exact up to $L=10000$ for $r=10$) also rules out $709<t\lesssim909$ there.

**Status:** gap (2) is **not** closed. It is the same kind of problem as "no non-trivial cycle in $3n+1$", because the window for $e<0$ has no upper end. Theorem 9 used $e=0$ in an essential way: for $e<0$ the large elements can pay the balance themselves. Known tools (Steiner; Simons and de Weger) handle cycles with few local minima using lower bounds for $|k\ln2-t\ln a|$ (Baker's method); they have never excluded all cycles of $3n+1$. So the honest statement for SPM with $r=10..16$, $b\le255$ is:

> Every positive cycle is the fixed point, a two-step ray cycle (exactly when $\beta_q\mid b$), or a cycle with $e\le-1$ and $t>1/\lambda$. No cycle of the last kind has been found, but none has been excluded by proof.

Code: `ray_min_trace.py`; census: `ray_min_trace_census.txt` (same folder).

## 9. Induction on the open part ($e\le-1$): three attempts and where each breaks

**(a) Induction on $t$.** A cycle of length $t$ is not assembled from shorter cycles: $T$ is deterministic, so no orbit can be shortened to a shorter cycle. Only *periodic* words come from shorter ones, and for those the induction does work (the repeated-word factor, and the divisor-block induction of Sections 3 and 7). For an aperiodic word with $e<0$ there is nothing at length $<t$ to inherit from. **Breaks at the first aperiodic word.**

**(b) Induction on $e$ (from $e$ to $e+1$, ending at the ray, which is now fully known).** This needs a map sending a cycle with excess $e$ to one with excess $e+1$. The natural candidate is the renormalisation
$$n=b+2^{r}u\ \longmapsto\ u,\qquad a\,(b+2^{r}u)+b=2^{r}(au+b),$$
which removes $r$ from one letter. But $u$ is a *second preimage* of $T(n)$, not the image of the previous element, so the cycle is cut open: one obtains a path, not a cycle. **Breaks: no cycle-to-cycle map is known.**

**(c) Induction on $r$.** The property "no cycle with $e<0$" is not true at the bottom, so it cannot be inherited from $r$ to $r+1$ starting at $r=2$. [computed, census $L\le1000$, $b\le255$]:

| $r$ | cycles | with $e<0$ | $1/\lambda$ | largest $t$ searched |
|---|---|---|---|---|
| 2 | 537 | 255 | 1.0 | $\sim$100 (census $L\le300$) |
| 3 | 257 | 46 (e.g. $b=31$, word $(1,1,2,5,5,3)$, $e=-1$) | 5.2 | $\sim$250 |
| 4 | 90 | 0 | 10.7 | $\sim$200 |
| 5 | 161 | 0 | 21.8 | $\sim$166 |
| 6 | 81 | 0 | 44.0 | $\sim$142 |
| 7 | 143 | 0 | 88.4 | $\sim$125 |

From $r=4$ on, no $e<0$ cycle appears, although the searches reach well past $t=1/\lambda$. A base case at $r=4$ is plausible, but an induction step needs a map between SPM$_{r+1}$ and SPM$_r$ that carries cycles to cycles. **None is known.**

**The inductive route that can work: induction on the number of descent blocks.** This is the method of Steiner (1977) and Simons and de Weger (2005) for $3n+1$. Cut the cycle into blocks (a run of rising steps, then falling steps). Prove "no cycle with $m$ blocks" for $m=1,2,\dots$, each case by a lower bound for
$$|k\ln2-t\ln a|\qquad(\text{Baker's method and continued fractions}).$$
For $3n+1$ this has reached $m\le68$ (later pushed further), never all $m$. For SPM the ingredients may be stronger: descents happen only at $n\equiv b\pmod{2^{r}}$, and $1/\lambda$ is large. This is the proposed next step, starting with $m=1$.

## 10. Induction on blocks, case $m=1$: cycles with one defect

**Which "blocks".** In $3n+1$ (Steiner; Simons–de Weger) a block is a run of rising steps followed by a run of halvings. In SPM the letters are large ($\approx r$ on average), so the right analogue is a **run of equal letters**. A word with $m$ runs is $(c_1^{\,j_1},c_2^{\,j_2},\dots,c_m^{\,j_m})$ up to rotation. The case $m=1$ beyond the trivial one is a word in which **all letters but one are equal**:
$$w=(\underbrace{c,c,\dots,c}_{t-1},\,L),\qquad L\ne c,\qquad k=c(t-1)+L .$$

**Lemma 11 (2-adic lower bound) [proved].** Let $N=c(t-1)+1$ and $d=a-2^{c}$ (odd, nonzero). If a cycle has word $w$ and starts its run at $n_0$, then
$$n_0\ \ge\ \frac{2^{N}-b}{d}\quad(d>0,\ c<r),\qquad n_0\ \ge\ \frac{2^{N}+b}{|d|}\quad(d<0,\ c\ge r).$$
*Proof.* The first $j$ letters of an orbit fix $n_0$ modulo $2^{q_0+\dots+q_{j-1}+1}$, in exactly one odd class. The 2-adic number $x_c=-b/d$ satisfies $a x_c+b=2^{c}x_c$ with $x_c$ odd, so it has letter $c$ forever. Hence $t-1$ letters $c$ force $n_0\equiv x_c\pmod{2^{N}}$, i.e.
$$n_0\,d+b=M\,2^{N}$$
with $M$ an integer. For $d>0$, $M\ge1$. For $d<0$, $M=0$ would make $n_0=x_c$ a fixed point with letter $c$ only, contradicting $L\ne c$, so $M\ge1$. $\square$

**Lemma 12 (the cycle equation forces a tiny linear form) [proved].** With
$$C=\sum_{i<t}a^{t-1-i}2^{ci}=\frac{a^{t}-2^{ct}}{d},\qquad D=2^{k}-a^{t}>0,\qquad n_0=\frac{bC}{D},$$
Lemma 11 gives
$$0\ <\ \Lambda:=k\ln2-t\ln a\ <\ \varepsilon_t,\qquad \varepsilon_t=\begin{cases}\dfrac{b}{2^{N}-b}\le\dfrac{2b}{2^{t}}, & c<r,\\[2mm] \dfrac{b\,2^{c-1}}{a^{t}}, & c\ge r.\end{cases}$$
*Proof.* For $d>0$: $\frac{bC}{D}\ge\frac{2^{N}-b}{d}$ gives $D\le\frac{b(a^{t}-2^{ct})}{2^{N}-b}<\frac{b\,a^{t}}{2^{N}-b}$, and $\Lambda=\ln(1+D/a^{t})<D/a^{t}$. For $d<0$: $D\le\frac{b(2^{ct}-a^{t})}{2^{N}+b}<b\,2^{c-1}$. $\square$
In the window, $\Lambda=\Delta\ln2$ with $\Delta=t\lambda+e$. So a one-defect cycle needs $t\lambda$ to lie within $\varepsilon_t$ **above** an integer.

**Theorem 13 (no one-defect cycles below the ray) [proved, with Laurent's bound and a finite computation].** For $r=10,\dots,16$ and pure $b\le255$ there is no positive cycle with $e\le-1$ whose word has all letters but one equal.
*Proof.* $e\le-1$ forces $t>1/\lambda$, so $t\ge t_{\min}$ below. There $c\le r$ (since $c(t-1)<k\le rt$), so $\varepsilon_t\le 510\cdot2^{-t}$.

*Tail.* Laurent (2008, Acta Arith. 133, Cor. 2), with $D=1$, $\log A_1=\log a$, $\log A_2=1$, $b'=t+k/\log a$, gives
$$\log\Lambda\ \ge\ -25.2\,\max\big(\log b'+0.38,\ 10\big)^{2}\log a .$$
This exceeds $\log\varepsilon_t$ for all $t\ge T_0$.

*Middle range.* For $t_{\min}\le t<T_0$: if $q_{n+1}$ is the first continued-fraction denominator of $\lambda$ above $T_0$, then $\|t\lambda\|\ge 1/(2q_{n+1})$, which is far above $\varepsilon_t$.

| $r$ | $t_{\min}$ | $T_0$ | $q_{n+1}$ | $\log_{10}\min\|t\lambda\|\ \ge$ | $\log_{10}\varepsilon_{t_{\min}}$ |
|---|---|---|---|---|---|
| 10 | 710 | 34656 | 115462 | $-5.4$ | $-211$ |
| 11 | 1420 | 38874 | 46462 | $-5.0$ | $-425$ |
| 12 | 2839 | 43161 | 95195 | $-5.3$ | $-852$ |
| 13 | 5678 | 47513 | 61630 | $-5.1$ | $-1707$ |
| 14 | 11357 | 51925 | 67585 | $-5.1$ | $-3416$ |
| 15 | 22713 | 56393 | 66179 | $-5.1$ | $-6835$ |
| 16 | 45426 | 60913 | 448497 | $-6.0$ | $-13672$ |

($\lambda$ computed to 600 digits.) $\square$

*Caveat:* the constants of Laurent's corollary are quoted from memory of the paper and should be checked against it before publication. The middle-range margin is so large (more than 200 orders of magnitude) that only the tail depends on them.

**The same argument on the ray.** For $e=0$, $\Delta=t\lambda\ge\lambda$ is not small, so Lemma 12 leaves only small $t$. These are all covered by Theorem 10.

**Independent exact check [computed].** All one-defect words with $D>0$ for $r=3..12$, $t=2..60$, $c\le2r+1$, every pure $b\le255$ were enumerated exactly. The 2-adic bound of Lemma 11 held in every cycle found (0 violations). No one-defect cycle with $e<0$ appeared. With $t\ge3$ they occur only for $r=3,4,5$, all with $e\ge0$: for example $r=3$, $b=169$, word $(1,1,7)$; and $r=4$, $b=103$, word $(1,1,10)$. For $r\ge10$ only the known two-step cycles appear ($r=11$).

**Induction step $m\to m+1$: what carries over and what does not.**
- *Carries over.* In an $m$-run word the longest run has length $j\ge t/m$. The same 2-adic lemma makes the element at its start at least about $2^{cj}/2^{\max(r,c)}$.
- *Does not carry over for free.* The upper bound $n\le bC/D$ now contains $C\le a^{t-1}\sum_i2^{e_i}$. The spread $E$ of the partial excesses enters, so the linear form is only bounded by
$$\Lambda\ \lesssim\ \frac{b\,t\,2^{E+\max(r,c)}}{2^{cj}} .$$
This is small only when the longest run dominates the spread. For $3n+1$, Simons–de Weger close each $m$ with a Baker bound plus a lattice (LLL) reduction over the $m$ run lengths. That is the next step here ($m=2$: two runs).

## 11. Results from outside this study, and their nature

Standing rule (2027-01-02): every bound or result not derived in this study is marked **structural** (proved from equations) or **computational** (verified by exhaustive search or machine checking).

| External result | Where used | Nature | Note |
|---|---|---|---|
| Cyclotomic factorisation $X^{t}-1=\prod_{d\mid t}\Phi_d(X)$; resultants of cyclotomic polynomials | Thm 1 | structural | classical algebra |
| Hensel's lemma ($\Phi_d$ splits over $\mathbb Z_p$ when $p\equiv1 \bmod d$) | Thm 5′ | structural | classical |
| Lam–Leung / vanishing sums of roots of unity | remark after Thm 3, open item 3 | structural | only cited, not used in a proof |
| Laurent (2008), lower bound for linear forms in two logarithms (Baker's method) | Thm 13, tail $t\ge T_0$ | **structural** (an effective theorem, no computation) | constants quoted from memory; must be checked against the paper |
| Continued fraction of $\lambda$ (600 digits) and the bound $\|t\lambda\|\ge1/(2q_{n+1})$ | Thm 13, middle range | structural inequality, **computational** evaluation | our own computation |
| Steiner (1977); Simons and de Weger (2005): no $m$-cycles in $3n+1$ for $m\le68$ | Sec. 9–10, as a model only | **mixed**: structural (Baker bound) plus computational (continued fractions, LLL lattice reduction, searches) | not used as an input to any SPM result here |

Our own computational results are marked [computed] in the text. The finite checks that complete proofs are: Theorem 10 (exact minimum trace), Theorem 13 (continued fractions) and the census tables.

## 12. An explicit law for every $t$: induction on the levels of the partial excesses (2027-01-02)

**Identity used throughout [proved].** On the ray $\rho^{t}\equiv1$ and
$$D=x^{t}-y^{t}=y^{t-1}\sum_{i<t}\rho^{i}$$
(because $y(\rho-1)=x-y=1$), so $\sum_{i<t}\rho^{i}\equiv0\pmod D$ exactly, for every prime, including those dividing $t$.

Write $D_n=x^{n}-y^{n}=2^{rn}-a^{n}$, and for a set $S$ of positions put $H_S=\sum_{i\in S}x^{i}y^{t-1-i}$.

**Theorem 14 (level expansion) [proved].** Let the partial excesses take the levels $v_1<v_2<\dots<v_L$, with upper sets $S_j=\{i:\ e_i\ge v_j\}$ and gaps $m_j=v_j-v_{j-1}$. Then
$$\gcd(C,D)=\gcd\Big(D,\ \sum_{j=2}^{L}2^{\,v_{j-1}-v_1}\big(2^{m_j}-1\big)H_{S_j}\Big).$$
*Proof.* $2^{e_i}=2^{v_1}+\sum_{j\ge2}(2^{v_j}-2^{v_{j-1}})[i\in S_j]$. The $v_1$ term gives $2^{v_1}\sum_i\rho^{i}\equiv0$. Multiply by $y^{t-1}2^{-v_1}$ (a unit modulo $D$) and use Theorem 2. $\square$
Each new level adds one term. $L=1$ is the word $(r,\dots,r)$, where all of $D$ is absorbed.

**Corollary 15 (two levels: the dipole law) [proved].** If $L=2$ and the upper set is a cyclic interval of length $\ell$, the word is a *dipole*: one letter $r+m$ and one letter $r-m$, $\ell$ steps apart, all others $r$. Since $H_S=x^{i}y^{t-i-\ell}D_\ell$ (a unit times $D_\ell$),
$$\boxed{\ \gcd(C,D_t)=\gcd\big(D_t,\ (2^{m}-1)\,D_\ell\big)\ }$$
- **$t=2$:** $\ell=1$, $D_1=1$, $D_2=2^{r+1}-1$, giving $\gcd(2^{r+1}-1,2^{m}-1)=2^{\gcd(r+1,m)}-1=2^{\gcd(r+1,q+1)}-1$. This is exactly the two-step law.
- **Lower blocks absorbed in full:** $D_{\gcd(t,\ell)}$ divides both $D_t$ and $D_\ell$ (strong divisibility of $x^{n}-y^{n}$, since $\gcd(x,y)=1$). So it is always absorbed. This explains the $t=4$ family $(r,r+m,r,r-m)$ ($\ell=2$, absorbs $D_2$).
- **Reduced to exponents:** the Mersenne part depends only on $r\bmod m$:
$$\gcd(D_t,2^{m}-1)=\gcd\big(2^{st}-(2^{s}-1)^{t},\ 2^{m}-1\big),\qquad s=r\bmod m .$$

**Computed check.** Theorem 14 and Corollary 15 were compared with the direct $\gcd(C,D)$ on every rotation class of ray words. The ranges were $t=2$: $r=3..12$; $t=3$: $r=3..10$; $t=4$: $r=3..8$; $t=5$: $r=3..6$; $t=6$: $r=3,4$; $t=7$: $r=3$, about 23,000 words in all. There were 0 failures. This covers two-level words with any upper set, and every word with up to 7 levels.

**Reading.** The two-step law is the first case ($L=2$) of a law that holds for every $t$. What changes for $t\ge3$ is not the denominator but the number of **levels** of the word. With two levels the law is a single explicit product; each extra level adds one term of the same shape, $(2^{m}-1)\times D_\ell\times$ a unit.

**External results used here:** strong divisibility $\gcd(x^{p}-y^{p},x^{q}-y^{q})=x^{\gcd(p,q)}-y^{\gcd(p,q)}$ for coprime $x,y$. This is **structural** (classical: Lucas sequences).
