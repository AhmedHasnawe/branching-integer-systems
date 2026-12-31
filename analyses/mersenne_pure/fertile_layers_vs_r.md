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
