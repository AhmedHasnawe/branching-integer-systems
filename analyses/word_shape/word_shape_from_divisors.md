# Word shape from the allowed divisors of the denominator (2026-12-30)

Question (AHMED): if we fix the divisors of the system (the allowed supports $\hat\beta\mid B$) from the denominator $\Delta$ of the cycle equation, can we determine the shape of the words compatible with them?

Setting: pure No-MM system, coprime branch $\gcd(A,h)=1$ (`analyses/injection/injection_general_h.md`). Labels: **PROVED**, **CHECKED**, **OPEN**.
Code: `word_shape_tests.py`; full output: `word_shape_tests_output.txt` (same folder).

$$U(n)=\frac{An+B}{h^{e}},\qquad \Delta=h^{K}-A^{t},\qquad \hat C=\sum_{i=0}^{t-1}A^{t-1-i}h^{s_i},\qquad n_0=\frac{B\hat C}{\Delta}.$$

## 1. Fixing the divisors = shrinking the denominator (PROVED)

Put $\Delta'=|\Delta|/\gcd(\Delta,B)$. Then

$$\hat\beta\mid B\iff \Delta'\mid \hat C .$$

Proof: with $g=\gcd(\Delta,\hat C)$, $\hat\beta=|\Delta|/g$ divides $B$ iff $\Delta\mid B\hat C$ (because $\gcd(\Delta/g,\hat C/g)=1$), and $\Delta\mid B\hat C$ iff $\Delta'\mid\hat C$ (same argument with $\gcd(\Delta,B)$).
So the allowed divisors remove exactly the part $\gcd(\Delta,B)$ of the denominator; what is left, $\Delta'$, must be absorbed by the word.

## 2. Each allowed divisor is a child system (PROVED)

If the support is exactly $d\mid B$, then

$$n_0=\pm\frac{B}{d}\cdot\frac{\hat C}{\gcd(\Delta,\hat C)},$$

and since $\hat\beta$ is constant on the necklace (coprime branch), **every element of the cycle is a multiple of $B/d$**. When $\gcd(B/d,h)=1$, $n_i=(B/d)\,m_i$ with $(m_i)$ a native cycle (support $d$) of the child $U_d(m)=(Am+d)/h^{e}$, on the same word.
So the words of support $d$ are exactly the native words of the child system $(A,d,h)$: fixing the divisor list splits the problem into one native problem per divisor.

## 3. Local shape for one prime power of $\Delta'$ (PROVED)

Coprime branch: $\gcd(\Delta,hA)=1$, so every prime $p\mid\Delta'$ is prime to $hA$. For $q=p^{k}\,\|\,\Delta'$:

$$q\mid\hat C\iff \sum_{i=0}^{t-1}h^{s_i}A^{-i}\equiv0\pmod q .$$

Only $s_i \bmod \mathrm{ord}_q(h)$ and $i \bmod \mathrm{ord}_q(A)$ matter. For odd $p$, with $g$ a generator of $(\mathbb Z/q)^{\times}$, define the **phase walk**

$$x_i=s_i\,\mathrm{ind}_g h-i\,\mathrm{ind}_g A \pmod{\varphi(q)},\qquad x_{i+1}-x_i=e_i\,\mathrm{ind}_g h-\mathrm{ind}_g A .$$

It closes after $t$ steps because $h^{K}\equiv A^{t}\pmod q$. With $N_r$ = number of visits to phase $r$:

$$q\mid\hat C\iff\sum_{r}N_r\,g^{\,r}\equiv0\pmod q .$$

So, prime by prime, the word's shape is **the visit histogram of a closed walk**, and the order of the visits does not matter. The condition is linear in the histogram.

Special primes (PROVED):
- $h\equiv1\pmod p$, $A\not\equiv1$: $\hat C\equiv(A^{t}-1)/(A-1)\equiv0$, automatic for every word (first power only).
- $h\equiv A\equiv1\pmod p$: $\hat C\equiv t$, which gives the length law $p\mid t$.
- $A\equiv1\pmod p$: $\sum h^{s_i}\equiv0$, only the histogram of $s_i \bmod \mathrm{ord}_p h$.
- $(21,70,7)$, prime 2: $v_2(\Delta)=2$ exactly when $t,K$ are both odd, and then $\hat C\equiv t\equiv1\pmod 2$. So **2 can never be removed** from $\hat\beta$ at that level (0 of 37,647 words, CHECKED).

## 4. All primes together: a finite automaton (PROVED, CHECKED)

Horner form $r_{i+1}=A\,r_i+h^{s_i}$, $r_t=\hat C$. The compatible words of size $(t,K)$ are exactly those accepted by the automaton with states $(s_i,\ r_i \bmod \Delta')$ that end in $r=0$. Counts by this automaton equal the enumeration in all 8 test cases.
Because $\Delta'$ grows like $h^{K}$, this congruence is global: apart from the special primes, no local pattern of letters describes the compatible words. The expected number of passes if $\hat C$ behaved randomly is $\sum 1/\Delta'$.

## 5. Tests (CHECKED)

$(21,70,7)$: $A=3$, $B=10$, $h=7$, letters $e\ge0$, all primitive necklaces $t\le9$, $K\le\lceil t\log_7 13\rceil+2$ (125,287 words). Allowed supports $1,2,5,10$:

| word | $t$ | $K$ | $\Delta$ | $\hat\beta$ | $n_0$ | $B/\hat\beta$ | cycle |
|---|---|---|---|---|---|---|---|
| (0,1) | 2 | 1 | −2 | 1 | −20 | 10 | yes (−20, −50) |
| (0,2) | 2 | 2 | 40 | 10 | 1 | 1 | yes, native (1, 13) |
| (0,0,0,0,3,0,1) | 7 | 4 | 214 | 2 | 115 | 5 | yes |
| (0^6,2,2) | 8 | 4 | −4160 | 5 | −8 | 2 | no: zero run of 6 |

Plus the $K=0$ fixed point $-5$. Sum of $1/\Delta'$ = 4.27, actual passes 4.

$3n+5$ ($h=2$): $A=3$, $B=5$, letters $e\ge1$, $t\le8$, $K\le3t$ (112,317 words). Supports $1,5$: support 1 gives $5\times$ the cycles of $3n+1$ ($-5, 5, -25, -85$); support 5 gives the native cycles $1, 19, 23$. Sum of $1/\Delta'$ = 9.69, actual 7.

Per prime power $q\le50$, the rate of $q\mid\hat C$ is close to $1/q$ for odd primes (e.g. 7: 0.1428 vs 0.1429; 11: 0.0907 vs 0.0909), except the special prime 2 in $(21,70,7)$ (0 at $q=2$; $q=4,8,16,64$: 0.51, 0.37, 0.18, 0.045, well above $1/q$).
Histogram test: 6 cases, 4,272 words, 1,619 histograms, no histogram with mixed outcome.
Theorems 1 and 2 were asserted on every word and every real cycle: no failure.

## 6. Open

- 2-adic law for $h,A$ both odd (the excess at $q=4,8,16,64$): closed form for $v_2(\hat C)$ in terms of $t$ and the word.
- Whether the histogram condition for small $p$ plus the length/zero-run laws can be made into a constructive generator of compatible words faster than the automaton.
