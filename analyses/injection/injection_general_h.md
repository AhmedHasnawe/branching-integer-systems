# Shared-relations injection for pure No-MM systems with any divisor h (2026-12-30)

Companion to the papers `injection_general_h` and `no_mm_selection_conditions` (which systems are pure).
Code: `injection_general_h_tests.py` (same folder). Labels: **PROVED** (proof given here), **CHECKED** (computation, numbers below), **OPEN**.

## 0. Setting

Pure No-MM with $h\ge 3$ (and the even–even branch of $h=2$) is branch (ii):

$$a = hA,\qquad b = hB,\qquad A\neq 0,\qquad p\mid A,\ p\mid B\ \Longrightarrow\ p\mid h .$$

For $h\nmid n$ the M step and its forced division combine:

$$\frac{an+b}{h} = An+B ,$$

so the cycles are those of the **reduced map** on integers not divisible by $h$:

$$U(n)=\frac{An+B}{h^{\,e}},\qquad e = v_h(An+B)\ \ge 0 .$$

The essential difference from the binary case: the extra-division letter $e$ may be **zero** (in original letters $q_i = 1+e_i \ge 1$, so No-MM is untouched).

## 1. Word, root numerator and denominator (PROVED)

A word $w=(e_0,\dots,e_{t-1})$, $e_i\ge0$, $K=\sum e_i$, partial sums $s_0=0,\ s_i=e_0+\dots+e_{i-1}$ (non-decreasing, may repeat):

$$\Delta(w)=h^{K}-A^{t},\qquad \hat C(w)=\sum_{i=0}^{t-1}A^{\,t-1-i}\,h^{\,s_i},\qquad n_0=\frac{B\,\hat C(w)}{\Delta(w)} .$$

Link to the original variables ($k=t+K$ divisions, $d_i=i+s_i$):

$$D=h^{k}-a^{t}=h^{t}\,\Delta,\qquad \bar C=\sum a^{t-1-i}h^{d_i}=h^{t-1}\hat C,\qquad b=hB,$$

$$n_0=\frac{b\,\bar C}{D}=\frac{hB\cdot h^{t-1}\hat C}{h^{t}\Delta}=\frac{B\hat C}{\Delta}.$$

So the factor $h^t$ of $D$ is **always cancelled exactly**; only $\Delta$ carries information.

**Rotation law** (from $h^{e_0}n_1=An_0+B$):

$$h^{\,e_0}\,\hat C(\mathrm{rot}\,w)=A\,\hat C(w)+\Delta(w).$$

**Product (window) identity:** for every cycle

$$\prod_{i}\Big(A+\frac{B}{n_i}\Big)=h^{K},$$

so for positive cycles with $A,B>0$: $\;t\log_h A < K \le t\log_h(A+B)$.

## 2. Relations that are always true (PROVED)

$$\hat C\equiv h^{\,s_{t-1}}\pmod{A},\qquad \hat C\equiv A^{\,t-r}\,(1+A+\dots+A^{r-1})\pmod{h},$$

where $r$ = 1 + number of leading zero letters. And

$$\gcd(\Delta,A)=\gcd(h^{K},A),\qquad \gcd(\Delta,h)=\gcd(A^{t},h)\quad (K\ge1).$$

Consequence: every prime of $\Delta$ either is prime to $hA$ or divides $\gcd(A,h)$ (a "shared prime").

## 3. The three branches (decided by $A$, $B$, $h$ only)

| branch | condition | analogue of binary? |
|---|---|---|
| coprime | $\gcd(A,h)=1$ | yes, full analogue |
| blocked | some prime $p\mid\gcd(A,h)$ with $p\nmid B$ | only the trivial fixed point |
| shared | every prime of $\gcd(A,h)$ divides $B$ | partial |

### 3a. Coprime branch, $\gcd(A,h)=1$ (PROVED)

$$\gcd(\Delta,hA)=1,\qquad \gcd(\hat C,A)=1,\qquad \gcd(n_i,A)=1\ \text{for every cycle element}.$$

Support $\hat\beta(w)=|\Delta|/\gcd(|\Delta|,\hat C)$ is constant on the necklace. **Criterion** ($K\ge1$):

$$\text{cycle on } w\iff \hat\beta(w)\mid B\quad\text{and}\quad h\nmid B\,(1+A+\dots+A^{m-1})\ \ \text{for } 1\le m\le z+1,$$

$z$ = longest cyclic run of zero letters in $w$.
Proof: $\hat\beta\mid B$ makes $n_0$ an integer; the rotation law and $\gcd(\Delta,h)=1$ make every $n_i$ an integer; $n_i\equiv B\hat C_i\Delta^{-1}\pmod h$ and §2 give $h\mid n_i\iff h\mid B(1+\dots+A^{m-1})$; $h\nmid n_{i+1}$ makes each valuation exactly $e_i$.
The second condition is **new**: it is invisible for $h=2$ branch (i), where zero letters are impossible. It is binding: 665 words in the exhaustive test had $\hat\beta\mid B$ but no cycle because of it. In particular $h\mid B$ (with $\gcd(A,h)=1$) kills every cycle with $K\ge1$.

