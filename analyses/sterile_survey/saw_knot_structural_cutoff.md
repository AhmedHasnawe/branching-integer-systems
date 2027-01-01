# The structural link between C and D that fixes the last fertile layer (2026-12-31)

Author's direction: no probability. Define the fertile layer exactly, and find the structural link between the
numerator $C$ and the denominator $D$ that fixes the last fertile layer and says why. Labels: **DEFINITION**,
**PROVED**, **COMPUTED (exact, complete)**, **OPEN**. No statistics are used anywhere below.

## 1. Definitions
Pure No-MM, $h=2$, $a,b$ odd, $\gcd(a,b)=1$; positive side, cycle-equation space $D>0$, $C>D$.
A word $Q=(q_0,\dots,q_{t-1})$, $q_i\ge1$, $k=\sum q_i$, $L=t+k$.

- **New (primitive) cycle**: a cycle whose word is not a power $P^j$, $j\ge2$, of a shorter word.
- **Rumination**: the word $P^j$ of an already existing cycle on $P$. It exists on every layer $jL_P$, forever.
- **DEFINITION. Fertile layer** $L$ of the system: a layer that holds at least one new cycle. Ruminations do not count.
- **Last fertile layer** $L^*$: the largest fertile layer (if the set of fertile layers is finite).

## 2. The hidden link (PROVED)
Let $n_0,\dots,n_{t-1}$ be the odd elements of a cycle, $n_{i+1}2^{q_i}=a\,n_i+b$. Multiplying the $t$ steps:

$$2^{k}=\prod_{i=0}^{t-1}\Big(a+\frac{b}{n_i}\Big),\qquad\text{so}\qquad
\frac{D}{a^{t}}=\frac{2^{k}-a^{t}}{a^{t}}=\prod_{i=0}^{t-1}\Big(1+\frac{b}{a\,n_i}\Big)-1 .$$

And for every rotation $Q_i$ of the word (the rotation that starts at $n_i$):

$$\frac{C(Q_i)}{D}=\frac{n_i}{b}\qquad\big(\text{the cycle equation } n_i D=b\,C(Q_i)\big).$$

So $C$ and $D$ are not independent: on a cycle, $D$ is fixed by the elements themselves, and $C$ is $D$ times
element over $b$. The relations $C$ odd, $\gcd(C,a)=1$, $\gcd(D,2a)=1$, $\beta=D/\gcd(D,C)\mid b$ all hold.

**Consequence (window, PROVED).** If the smallest element is $m$, then $n_i\ge m$ for all $i$ and

$$t\log_2 a\;<\;k\;\le\;t\log_2\!\Big(a+\frac{b}{m}\Big),\qquad\text{equivalently}\qquad m\le\frac{b}{2^{k/t}-a}.$$

A cycle whose elements are all large must have $2^k$ squeezed against $a^t$: $D$ tiny compared with $a^t$.

## 3. The saw knot as an exact two-part statement (PROVED)
Fix any bound $B$. Every new cycle falls in exactly one of two cases:

1. **Small minimum, $m\le B$.** Trace each odd start $m\le B$ (not divisible by $a$) until it returns to $m$
   (then $m$ is the minimum of a cycle), falls below $m$, or reaches a known cycle whose minimum is not $m$
   (in both last cases $m$ is not the minimum of any cycle). If every start ends this way, the list of cycles with
   minimum $\le B$ is **complete at every layer, with no limit on $L$**.
