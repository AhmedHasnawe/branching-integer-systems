# SPM with fixed $r$ and growing $b$: how cycles appear

*Ahmed Abdalmuhsin Abdalsahib, Al-Furat Al-Awsat Technical University, Samawah Technical Institute, ins.ahmd@atu.edu.iq*
*2027-01-02. [proved] / [computed] labels as usual. Pure No-MM: $a=2^{r}-1$, $b$ odd, $\gcd(a,b)=1$.*

## 1. The appearance law [proved]

For a word $w$ (letters $q_i$, $t$ odd steps, $k$ divisions) with $D=2^{k}-a^{t}>0$, put
$$\beta(w)=\frac{D}{\gcd(C,D)} .$$
Then
$$\boxed{\ \text{the system } b \text{ has the positive cycle } w\iff \beta(w)\mid b\ }$$
*Proof.* Necessity: $n_0=bC/D$ is an integer. Sufficiency: every $n_i=bC_i/D$ is then an odd integer ($C_i,D,b$ odd), and $an_i+b=2^{q_i}n_{i+1}$ with $n_{i+1}$ odd, so the letters are exactly $q_i$. This is Lemma 0 of `ray_gcd_law_report.md`; it does not need $e=0$. $\square$

So **the size of $b$ does not create cycles; the divisors of $b$ do.** Growing $b$ only makes more supports $\beta$ available, and a system has a cycle $w$ exactly when $b$ is a multiple of $\beta(w)$. The window $-t\lambda<e\le t\log_2\!\big(1+\frac{b-1}{2^{r}}\big)$ says which words can have $\beta\le b$ at all.

**One-step cycles [proved].** $t=1$, $k=r+e$: $\beta=2^{r+e}-a=2^{r}(2^{e}-1)+1$. The layer $L=r+1+e$ is fertile exactly for the multiples of
$$1,\quad 2^{r}+1,\quad 3\cdot2^{r}+1,\quad 7\cdot2^{r}+1,\ \dots$$
(fixed point $n=b/\beta$). For $b<2^{r}+1$ only the fixed point $n=b$ exists.

## 2. The spectrum of supports [computed, exact]

All primitive words with $t\le4$ ($t\le5$ for $r=4$) and $e$ anywhere in the window were enumerated, and $\beta$ computed exactly.

**$r=10$, $b\le65536$:** only 18 primitive words have $\beta\le65536$.

| $t$ | first support $\beta$ (smallest $b$) | words | excess $e$ |
|---|---|---|---|
| 1 | $1$ (fixed point), then $1025,3073,7169,15361,31745,64513$ | 7 | $0..6$ |
| 2 | $2047=2^{11}-1$ (nine words $(q,20-q)$), then $3071$ (word $(1,21)$) | 10 | $0,2$ |
| 3 | $23629$ (word $(2,11,17)$) | 1 | $0$ |
| 4 | none up to $65536$ | 0 | |

**How many systems have a cycle other than the fixed point $n=b$** (pure $b\le B$):

| $B$ | $r=4$ | $r=6$ | $r=10$ |
|---|---|---|---|
| 256 | 14 of 68 | 4 of 73 | 0 of 74 |
| 1024 | 55 of 273 | 12 of 292 | 0 of 300 |
| 4096 | 216 of 1092 | 47 of 1170 | 4 of 1201 |
| 16384 | | 182 of 4681 | 13 of 4804 |
| 65536 | | | 46 of 19218 |

Systems with a cycle of $t\ge3$: $r=4$: 71 of 1092 ($b\le4096$); $r=6$: 5 of 4681 ($b\le16384$); $r=10$: 1 of 19218 ($b\le65536$, namely $b=23629$).
Mean number of cycles per system stays near $1$: $1.375$ ($r=4$), $1.085$ ($r=6$), $1.006$ ($r=10$).

## 3. Reading

1. For fixed $r$, the **share of fertile systems does not grow** with $b$; it settles at about $20\%$ ($r=4$), $4\%$ ($r=6$) and $0.2\%$ ($r=10$) in these ranges.
2. Each new kind of cycle has a **threshold**: the smallest support of that length. For $r=10$ these are $b=1025$ (a second fixed point, layer $12$), $2047$ (two steps, layer $22$) and $23629$ (three steps, layer $33$). Below the threshold no system has it. Above it only the multiples of that support have it.
3. The thresholds grow fast with $t$ (the norm bound of the earlier report: $\beta\ge D_t/|N_t|$). So for large $r$, cycles with many steps need very large and very special $b$.
4. Caution: the enumeration is exact for $t\le4$ only. Longer words could have small supports that were not listed, although the earlier bounds make this unlikely for $r=10$.

Check: every predicted cycle for $r=10$ (18 words) was confirmed by running the orbit of $n_0=bC/D$ in the system $b=\beta$.

Code: `spm_large_b.py` (same folder).

## External results

None. Every statement here is derived in this study. The appearance law is structural (proved); the tables are computational (exact enumeration by our own code).
