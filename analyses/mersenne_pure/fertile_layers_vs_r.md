# How the fertile layers move as r grows (pure Mersenne systems, 2026-12-31)

Question (AHMED): in the pure Mersenne systems only, how does the order of the fertile layers change as $r$ grows? Do the layers go up by 1?
Data: the census of `mersenne_all_tools.md` ($b\le255$ odd, $\gcd(a,b)=1$, $L\le1000$; $a=3$: $L\le300$). Script `layers.py`, outputs `layers_out.txt`, `bands.txt`.
Fertile layer = a layer that holds a new (primitive) cycle. Labels PROVED / COMPUTED.

## 1. The answer in one line
Write every positive cycle's layer as
$$L=t\,(r+1)+e,\qquad e=k-r\,t .$$
**Band $t$ moves up by exactly $t$ when $r$ grows by 1.** Band $t=1$ (fixed points) moves by $+1$: that is the simple "+1" rule. Band $t=2$ moves by $+2$, band $t=3$ by $+3$.

## 2. What is proved
**(a) First fertile layer = $r+1$, for every $b$.** A positive cycle needs $2^{k}>a^{t}$; with $t=1$ this is $k\ge r$, so $L\ge r+1$, and the fixed point $n=b$ (word $(r)$, $D=1$) is always there:
$$L_{\min}^{+}=r+1 .$$
**(b) The band window.** From $2^{k}=\prod_i\left(a+\dfrac{b}{n_i}\right)$ with $1\le n_i$:
$$t\log_2 a<k\le t\log_2(a+b)\quad\Longleftrightarrow\quad -t\lambda<e\le t\mu,\qquad \lambda=\log_2\!\Big(1+\frac1a\Big),\quad \mu=\log_2\!\Big(1+\frac{b-1}{2^{r}}\Big).$$
So the excess $e$ is a small integer, and as $r$ grows both ends shrink ($\lambda\approx1/(2^{r}\ln2)$, $\mu\approx(b-1)/(2^{r}\ln2)$).
**(c) Consequence.** If $t(\lambda+\mu)<1$ the only integer in the window is $e=0$, so
$$L=t\,(r+1)\qquad\text{exactly: the fertile layers are multiples of } r+1 .$$
For $b=1$ this holds for every $t<1/\lambda\approx a\ln2$. For a fixed $b$ and large $r$ it holds for every small $t$.
CHECKED: all 1,269 positive cycles satisfy (b), 0 failures.

## 3. The table (COMPUTED, positive side, union over all pure $b\le255$)
Each band: base layer $t(r+1)$ and the excesses $e$ that occur.

| $r$ | $a$ | band $t=1$ | band $t=2$ | band $t=3$ | other bands | all fertile layers |
|---|---|---|---|---|---|---|
| 2 | 3 | $3+e$, $e=0..6$ | $6+\{0..4,6\}$ | $9+\{-1,0,1,2,3,5\}$ | $t$ up to 89 | 85 layers, 3 to 251 |
| 3 | 7 | $4+\{0..5\}$ | $8+\{0,1,2,4\}$ | $12+\{0,1,2,4\}$ | $16$; $21$; $23,24,25$; $t=8..13$ | 4–10, 12–14, 16, 21, 23–25, 32, 37, 38, 42, 46, 50 |
| 4 | 15 | $5+\{0..4\}$ | $10+\{0,2\}$ | $15+\{0,3\}$ | $20$; $25$ | 5–10, 12, 15, 18, 20, 25 |
| 5 | 31 | $6+\{0..3\}$ | $12+\{0,2\}$ | $18$ | — | 6–9, 12, 14, 18 |
| 6 | 63 | $7+\{0,1,2\}$ | $14+\{0,2\}$ | — | — | 7, 8, 9, 14, 16 |
| 7 | 127 | $8+\{0,1\}$ | $16$ | — | — | 8, 9, 16 |

Read down a column: band $t=1$ starts at $3,4,5,6,7,8$ (+1 per $r$); band $t=2$ at $6,8,10,12,14,16$ (+2 per $r$); band $t=3$ at $9,12,15,18$ (+3).
The excesses $e$ that occur get fewer as $r$ grows, exactly as the window (b) says (for $b\le255$, $\mu$ drops from about 6 at $r=2$ to 1.6 at $r=7$).
Share of positive cycles on the ray $e=0$: 27% ($r=2$), 64%, 90%, 96%, 96%, 99% ($r=7$).

## 4. The same $b$ for every $r$ (positive; fertile layers)
| $b$ | $r=2$ | $r=3$ | $r=4$ | $r=5$ | $r=6$ | $r=7$ |
|---|---|---|---|---|---|---|
| 1 | 3 | 4 | 5 | 6 | 7 | 8 |
| 11 | 3, 8, 22 | 4, 46 | 5 | 6 | 7 | 8 |
| 17 | 3, 9, 49 | 4 | 5, 6 | 6 | 7 | 8, 16 |
| 19 | 3, 16 | 4, 24 | 5 | 6 | 7 | 8 |
| 23 | 3, 7, 69 | 4, 10 | 5 | 6 | 7 | 8 |
| 37 | 3, 9 | 4 | 5, 20 | 6 | 7 | 8 |
| 47 | 3, 11, 25, 44 | 4 | 5, 12 | 6 | 7 | 8 |
For a fixed $b$, from $r=5$ on only the layer $r+1$ (the fixed point $n=b$) remains, apart from the ray births $L=2(r+1)$ when $b$ divides
$$\frac{2^{r+1}-1}{2^{\gcd(r+1,\,q+1)}-1}\qquad(\text{e.g. } 127n+17 \text{ at } L=16).$$