### 3b. Blocked branch (PROVED)

If $p\mid A$, $p\mid h$, $p\nmid B$, then $An+B\equiv B\not\equiv0\pmod p$, so $e=0$ always and

$$\mathrm{Cycles}=\Big\{\tfrac{B}{1-A}\Big\}\quad\text{if }(1-A)\mid B\text{ and } h\nmid \tfrac{B}{1-A},\ \text{else none.}$$

(In general, every cycle with $K=0$, in any branch, is this one fixed point $x=b/(h-a)$.)

### 3c. Shared branch (PROVED, weaker)

Write $\hat\beta=\hat\beta_{\rm free}\cdot\hat\beta_{\rm sh}$, with $\hat\beta_{\rm free}$ the part prime to $\gcd(A,h)$. Then

$$\hat\beta_{\rm free}\ \text{is constant on the necklace},\qquad \text{cycle on }w\iff \hat\beta(\mathrm{rot}^i w)\mid B\ \text{ and }\ h\nmid n_i\ \ \text{for every } i .$$

The shared part can change with the rotation, so **one rotation is not enough** (2,076 words in the test pass at rotation 0 and fail at another). Orbits can also hit $An+B=0$ here ($A\mid B$ is allowed), which must be excluded.

**Resonance** (PROVED): if $|A|^t=h^K$ for some word size (e.g. $h=27$, $A=-9$, $t=6$, $K=4$), then $\Delta=0$; a cycle on such $w$ needs $\hat C(w)=0$, and then every $n$ following $w$ is a cycle (infinite families). Only possible when $A$ and $h$ are powers of one integer, so only in the shared branch.

## 4. New relation with no binary counterpart: the length law (PROVED)

Let $G_0=\gcd(h-1,\,A-1)$. Since $h\equiv A\equiv1\pmod{G_0}$:

$$G_0\mid\Delta,\qquad \hat C\equiv t\pmod{G_0}\quad\Longrightarrow\quad \frac{G_0}{\gcd(G_0,B)}\ \Big|\ t .$$

Example: $(15,3,3)$: $A=5$, $B=1$, $G_0=2$, so every cycle has even $t$ (the known cycle $7\to4\to7$ has $t=2$).

## 5. Reduction and lattice (PROVED, unchanged)

Common factor $p\mid A$, $p\mid B$, $\gcd(p,h)=1$: $\mathrm{Cycles}(a,b,h)=p\cdot\mathrm{Cycles}(a,b/p,h)$. Primes of $h$ stay.
For a prime $q\nmid hA$: $q\mid\Delta\iff h^K\equiv A^t\pmod q$, and on a ray, for odd $q$,

$$v_q\big(h^{jK_0}-A^{jt_0}\big)=v_q(\Delta_0)+v_q(j).$$

(The prime 2 when $h,A$ are both odd needs the even-exponent form of lifting the exponent; not used here.)

## 6. Checks (CHECKED, run on a desktop computer)

- Raw map $(hA,hB,h)$ vs reduced map $U$: 317 pure systems, same cycles, 0 mismatches.
- Census: 3,000 random pure systems, $h\in\{2,\dots,13,15,16,18,20,21,25,27,30,36,49,60,64,81,100,210\}$, $2\le|A|\le60$, $|B|\le400$, both signs (1,500 coprime, 925 blocked, 575 shared). Cycles from all starts $|n|\le301$: 345 coprime + 268 shared + 66 blocked cycles (plus 487 resonant). Every relation of §1–§4 held: **0 failures**.
- Exhaustive "iff" test: 600 pure systems, every word with $t\le5$, $K\le8$ (1,196,237 words, 960 cycles): predicted = actual for all three branches and for $K=0$, **0 mismatches**.
- Large words: 40,000 random words $t\le14$, $K\le4t$, $|A|\le200$, $B$ chosen as multiples of the support (27,234 real cycles): **0 mismatches**.
- $A=\pm1$ (coprime, e.g. $(6,30,6)$): 3,689,280 words, 7,402 cycles, 0 mismatches.
- Free-part invariance: 596,398 words, 0 changes. Length law: 224,360 words excluded, 71 cycles all obey it. Ray rule: 126,924 cases, 0 failures.

## 7. Open

- A closed form for the shared part $v_p(\hat C)$, $p\mid\gcd(A,h)$, that would give a one-rotation test in the shared branch.
- As in the binary case, deciding whether a given system has a word with $\hat\beta\mid B$ at a given length (e.g. $B=1$: $\hat C\equiv0\pmod{|\Delta|}$) stays the open core.

## Workflow for any h
1. Reduce: remove primes $p\nmid h$ common to $a,b$. Write $a=hA$, $b=hB$.
2. Branch: blocked → only $B/(1-A)$. Resonant $(t,K)$ → treat apart.
3. Filter lengths: $\tfrac{G_0}{\gcd(G_0,B)}\mid t$; window $A^t<h^K\le(A+B)^t$.
4. Per necklace: coprime → $\hat\beta\mid B$ plus the zero-run condition; shared → every rotation.
