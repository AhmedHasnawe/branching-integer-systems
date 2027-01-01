# All our tools on the pure Mersenne systems $a=2^r-1$ (2026-12-31)

Question (AHMED): what happens if we apply the relations-injection method and all our algorithms (and the literature's) to the **pure Mersenne systems**?
Labels: **PROVED** (algebra, every layer), **COMPUTED** (exact, complete in the stated range), **OPEN**. No probability is used.
Work space: binary branch $h=2$, cycle-equation space $D>0$, $C>D$ for the positive side (negative side reported separately).
Code and data: this folder (`maxtrace.c`, `analyse.py`, `cmpmax.py`, `plus1.py`, `dioph.py`, `blocks.py`, `native_cycles_b255.txt`).

## 0. The systems and their purity
$$a=2^{r}-1,\qquad r=2,3,4,5,6,7\quad(a=3,7,15,31,63,127),\qquad h=2,\qquad b\ \text{odd},\ 1\le b\le255 .$$
Purity (P1) holds because $a,b$ are both odd; (P2) for $h=2$ is $\gcd(a,b)=1$, imposed (for $a=15,63$ this removes multiples of $3,5$ and $3,7$).
That gives $85+110+68+124+73+127=587$ pure systems, each on both signs.

Word $Q=(q_0,\dots,q_{t-1})$, $q_i\ge1$, $d_0=0$, $d_i=q_0+\dots+q_{i-1}$, $k=\sum q_i$, $L=t+k$:
$$C=\sum_{i=0}^{t-1}a^{\,t-1-i}\,2^{\,d_i},\qquad D=2^{k}-a^{t},\qquad \beta=\frac{|D|}{\gcd(|D|,C)},\qquad n=\frac{b\,C}{D}.$$

## 1. The Mersenne identity (PROVED)
Because $a+1=2^{r}$, for every integer $u$:
$$a\,(b+2^{r}u)+b \;=\; 2^{r}\,(a\,u+b).$$
**Renormalisation.** If $n\equiv b\pmod{2^{r}}$, write $n=b+2^{r}u$. Then one step of the system on $n$ is one step of the *same* system on the much smaller number $u\approx n/2^{r}$:
$$T(n)=\frac{a\,u+b}{2^{\,v_2(au+b)}},\qquad q(n)=r+v_2(a\,u+b).$$
If $v_2(n-b)=j<r$, write $n=b+2^{j}w$ ($w$ odd). Then
$$a\,n+b=2^{j}\big(a\,w+2^{\,r-j}\,b\big),\qquad q(n)=j,\qquad T(n)=a\,w+2^{\,r-j}\,b .$$
**Letter law.** So the letter of $n$ is read directly from the binary distance between $n$ and $b$:
$$q(n)=v_2(n-b)\quad\text{if } v_2(n-b)<r,\qquad q(n)\ge r\quad\text{if } n\equiv b \pmod{2^{r}}.$$
**Binary picture (the author's "binary representation" idea).** In general $q(n)=v_2(n-n^{*})$ with the 2-adic point $n^{*}=-b/a$. For Mersenne $a$
$$n^{*}=-\frac{b}{a}=\frac{b}{1-2^{r}}=b\,\big(1+2^{r}+2^{2r}+\cdots\big),$$
so for $b<2^{r}$ the binary expansion of $n^{*}$ is just **the $r$-bit block of $b$ repeated forever**, and
**the letter of $n$ = the number of final binary digits that $n$ shares with $\dots b\,b\,b$.**
(For other $a$ the period is $\mathrm{ord}_a 2$ and the block is $b(2^{e}-1)/a$; Mersenne $a$ is exactly the case of the shortest period with block $b$ itself.)
CHECKED on every element of every cycle found (Section 4): 0 failures.

## 2. Rise and fall (PROVED)
$$T(n)<n\iff 2^{q}>a+\frac{b}{n}\ \Longrightarrow\ q\ge r\ \Longrightarrow\ n\equiv b\pmod{2^{r}} .$$
For $n>b$ the converse holds too: $T(n)<n\iff n\equiv b \pmod{2^{r}}$. A letter $q<r$ always rises, by a factor
$$\frac{T(n)}{n}>\frac{a}{2^{r-1}}=2-2^{\,1-r}.$$
**Consequence.** Every element of a positive cycle that is followed by a smaller one, in particular **the cycle maximum $M$, satisfies $M\equiv b \pmod{2^{r}}$.** Only one odd residue class in $2^{r-1}$ can fall.

## 3. The ray theorem (PROVED)
From the cycle equation, $2^{k}=\prod_{i}\big(a+b/n_i\big)$ (link of the saw-knot note). Since $a+1=2^{r}$:
$$2^{k}\ \ge\ 2^{rt}=(a+1)^{t}\ \Longrightarrow\ \min_i n_i\le b,\qquad 2^{k}\ \le\ 2^{rt}\ \Longrightarrow\ \max_i n_i\ge b .$$
So **on the main ray $k=rt$ every positive cycle straddles $b$: $\min\le b\le\max$** (equality only for the fixed point $n=b$).
Positive cycles need $k>t\log_2 a=rt-t\lambda$ with
$$\lambda=\log_2\!\Big(1+\frac1a\Big),\qquad \frac1\lambda=2.41,\ 5.19,\ 10.74,\ 21.83,\ 44.01,\ 88.38\quad(r=2,\dots,7).$$
Hence for $t<1/\lambda$ the only possible $k$ are $k\ge rt$. **Every positive cycle with $t<1/\lambda$ has minimum $\le b$.** Equivalently: a positive cycle with all elements $>b$ has $t>1/\lambda$ and contains at least one rising letter $q<r$.
CHECKED on all cycles: 0 failures.

## 4. Census (COMPUTED)
Hybrid explorer `hyb.c` (complete for $L\le L_{\max}$, both signs, all 587 systems in one tree per $a$).
$L_{\max}=300$ for $a=3$; $1000$ for $a=7,15,31,63,127$.

| $a$ | sign | systems | fertile | natively fertile | cycles | native cycles |
|---|---|---|---|---|---|---|
| 3 | + | 85 | 85 | 85 | 537 | 242 |
| 3 | − | 85 | 85 | 25 | 396 | 94 |
| 7 | + | 110 | 110 | 31 | 257 | 51 |
| 7 | − | 110 | 65 | 24 | 247 | 73 |
| 15 | + | 68 | 68 | 11 | 90 | 17 |
| 15 | − | 68 | 21 | 8 | 31 | 12 |
| 31 | + | 124 | 124 | 9 | 161 | 11 |
| 31 | − | 124 | 26 | 7 | 28 | 8 |
| 63 | + | 73 | 73 | 5 | 81 | 9 |
| 63 | − | 73 | 7 | 5 | 7 | 5 |
| 127 | + | 127 | 127 | 5 | 143 | 8 |
| 127 | − | 127 | 7 | 6 | 7 | 6 |

Every cycle was rebuilt from its word ($n=bC/D$), walked, and checked: support law $\beta\mid b$, letter law, renormalisation,
maximum class, ray theorem, $t$-bound. **0 failures on all 1,985 cycles.** For every $a\ge7$ the counts at $L=1000$ equal those at $L=300$ ($a=7,15,31$) or $L=500$ ($a=63,127$). The longest positive cycle has $L=50$ ($7n+61$); the longest negative one $L=120$ ($7n+85$, negative side).

## 5. A new exact algorithm: the maximum tracer (PROVED + COMPUTED)
Our saw-knot note split cycles by their **minimum**; for $a\ge5$ the minimum tracer never stops, because orbits grow.
Section 2 gives a Mersenne alternative: read each cycle from its **maximum**.

**Algorithm** (`maxtrace.c`). For every $M\le B$ with $M\equiv b\pmod{2^{r}}$, $a\nmid M$: walk from $M$ while the values stay $\le M$.
Return to $M$ ⇒ a cycle with maximum $M$. A value $>M$ ⇒ $M$ is no cycle maximum. A value on an earlier cycle ⇒ stop.
**The walk is bounded by $M$, so it always terminates:** the list of cycles with maximum $\le B$ is complete **at every layer, with no limit on $L$.**
Only $1/2^{r-1}$ of the odd starts are needed (the class of $b$).

Results, positive side, all 587 systems:
- $B=10^{7}$: exactly the same cycles as the hybrid census (535, 257, 90, 161, 81, 143 for $a=3,\dots,127$), cycle by cycle. The only cycles above $10^{7}$ are two cycles of $a=3$. For $a\ge7$ **every cycle of the census has maximum $\le10^{7}$**, and no cycle with maximum $\le10^{7}$ lies beyond the census.
- $B=10^{9}$ ($a\ge7$, 502 systems, about 20 minutes): again exactly the census, 257, 90, 161, 81, 143 cycles. Largest cycle maximum: $223{,}997$ ($a=7$), $2{,}519$, $20{,}869$, $2{,}111$, $8{,}319$.

## 6. The support sieve and sterility (PROVED + COMPUTED)
**Positive side.** The word $(r)$ has $D=2^{r}-a=1$, so $\beta=1$: $n=b$ is a fixed point of **every** $an+b$. $1\in S_a^{+}$, so no Mersenne system is ever positively sterile; the real question is **native** cycles ($\beta=b$).
**Negative side.** Words with $t=1$: $|D|=a-2^{j}$ ($1\le j\le r-1$), so the first generators are
$$\beta=2^{r}-1-2^{j}:\quad 7:\ 5,3;\quad 15:\ 13,11,7;\quad 31:\ 29,27,23,15;\quad 63:\ 61,59,55,47,31;\quad 127:\ 125,123,119,111,95,63 .$$
Minimal supports $\le255$ found (sign −, with the first $(t,k)$):

| $a$ | minimal negative supports $\le255$ |
|---|---|
| 7 | 3 (1,2), 5 (1,1), 11 (2,4), 17 (2,5), 29 (3,8), 41 (2,3), 43 (3,7), 47 (5,14), 167 (14,33), 223 (5,12) |
| 15 | 7, 11, 13 (t=1), 97 (2,7), 193 (2,5) |
| 31 | 15, 23, 27, 29 (t=1), 119 (2,7), 141 (2,8), 235 (2,8) |
| 63 | 31, 47, 55, 59, 61 (t=1 only) |
| 127 | 63, 95, 111, 119, 123, 125 (t=1 only) |

For $a=63,127$ (and $b\le255$, $L\le500$) negative fertility is **exactly** "b is a multiple of some $2^{r}-1-2^{j}$". The roots $an+1$ ($a\ge7$) have no negative cycle in the range.
**Correction (2027-01-01).** The fixed points $t=1$ give negative fertile layers $k+1$ when $(2^{r}-1-2^{k})\mid b$, but the first negative fertile layer need not be such a fixed point, and $b$ need not be a multiple of a generator: $7n+11$ has the negative cycle $-3\to-5\to-3$ with $(t,k,L)=(2,4,6)$, $D=-33$, $S=9$, and no negative fixed point. (Found by an external review.)

## 7. Where the natives are, and a closed form on the ray (PROVED + COMPUTED)
Positive natives for $a\ge7$, $b\le255$: 96 cycles. **54 of them lie on the main ray $k=rt$** (so straddle $b$), 15 more are fixed points ($t=1$, $k>r$), the remaining 27 lie off the ray. (Corrected 2027-01-01 after an external review: the first version said 104 and 35; a recount of `native_cycles_b255.txt` gives 96 and 27.)
**Fixed points** ($t=1$): $\beta=2^{k}-a$, natives exactly $b=2^{k}-2^{r}+1$ ($k>r$): e.g. $7n+9,\,25,\,57,\,121,\,249$; $127n+129$.
**Two-letter ray words** $(q,\,2r-q)$: $D=2^{2r}-a^{2}=2a+1=2^{r+1}-1$ and $C=a+2^{q}$. Since $2C\equiv2^{q+1}-1 \pmod{2^{r+1}-1}$:
$$\beta(q,\,2r-q)=\frac{2^{\,r+1}-1}{2^{\gcd(r+1,\;q+1)}-1}.$$
This explains every two-letter ray native in the census: $7n+15,\ 7n+5$; $15n+31$; $31n+63,\,21,\,9$; $63n+127$; $127n+255,\,85,\,17$
(checked for $r\le15$, all $q$: 0 failures). It is the exact reason the handoff's "strict resonant" family is $b\mid 2^{r+1}-1$.
For $a=127$ all positive natives with $b\le255$ have $t\le2$; for $a=63$ all but one ($t=2$, $k=14$, $b=191$).

## 8. Injection relations, specialised (PROVED)
- $\gcd(D,2a)=1$ and $\gcd(C,a)=1$ are automatic, and since $2^{r}\equiv1 \pmod a$:
$$D\equiv2^{\,k \bmod r}\pmod a,\qquad C\equiv2^{\,d_{t-1} \bmod r}\pmod a .$$
- **The primes of $2^{r}+1$** (5 for $a=3$; 3 for $a=7$; 17; 3, 11; 5, 13; 3, 43) get a closed form, because $a\equiv-2$ there. For $m\mid 2^{r}+1$:
$$m\mid D\iff 2^{k}\equiv(-2)^{t}\pmod m,\qquad (2^{r}+1)\mid D\iff k\equiv t+r\,[t\ \text{odd}]\pmod{2r},$$
$$m\mid C\iff\sum_{i=0}^{t-1}(-1)^{i}\,2^{\,d_i-i}\equiv0\pmod m,\qquad d_i-i=\sum_{j<i}(q_j-1)\ \text{(the excess letters)} .$$
So the phase walk for these primes is a **signed binary sum of the excesses**. CHECKED on 10,271,398 words ($r=2..5$, $t\le7$): 0 mismatches.

## 9. Literature tools on the same systems
- **Eliahou / saw-knot case 2 (all elements $>B$).** For Mersenne $a$ the continued-fraction condition reads
$$k=rt-\lfloor t\lambda\rfloor,\qquad \{t\lambda\}<t\,\log_2\!\Big(1+\frac{b}{aB}\Big).$$
For $t<1/\lambda$ it fails as soon as $B\ge b$ (Section 3). First allowed $t$ with $B=10^{9}$:

| $a$ | $b=1$ | $b=255$ |
|---|---|---|
| 7 | 91,313 | 2,964 |
| 15 | 92,053 | 11,610 |
| 31 | 257,643 | 14,191 |
| 63 | 322,138 | 12,632 |
| 127 | 448,684 | 27,043 |

- **Blocks ($m$-cycles, Steiner / Simons–de Weger).** A local minimum is entered by a falling letter, so blocks are runs of rising letters $q<r$. In the census: for $a\ge31$ **every** cycle (both signs) is a 1-cycle, and positive cycles have at most 2 rising letters (at most 1 for $a=127$). $a=7$: up to 3 blocks (+), up to 7 (−).
- **Residue tree / minimum bound** are inside `hyb.c`; Baker-type linear forms are not used (as before).

## 10. Exact combined statement (COMPUTED + PROVED)
For each of the 502 pure systems with $a\in\{7,15,31,63,127\}$, $b\le255$, positive side:
$$\text{every cycle with } L\le1000 \text{ or with maximum } \le10^{9} \text{ is in our list (cycle by cycle the same two lists).}$$
A further positive cycle would need **both** $L>1000$ **and** maximum $>10^{9}$; if moreover all its elements exceed $10^{9}$, its number of odd steps $t$ is at least the value in the Section 9 table (for example $t\ge2{,}964$ for $7n+255$, $t\ge91{,}313$ for $7n+1$).

## 11. Summary: proved / computed / open
**PROVED (all layers):** Mersenne identity and renormalisation; letter law $q=v_2(n-b)$ below $r$; binary picture $n^{*}=\dots bbb$; only the class $b \bmod 2^{r}$ can fall, so every cycle maximum is $\equiv b$; ray theorem ($k\ge rt\Rightarrow\min\le b$, $k\le rt\Rightarrow\max\ge b$, $t<1/\lambda\Rightarrow\min\le b$); maximum tracer is exact and terminates; $n=b$ always a cycle (positive sterility impossible); negative generators $2^{r}-1-2^{j}$; closed form of $\beta$ on two-letter ray words; $2^{r}+1$ lattice and signed-binary rule.
**COMPUTED:** the census table; maximum-tracer agreement; minimal supports; natives list; Diophantine first $t$.
**OPEN:** cycles whose maximum is $>B$ **and** whose minimum is $\le B'$ (between the two exact cases). The maximum tracer closes "small maximum", the Diophantine condition closes "large minimum"; a cycle that starts small and climbs high is not yet excluded beyond $L_{\max}$. This is now the exact shape of the saw-knot for Mersenne systems.