2. **Large minimum, $m>B$.** Then by the window every element exceeds $B$ and

   $$0\;<\;k-t\log_2 a\;<\;t\log_2\!\Big(1+\frac{b}{aB}\Big).$$

   Since $k$ is an integer, $t$ must satisfy
   $\lceil t\log_2 a\rceil-t\log_2 a<t\log_2(1+b/(aB))$ (for $t\log_2 a$ not an integer). This is a **Diophantine condition on the layer only**:
   it picks the $t$ for which $t\log_2 a$ falls just below an integer, i.e. the $t$ built from the convergent
   denominators of $\log_2 a$.
   **Correction (2027-01-01, after an external review).** The value $k=\lceil t\log_2 a\rceil$ is forced only while the
   window width $w=t\log_2(1+b/(aB))$ is at most $1$. The width grows linearly in $t$; once $w>1$ the window holds
   more than one integer $k$, and once $w\ge1$ the condition is satisfied automatically, so it excludes nothing for
   $t\ge1/\log_2(1+b/(aB))\approx aB\ln2/b$. The Diophantine condition therefore restricts only the range
   $t<1/\log_2(1+b/(aB))$; it does not close all depths.

So the fertile layers are contained in
(layers of the finitely many cycles found in case 1) $\cup$ (the candidate layers of case 2).
Case 2's candidate layers move outward as $B$ grows, without any statistics.

## 4. 3n+17 (the author's example) — COMPUTED, exact and complete
Tracer `trace_min_bound.c` (128-bit integers, no overflow, run on a desktop computer), $B=10^{10}$:
all 3,333,333,333 odd starts $m\le10^{10}$ with $3\nmid m$ resolved: 3,333,333,329 fall below themselves,
1 ($m=11$) runs into the cycle of 23, 0 unresolved, and exactly three cycles:

| minimum | $t$ | $k$ | layer $L$ | kind |
|---|---|---|---|---|
| 17 | 1 | 2 | 3 | inherited ($17\times$ the cycle 1 of $3n+1$) |
| 1 | 2 | 7 | 9 | native |
| 23 | 18 | 31 | 49 | native |

Case 2 with $B=10^{10}$, $\log_2(1+17/(3\cdot10^{10}))$: the first $t$ allowed is $t=47{,}468$, $k=75{,}235$.

**THEOREM (3n+17, positive).** The fertile layers below $L=122{,}703$ are exactly $3,\,9,\,49$. So $L^*=49$ on the whole
range $L<122{,}703$, and the reason is exact: a new cycle in a layer $50\le L<122{,}703$ would need either a minimum
$\le10^{10}$ (all such starts are traced, none closes) or all elements $>10^{10}$, which forces
$0<k-t\log_2 3<t\log_2(1+17/(3\cdot10^{10}))$, impossible for every $t<47{,}468$.

Beyond that, the only layers where a new cycle is not yet excluded are the candidate layers
$122{,}703,\ 163{,}031,\ 205{,}078,\ 245{,}406,\ 285{,}734,\dots$ (1,640 of them with $t<2\cdot10^{6}$). Their $t$ are
built from the convergent denominators $665$ and $15{,}601$ of $\log_2 3$ (convergents $1054/665$, $24727/15601$);
consecutive candidate $t$ differ by 665 in 1,501 of the 1,639 gaps.

## 5. Why the knot is a knot
- The link $2^k=\prod(a+b/n_i)$ ties every deep cycle to one of two things: a small element (a finite, fully checkable
  set of starts, whose trajectories either close or not, once and for all), or $2^k$ almost equal to $a^t$ (a property of
  $\log_2 a$ alone, independent of $b$ and of the word).
- A ray of a born cycle (rumination) is not new: it reuses the same elements, so it never contradicts this.
- What fixes $L^*$: the largest layer among cycles with small minimum, as long as no cycle with all elements huge exists.
  That second part is controlled by how well $\log_2 a$ is approximated by fractions $k/t$ from above.

## 6. OPEN
- To push the theorem from $L<122{,}703$ to all layers one must exclude cycles with all elements $>B$ on the
  candidate layers. Each larger $B$ removes the first candidates (the first allowed $t$ grows with $B$, at a pace set by
  the convergents of $\log_2 3$); doing it for every $B$ is the same core as for $3n+1$ (no proof known).
- For $a\ge5$ the tracer in case 1 does not stop (typical trajectories grow, $\log_2 a>2$), so case 1 needs another
  exact stopping rule. Open.

