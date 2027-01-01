# Shape of the words whose numerator is divisible by a given odd number m (2026-12-31)

Question (AHMED): what is the shape of the word that divides 7? 49? any odd number?
Setting: binary branch ($h=2$, $a$ odd, pure), original letters $q_i\ge1$, $d_0=0$, $d_i=q_0+\dots+q_{i-1}$, $k=\sum q_i$:

$$C=\sum_{i=0}^{t-1}a^{\,t-1-i}\,2^{\,d_i},\qquad D=2^{k}-a^{t}.$$

Work space (author's rule): $D>0$, $C>D$, middle channel (the two extreme words $d_i=i$ and $d_i=k-t+i$ removed).
Code `divisor_m_word_shape.py`, output `divisor_m_word_shape_output.txt` (same folder). Labels PROVED / CHECKED / OPEN.

## 1. Which m are possible (PROVED)
If a prime $p$ divides $a$: $C\equiv2^{d_{t-1}}\not\equiv0\pmod p$. So **$m$ must be prime to $a$**. (For $3n+b$: no multiple of 3; for $5n+b$: no multiple of 5.) Checked: 0 words for $p=a=3,5,7$.

## 2. General rule for any odd $m$ prime to $a$ (PROVED)

$$m\mid C\iff\sum_{i=0}^{t-1}a^{-i}\,2^{\,d_i}\equiv0\pmod m .$$

- The last letter $q_{t-1}$ never enters $C$ (it only fixes $k$, hence $D$).
- Each position $d_i$ matters only modulo $\mathrm{ord}_m(2)$; each index $i$ only modulo $\mathrm{ord}_m(a)$.
- Composite $m$: one such condition per prime power (Chinese remainders).

**Phase walk.** For $m=p^e$ ($p$ odd), take a primitive root $g$ and

$$x_i=d_i\,\mathrm{ind}_g2-i\,\mathrm{ind}_g a\pmod{\varphi(m)},\qquad x_0=0,\qquad x_{i+1}-x_i=q_i\,\mathrm{ind}_g2-\mathrm{ind}_g a .$$

So the letters drive a walk on a circle of $\varphi(m)$ points, each letter moving it by a fixed step, and

$$m\mid C\iff\sum_{i}g^{\,x_i}\equiv0\pmod m .$$

Only the **visit counts** $N_r$ matter, not the order. Because $g^{\varphi/2}\equiv-1$, opposite points cancel. Put $M_r=N_r-N_{r+\varphi/2}$:

$$m\mid C\iff\sum_{r=0}^{\varphi/2-1}M_r\,g^{\,r}\equiv0\pmod m .$$

## 3. The number 7 (PROVED, CHECKED)
$a=3$: $g=3$, $2\equiv3^2$, so $x_i=2d_i-i \pmod 6$; a letter moves the walk by $2q-1$:

$$q\equiv1\ (\mathrm{mod}\ 3)\to+1,\qquad q\equiv2\to+3,\qquad q\equiv0\to-1\quad(\text{on a hexagon}).$$

$$7\mid C\iff M_0+3M_1+2M_2\equiv0\pmod 7,\qquad M_r=N_r-N_{r+3}.$$

The simplest shape: a **balanced hexagon** ($M=0$: each vertex visited as often as its opposite), e.g. $q=(2,2,2,1)$, $C=175=7\cdot25$, phases $0,3,0,3$. Another: $q=(3,1,2)$, $C=49$, $M=(2,0,-1)$.
$a=5$: $x_i=2d_i-5i \pmod 6$, step $2q-5$; same folded rule with $g=3$.

## 4. The number 49 (PROVED, CHECKED)
$\varphi(49)=42$, $\mathrm{ord}_{49}2=21$. $a=3$: $x_i=26d_i-i\pmod{42}$, step $26q-1$ (letters matter mod 21). $49\mid C$ needs $7\mid C$ first; about $1/7$ of those lift (3,919 of 27,004).
Example: $q=(3,1,2)$, $C=49$; $q=(5,3,2,1)$, $C=2107=49\cdot43$.

## 5. Checks (CHECKED)
All words $t\le9$ ($a=3$) or $t\le7$ ($a=5$), $k$ from $\lfloor t\log_2a\rfloor+1$ up 6 more, in the space above.

| a | m | words | m divides C | share | 1/m | m divides gcd(C,D) |
|---|---|---|---|---|---|---|
| 3 | 7 | 189,584 | 27,004 | 0.1424 | 0.1429 | 2,397 |
| 3 | 49 | 189,584 | 3,919 | 0.0207 | 0.0204 | 0 |
| 5 | 7 | 100,469 | 13,660 | 0.1360 | 0.1429 | 821 |
| 5 | 49 | 100,469 | 1,977 | 0.0197 | 0.0204 | 60 |
| 3 | 11 | 189,584 | 17,241 | 0.0909 | 0.0909 | 322 |
| 5 | 13 | 100,469 | 7,706 | 0.0767 | 0.0769 | 150 |

Phase rule and folded rule: 0 failures in every row. Histogram test: no histogram with mixed outcome (all rows).
For $m$ to leave the support, it must divide both $C$ and $D$; $m\mid D\iff 2^k\equiv a^t\pmod m$ is a condition on the layer only.

## 6. General h
Replace 2 by $h$ and $d_i$ by the heights $s_i$ (letters $e_i\ge0$); add $\gcd(m,h)=1$. Same proofs.

## 7. Open
- Exact count of words with $m\mid C$ in a layer (near $|{\rm layer}|/m$, but not exact).
- A direct description of all solutions of the folded rule for 49 (21 coordinates), beyond the walk itself.