## 5. Negative side
No fixed $+1$ law: the first fertile layer is $L=k+1$ for the smallest $k<r$ with $(2^{r}-1-2^{k})\mid b$ (words with $t=1$), and many $b$ are negatively sterile. For $r=6,7$ ($b\le255$) all negative fertile layers are $2..r$, all from $t=1$.

---

# Extension to r = 8 … 12 (2027-01-01)

*Ahmed Abdalmuhsin Abdalsahib — Al-Furat Al-Awsat Technical University, Samawah Technical Institute — ins.ahmd@atu.edu.iq*

Systems: $a=2^{r}-1$ for $r=8,\dots,12$ ($a=255,511,1023,2047,4095$), $h=2$, $b$ odd, $b\le255$, $\gcd(a,b)=1$ (pure No-MM), both signs. Files in `r8_12/`: `min_trace_search.py`, `cycles_r2_12.json` (every cycle found, $r=2..12$), `search_bounds.json`. Labels: PROVED / COMPUTED.

## 1. A new exact engine (no 128-bit limit)
**PROVED (ray theorem, §2).** If $t<1/\lambda$, $\lambda=\log_2(1+1/a)$, then $e\ge0$, and from
$$\prod_{i=1}^{t}\Big(1+\frac{b}{a\,n_i}\Big)=2^{e}\Big(1+\frac1a\Big)^{t}\ \ge\ \Big(1+\frac1a\Big)^{t}$$
some element satisfies $n_i\le b$. So **the minimum of every positive cycle with $t<1/\lambda$ is at most $b$.**
**Engine.** For every odd $m\le b$, walk $n\mapsto (an+b)/2^{v}$ with Python big integers for at most $T=\lceil 1/\lambda\rceil-1$ odd steps, stopping when the orbit falls below $m$. A return to $m$ is a cycle with minimum $m$. This is exhaustive for all positive cycles with
$$t\le T:\qquad T=177,\ 354,\ 709,\ 1419,\ 2838\quad (r=8,\dots,12),$$
i.e. for every layer up to about $T(r+1)$ (about 1,600 for $r=8$, 37,000 for $r=12$). Not covered: cycles with $t>T$, which are the only ones that can have $e<0$.
**Negative side** ($n<0$). With $m=-n$: $\prod(1-\frac{b}{a m_i})=2^{e}(1+\frac1a)^{t}<1$, so $e\le-1$ and
$$m_{\min}\le\frac{b}{a\big(1-2^{-1/t}(1+\frac1a)\big)} .$$
We walked every odd $m$ up to this bound for $t\le T_{-}=166,333,666,1334,2668$ (bound $\le4000$). Exhaustive for $t\le T_-$.

**Checks (COMPUTED, 0 failures).**
- The same engine for $r=5,6,7$ gives exactly the old fertile-layer lists (§3), which came from a different program (hyb, $L\le1000$).
- Independent algebra: every primitive word with $t\le4$ and $e$ in the window, $\beta=D/\gcd(D,C)$, every pure $b$ that is an odd multiple of $\beta$, word verified from $n=bC/D$. Same cycle list as the engine for every $r=5..12$.
- Window (b) of §2 holds for every cycle; the fixed point $n=b$ is present for every pure $b$.

## 2. Result (COMPUTED, positive side, union over pure $b\le255$)
| $r$ | $a$ | pure $b$ | cycles | fertile layers | off layer $r+1$ |
|---|---|---|---|---|---|
| 8 | 255 | 64 | 66 | **9, 18** | $b=73$: words $(2,14)$, $(5,11)$ |
| 9 | 511 | 108 | 111 | **10, 20** | $b=33,99,165$: word $(4,14)$ |
| 10 | 1023 | 74 | 74 | **11** | none |
| 11 | 2047 | 121 | 123 | **12, 24** | $b=65,195$: word $(5,17)$ |
| 12 | 4095 | 54 | 54 | **13** | none |

Every cycle lies on the ray $e=0$ (share 100% for $r=8..12$, continuing 27%…99% for $r=2..7$). No band $t\ge3$ births at all, and no $e\ne0$ births. So for $r\ge8$ (and $b\le255$, $t\le T$) the fertile layers are only
$$L=r+1\ \ (\text{fixed point } n=b)\qquad\text{and, rarely,}\qquad L=2(r+1).$$
$r=10$ and $r=12$ have only the fixed points.