Files: `trace_min_bound.c` (run: `./trace 3 17 10000000000 1000`), this note.

## 7. Check of the identity and the window on many pure systems (COMPUTED, exact integers)
Script `verify_window.py`, table `window_check_cycles.csv` (one row per cycle). Purity checked explicitly for every
system: (P1) No-MM = ($h=2$ and $a\equiv b \pmod 2$) or ($h\mid a$ and $h\mid b$); (P2) every prime of $\gcd(a,b)$ divides $h$.
Systems: $h=2$ odd branch $a\in\{3,\dots,45\}$, $b\in\{1,\dots,99\}$ odd; shared branch $a=hA$, $b=hB$, $h=2..10$,
$A=1..15$, $B=1..40$ (1,202 impure triples skipped). Cycles: all reached from starts $|n|\le300$, both signs.
Checked with integers only (no logarithms):

$$h^{K}\prod n_i=\prod(An_i+B),\qquad A^{t}<h^{K},\qquad h^{K}m^{t}\le(Am+B)^{t}\quad(\text{positive cycles}),$$

$$h^{K}<A^{t},\qquad h^{K}|m|^{t}\ge(A|m|-B)^{t}\quad(\text{negative cycles}),$$

and the same in the original variables $a,b,k$.
Result: 5,070 pure systems ($h=2$: 1,369; $h=3..10$: 383 to 560 each), 6,527 cycles (3,689 positive, 2,838 negative;
3,498 with $t\ge2$, 571 with $t\ge10$, longest $t=569$). **0 violations.** Equality in the upper bound occurs exactly
for the 3,029 fixed points ($t=1$), as the proof says (equality iff all elements equal $m$).

## 8. The Collatz root 3n+1 (both signs)
Same two-case split. Case 1 by `trace_min_bound.c` with $B=10^{10}$ (COMPUTED, complete, 128-bit, 0 unresolved):
- positive: all 3,333,333,333 starts $m\le10^{10}$, $3\nmid m$: 3,333,333,332 fall below themselves, one cycle: $1$ ($t=1,k=2,L=3$);
- negative (run as $3n-1$, $n\mapsto-n$): 3,333,333,330 fall, three cycles: $-1$ ($L=2$), $-5$ ($t=2,k=3,L=5$), $-17$ ($t=7,k=11,L=18$).

Case 2 (PROVED condition, exact scan with 80-digit check):
positive cycles with all elements $>B$ need $0<k-t\log_2 3<t\log_2(1+\tfrac{1}{3B})$; negative cycles with all $|n_i|>B$ need
$0<t\log_2 3-k<-t\log_2(1-\tfrac{1}{3B})$ (from $(3-1/B)^t<2^k<3^t$).

| side | first candidate $(t,k)$ | first candidate layer | next ones |
|---|---|---|---|
| positive | $(190{,}537,\ 301{,}994)$ | 492,531 | 697,609; 902,687; 985,062 |
| negative | $(111{,}202,\ 176{,}251)$ | 287,453 | 574,906; 779,984; 862,359 |

$190{,}537$ and $111{,}202$ are convergent denominators of $\log_2 3$ ($301994/190537$ from above, $176251/111202$ from below).

**THEOREM (from our computation).** For $3n+1$ the fertile layers are exactly $\{3\}$ for all $L<492{,}531$ on the positive side, and exactly
$\{2,5,18\}$ for all $L<287{,}453$ on the negative side.

**With literature (separate):** Barina's verification that every positive $n<2^{71}$ reaches 1 is a case-1 check with $B=2^{71}$
(positive side only). Our rigorous bound (one-sided best approximations of $\log_2 3$) then gives: no new positive cycle with
$t<71{,}707{,}661{,}575$, i.e. layer $\gtrsim1.85\cdot10^{11}$. No comparable published bound is used here for the negative side.

**OPEN:** as before, cycles whose elements are all huge, on the candidate layers.
