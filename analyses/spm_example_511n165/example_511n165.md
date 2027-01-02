# Second worked example: $511n+165$ (SPM$_9$), an inherited cycle

Chosen to differ from the report's example $8191n+129$ in three ways:
$r=9$ instead of $13$; **two** admissible states below $b$ instead of one (so one candidate has to be eliminated); and the non-fixed cycle is **inherited** (scaled from $511n+33$), not native.
Then the analysis is pushed below the ray: deficits $d=1,\dots,10$ are excluded at **every** period.

$$a=2^{9}-1=511,\qquad b=165=3\cdot5\cdot11,\qquad \gcd(511,165)=1,\qquad e=k-9t,\qquad L=t+k .$$

(Pure: $511=7\cdot73$ shares no prime with $165$.)

## 1. First fertile layer

$$511\cdot165+165=2^{9}\cdot165 ,$$

so $165$ is a fixed point, word $(9)$, $(t,k)=(1,9)$, $L=10=r+1$.

## 2. Admissible states

If $x$ precedes $n$, then $2^{q}n=511x+165$, hence

$$n\equiv 165\cdot 2^{j}\pmod{511},\qquad j\equiv -q \pmod 9 .$$

| $j$ | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|---|
| $v$ | 165 | 330 | 149 | 298 | 85 | 170 | 340 | 169 | 338 |
| odd lift $u$ | 165 | 841 | 149 | 809 | 85 | 681 | 851 | 169 | 849 |

All admissible states are $u+1022h$. In increasing order, without $165$:

$$u_1=85,\ u_2=149,\ u_3=169,\ u_4=681,\ u_5=809,\ u_6=841,\dots$$

**Two** of them lie below $b=165$: $85$ and $149$.

## 3. Ordered products

$$F(n)=\frac{511n+165}{512n}=1+\frac{165-n}{512n},\qquad 2^{e}=\prod_i F(n_i)\le P_t=\prod_{i=1}^{t}F(u_i).$$

| $t$ | $u_t$ | $P_t$ | decimal |
|---|---|---|---|
| 1 | 85 | $\dfrac{545}{544}$ | 1.00184 |
| 2 | 149 | $\dfrac{2599105}{2593792}$ | 1.00205 = $U$ (maximum) |
| 3 | 169 | | 1.00200 |
| 4 | 681 | | 1.00052 |
| 5 | 809 | | 0.99896 < 1 |

- $U<2$, so $e>0$ is impossible.
- $P_5<1$, so $H=4$: a non-fixed cycle with $e=0$ has $t\le 4$ and minimum $85$ or $149$.

## 4. The two candidates

**Start 149** (traced for $H=4$ steps):

$$149\xrightarrow{4}4769\xrightarrow{2}609281\xrightarrow{2}77835689\xrightarrow{2}9943509311$$

no return within 4 steps, so $149$ is **not** the minimum of any cycle with $e\ge 0$.

**Start 85:**

$$511\cdot85+165=43600=2^{4}\cdot 2725,\qquad 511\cdot2725+165=1392640=2^{14}\cdot 85 ,$$

$$85\xrightarrow{4}2725\xrightarrow{14}85,\qquad Q=(4,14),\quad (t,k)=(2,18),\quad L=20,$$

and indeed $F(85)\,F(2725)=1$ exactly (checked).

## 5. Why this cycle is inherited, not native

For $(t,k)=(2,18)$:

$$D=2^{18}-511^{2}=1023=3\cdot11\cdot31,\qquad C=511+2^{q},\qquad n_0=\frac{165\,C}{1023}=\frac{5\,C}{31}.$$

The offset supplies $3\cdot 11$; the word must supply $31$. Since $2^{10}\equiv1 \pmod{1023}$,

$$2C\equiv 2^{q+1}-1 \pmod{1023},\qquad \gcd(C,1023)=2^{\gcd(10,\,q+1)}-1,\qquad 31\mid C\iff 5\mid (q+1).$$

| word | $C$ | $\gcd(C,D)$ | $\gcd(165C,D)$ | left in denominator | $n_0$ |
|---|---|---|---|---|---|
| (1,17) | 513 | 3 | 33 | 31 | 2565/31 |
| (2,16) | 515 | 1 | 33 | 31 | 2575/31 |
| (3,15) | 519 | 3 | 33 | 31 | 2595/31 |
| **(4,14)** | **527 = 17·31** | **31** | **1023** | **1** | **85** |
| (5,13) | 543 | 3 | 33 | 31 | 2715/31 |
| (6,12) | 575 | 1 | 33 | 31 | 2875/31 |
| (7,11) | 639 | 3 | 33 | 31 | 3195/31 |
| (8,10) | 767 | 1 | 33 | 31 | 3835/31 |
| (9,9) | 1023 | 1023 | 1023 | 1 | 165 (fixed point twice) |