## 3. The exact birth rule at $2(r+1)$ (correction of the prediction)
A birth needs $\beta_q$ to divide $b$ (not the reverse). Two-letter ray word $(q,\,2r-q)$:
$$D=2^{2r}-a^{2}=2^{r+1}-1,\qquad C=a+2^{q},\qquad \gcd(D,C)=2^{\gcd(r+1,\,q+1)}-1$$
(PROVED: $2C\equiv 2^{q+1}-1 \pmod D$). Since $n=bC/D$ must be an integer,
$$\boxed{\ \beta_q=\frac{2^{r+1}-1}{2^{\gcd(r+1,\,q+1)}-1}\ \Big|\ b\ }$$
is necessary and sufficient (PROVED in papers/spm_fertile_layers, Theorem 2.5; confirmed for all $r=5..12$, $b\le255$ by computation).
| $r$ | $2^{r+1}-1$ | smallest $\beta_q$ | births at $2(r+1)$ |
|---|---|---|---|
| 8 | $511=7\cdot73$ | 73 ($q=2,5$) | $b=73$ |
| 9 | $1023=3\cdot11\cdot31$ | 33 ($q=4$) | $b=33,99,165$ |
| 10 | $2047=23\cdot89$ | 2047 | none ($r+1=11$ prime, so $\gcd=1$) |
| 11 | $4095=3^2\cdot5\cdot7\cdot13$ | 65 ($q=5$) | $b=65,195$ |
| 12 | $8191$ (prime) | 8191 | none |
So **whenever $r+1$ is prime, band $t=2$ is empty for every $b<2^{r+1}-1$** (PROVED: then $\gcd(r+1,q+1)=1$ for $q<r$, so $\beta_q=2^{r+1}-1$).

**Band $t=3$ (COMPUTED).** Smallest $\beta$ over all ray words with $t=3$: $5293,\ 784897,\ 23629,\ 292483,\ 50319361$ for $r=8..12$. All exceed 255, so no $3(r+1)$ births are possible for $b\le255$ (this part is exact, all words enumerated). Same for $t=4$ (smallest $\beta\ge104653$).

## 4. Negative side (COMPUTED + PROVED)
$r=8$: 7 cycles, layers $2..8$, all $t=1$ with $n=-1$, at $b=2^{8}-1-2^{k}$ ($k=1..7$). $r=9$: one cycle, $b=255$, $L=9$. $r=10,11,12$: **none**.
PROVED: a $t=1$ negative cycle needs $(2^{r}-1-2^{k})\mid b$ with $k<r$; the smallest such divisor is $2^{r-1}-1$, which exceeds 255 once $r\ge10$. Beyond $t=1$ nothing was found up to $T_-$.

## 5. Same $b$ across $r$ (positive fertile layers; "–" = not pure)
| $b$ | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|
| 1 | 9 | 10 | 11 | 12 | 13 |
| 17 | – | 10 | 11 | 12 | 13 |
| 33 | – | 10, 20 | – | 12 | – |
| 65 | – | 10 | 11 | 12, 24 | – |
| 73 | 9, 18 | – | 11 | 12 | 13 |

## 6. Summary
The prediction holds with one correction: for $r=8..12$ the only fertile layers are $r+1$ and sometimes $2(r+1)$; the $2(r+1)$ birth happens exactly when $\beta_q\mid b$ (not $b\mid\beta_q$), and never when $r+1$ is prime. There are no $3(r+1)$ births for $b\le255$. The negative side dies out completely from $r=10$.

## 7. Deeper census with the hybrid engine hyb.c (2027-01-01, evening)
hyb.c (10,240-bit walk buffer; its exclusion bounds use long double, so this part is COMPUTED, not PROVED) was run on SPM systems $r=8..12$, $b\le255$ odd pure, both signs. Outputs: `r8_12/hyb_L5000/`, `r8_12/hyb_L10000/`.

| run | result |
|---|---|
| $r=8..12$, $L\le5000$, both signs | cycle list **identical** to §1–§4 (66/111/74/123/54 positive, 7/1/0/0/0 negative); overflow count 0 everywhere |
| $r=8,9,10$, $L\le10000$, both signs | same cycles again, nothing new. 4 walks overflowed ($a=255$, negative side, start $x=1$, $b=227,229,233,241$); re-walked with Python big integers: none returns to 1 before $L=10000$ (they reach about 20,000 bits). So complete. |
| $r=11$ to $L=20000$, $r=12$ to $L=40000$ | **void**: every long walk overflowed the 10,240-bit buffer; run stopped, results not used. |

**Combined exact coverage (every cycle with layer up to):**
$$r=8:\ 10000,\quad r=9:\ 10000,\quad r=10:\ 10000,\quad r=11:\ \approx17000,\quad r=12:\ \approx36900 .$$
For $r=11,12$ the bound comes from the min-trace engine of §1: a cycle with $L\le T\,(r+1-\lambda)$ has $t\le T$, so it is in that search (big integers, no long double). Up to these layers the only fertile layers are $r+1$ and, for $b$ a multiple of $\beta_q$, $2(r+1)$. Below $e<0$ (possible only when $t>1/\lambda$) nothing was found for $r=8,9,10$ up to $L=10000$; for $r=11,12$ that region starts beyond the covered layers and is not searched.
