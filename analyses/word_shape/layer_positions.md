# Divisors of words inside one layer: effect of the positions (2026-12-31)

Question (AHMED): inside one layer (same number $t$ of multiplications and $K$ of divisions, middle channel), words differ only in the **positions** of multiplications and divisions. Can we frame the divisors $\gcd(\Delta,\hat C)$ of these words?
Coprime branch $\gcd(A,h)=1$, pure systems. The layer fixes $\Delta=h^K-A^t$; only $\hat C$ moves. $B$ plays no role here (it only decides which supports are allowed).
Code: `layer_positions_tests.py`, output `layer_positions_output.txt` (same folder).

A word = a staircase of heights $0=s_0\le s_1\le\dots\le s_{t-1}\le K$ (binary $h=2$: strictly increasing, $s_i=d_i$):

$$\hat C(w)=\sum_{i=0}^{t-1}A^{\,t-1-i}\,h^{\,s_i}.$$

## 1. Move law (PROVED, CHECKED)
Moving one division across the $j$-th multiplication ($s_j\to s_j+1$):

$$\hat C(w')-\hat C(w)=(h-1)\,A^{\,t-1-j}\,h^{\,s_j}.$$

## 2. Forced divisors of the layer (PROVED, CHECKED)
Since $\gcd(\Delta,hA)=1$, every move changes $\hat C$ by $(h-1)\times$ a unit mod $\Delta$. Hence, for a layer with at least two words and any word $w^*$ of it:

$$G_{\text{layer}}=\gcd_{w}\gcd(\Delta,\hat C(w))=\gcd\big(\Delta,\ \hat C(w^*),\ h-1\big).$$

Taking the lowest word ($s_i=0$, letters $\ge0$): $G_{\text{layer}}=\gcd\!\big(A^t-1,\ \tfrac{A^t-1}{A-1},\ h-1\big)$.
- $h=2$: $G_{\text{layer}}=1$. No divisor is forced; every divisor of $\Delta$ depends on positions.
- $(21,70,7)$, $A=3$, $h=7$: $G_{\text{layer}}=2$ when $t$ is even, else 1.
So $\Delta$ splits as: forced part $G_{\text{layer}}$ (same for all words) × position-dependent part.

## 3. Position equation for each prime (PROVED)
For a prime $p\mid\Delta$, $p\nmid h-1$, and any slot $j$:

$$p\mid\hat C\iff h^{\,s_j}\equiv-A^{-(t-1-j)}\sum_{i\ne j}A^{\,t-1-i}h^{\,s_i}\pmod p .$$

Given all the other positions, **position $s_j$ is fixed modulo $\mathrm{ord}_p(h)$** (one residue class, or none if the right side is not a power of $h$ mod $p$). Same with $p^k$ and $\mathrm{ord}_{p^k}(h)$. Equivalently (earlier note `word_shape_from_divisors.md`): only the visit histogram of the phase walk $x_i=s_i\,\mathrm{ind}\,h-i\,\mathrm{ind}\,A$ matters.

**Repeated words (PROVED):** $\hat C(u^m)=\hat C(u)\,\Delta(u^m)/\Delta(u)$, so a repeated word has the same support as its base $u$.

## 4. Worked examples (CHECKED)
**$7n+b$, $h=2$, layer $t=3$, $k=9$:** $\Delta=2^9-7^3=169=13^2$, 28 words. Mod 13:

$$\hat C\equiv 49+7\cdot2^{d_1}+2^{d_2}\equiv 10+7\cdot2^{d_1}+2^{d_2}\pmod{13}.$$

Only $(d_1,d_2)=(3,6)$ solves it in $1\le d_1<d_2\le8$: the word $(3,3,3)=(3)^3$, $\hat C=169$, support 1 (it repeats the fixed-point word of layer $t=1$, $\Delta=1$). The other 27 words have $\gcd=1$, support 169.
**$(21,70,7)$, layer $t=4$, $K=3$:** $\Delta=262=2\cdot131$, 20 words. All 20 have $\gcd=2$ (forced, $t$ even); 131 divides none.

## 5. Exhaustive check on random pure layers (CHECKED)
19,200 layers, 4,569,600 words; $h\in\{2,3,4,5,6,7,10,12\}$, $2\le|A|\le31$, $\gcd(A,h)=1$, $2\le t\le7$.
- Move law: 0 failures. Forced-divisor formula: 0 failures. Lowest-word formula $\gcd(\Delta,\tfrac{A^t-1}{A-1})=\gcd(\tfrac{A^t-1}{A-1},h^K-1)$: 0 failures.
- Primes $p\mid\Delta$, $p\nmid h-1$: never divide all words of a layer (as §2 says). In layers with at least $3p$ words: 10,459 divide some words, 1,087 divide none.
- Share of words with $p\mid\hat C$ is near $1/p$ (5: 0.2011; 11: 0.0896; 29: 0.0351) but higher when $\mathrm{ord}_p(h)$ is small (13: 0.0914; 37: 0.0390, where $10^3\equiv1 \bmod 37$).

## 6. Open
- Closed count of words in a layer with $p\mid\hat C$, as a function of $\mathrm{ord}_p(h)$, $\mathrm{ord}_p(A)$, $t$, $K$.
- Which primes divide no word of a large layer (the 1,087 cases): likely when the right side of §3 never falls in $\langle h\rangle$.