The support is

$$\beta=\frac{D}{\gcd(D,C)}=\frac{1023}{31}=33\ne165 ,$$

so by Lemma 1 the cycle is the cycle of $511n+33$ multiplied by $165/33=5$:

$$511n+33:\quad 17\xrightarrow{4}545\xrightarrow{14}17,\qquad 85=5\cdot17,\ \ 2725=5\cdot545,\qquad \gcd(85,165)=5=\frac{b}{\beta}.$$

**Conclusion on the ray:** $511n+165$ has **no native non-fixed cycle** with $e\ge0$. Its only native cycle is the fixed point $165$; the two-cycle is inherited from $b=33$ (the native one appears in the report's table for $r=9$).

## 6. Below the ray: deficits $d=1..10$ excluded at every period

A further positive cycle has $k=9t-d$ with $d\ge1$. Three exact conditions:

1. **sign:** $2^{k}>511^{t}$, i.e. $511^{t}<2^{9t-d}$, which gives $t\ge t_{\min}(d)$;
2. **ordered product:** $2^{-d}\le P_t$, which gives $t\le H_d$;
3. **minimum bound** (geometric mean, report eq. 7): $m\le Z_d\,b$, with integer $Z_d$ certified by
$$2^{9t-d}\,Z_d^{\,t}\ \ge\ (511Z_d+1)^{t}\quad\text{for every } t\in[t_{\min},H_d].$$

So for each $d$ the period lies in a **narrow window** of only 11 to 14 values:

| $d$ | $t_{\min}$ | $H_d$ | $Z_d$ | admissible starts | steps | returns |
|---|---|---|---|---|---|---|
| 1 | 355 | 365 | 781 | 1,135 | 411,364 | 0 |
| 2 | 710 | 720 | 781 | 1,135 | 811,449 | 0 |
| 3 | 1064 | 1075 | 2,911 | 4,230 | 4,528,993 | 0 |
| 4 | 1419 | 1430 | 1,730 | 2,515 | 3,577,874 | 0 |
| 5 | 1773 | 1785 | 6,416 | 9,324 | 16,571,981 | 0 |
| 6 | 2128 | 2140 | 2,911 | 4,230 | 9,015,838 | 0 |
| 7 | 2482 | 2495 | 13,264 | 19,273 | 47,886,616 | 0 |
| 8 | 2837 | 2849 | 4,419 | 6,421 | 18,219,382 | 0 |
| 9 | 3191 | 3204 | 32,603 | 47,372 | 151,177,725 | 0 |
| 10 | 3546 | 3559 | 6,416 | 9,324 | 33,041,797 | 0 |

Every admissible $m\le Z_d b$ was traced exactly (GMP) for $H_d$ steps. No return with deficit $d$. So **no positive cycle with $1\le d\le 10$ exists, at any period.**

The next deficit, $d=11$, needs $511^{t}<2^{9t-11}$, first at $t=3900$, so $L\ge 10\cdot3900-11=38989$. Larger $d$ give larger layers.

## Result

$$\boxed{\text{The only positive primitive cycles of } 511n+165 \text{ up to layer } 38{,}988 \text{ are } 165\ (L=10) \text{ and } 85\to2725\ (L=20,\ \text{inherited}).}$$

This is a complete proof: the algebra of sections 1 to 5, plus a finite exact computation for $d\le10$. For comparison, the report's general bound for $r=9$ reaches layer 10,636 (deficits 1 and 2).

Two observations that are new relative to the report:

- The window for each deficit is short, $H_d-t_{\min}\le 14$. Each deficit is therefore a **finite** check with no layer cutoff. The cost is governed by $Z_d$, which jumps when $t\lambda-d$ is tiny ($d=9$: $Z=32603$; $d=11$: $Z\approx452{,}000$, so the search stops at 10).
- The same idea works for every SPM system: excluding deficit by deficit replaces the "search to layer $A$" with an exact certificate.

## Independent checks (pure Python, separate from the GMP program)

- Brute force over every odd $m<30000$ (no residue filter), 600 steps: returns only $(165,t=1)$ and $(85,t=2,k=18)$.
- $F(85)F(2725)=1$ exactly, and the $511n+33$ cycle $17\to545\to17$ recomputed.
- $d=1$ recomputed over **every** odd $m\le 781\cdot165$ (no residue filter), $t\le365$: no return.
- Negative fixed points: $511-2^{q}\in\{509,507,503,495,479,447,383,255\}$, and none divides $165$, so there are none.

## Files (analyses/spm_example_511n165/)

`part1.py` (+`part1_output.txt`): residues, products, candidates, word table. `windows_exact.py` (+`windows.csv`): exact $t_{\min}$, $H_d$, $Z_d$. `deficit_search.cpp` (+`deficit_search_output.csv`): GMP search. `independent_check.py`.
