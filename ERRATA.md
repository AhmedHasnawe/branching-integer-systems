# Errata and revisions

**Author:** Ahmed Abdalmuhsin Abdalsahib
Al-Furat Al-Awsat Technical University, Samawah Technical Institute
ins.ahmd@atu.edu.iq

## Revision of 1 January 2027

An external review of the library (a file-by-file check of 48 files, with independent recomputation) found the errors below. Each one was checked again before it was corrected. The corrected papers carry a "Version 2" note under the title. Earlier versions stay in the git history.

The review's overall verdict is kept here as well: the algebraic relations and the cycle criterion $\beta(Q)\mid b$ are correct and the computations can be reproduced, but **no paper proves that any system has a last fertile layer**, and none proves that only repetitions (ruminations) can close after some layer. That question remains open.

### Proofs and statements

1. **Grade one of $5n+1$** (`papers/method_5n1`, Theorem "Grade one"). Version 1 said that every convergent $p/q$ of $\log_2 5$ with $q\le10^{30}$ satisfies $\|q\log_2 5\|>2^{-25}$. That is false. For $q=15392313$, $p=35739844$:

   $$|q\log_2 5-p|\approx1.8997\cdot10^{-8}<2^{-25}\approx2.9802\cdot10^{-8},$$

   and 48 of the 63 convergents lie below $2^{-25}$. The proof also applied Legendre's theorem to $r$ without first reducing $k/r$. Corrected proof: write $k/r=p/q$ in lowest terms, $r=gq$; Legendre's theorem makes $p/q$ a convergent, and

   $$|r\log_2 5-k|=g\,|q\log_2 5-p|\ \ge\ |q\log_2 5-p|\ \ge\ 2.38\cdot10^{-31}\ >\ 2^{-102}$$

   for all 63 convergents with $q\le10^{30}$ (400-digit interval arithmetic). **The theorem is unchanged:** the grade-one cycles for $r\le10^{30}$ are $-1$, $1$ and $13$. Certificate: [`analyses/grade1_certificate/grade1_certificate.py`](analyses/grade1_certificate/grade1_certificate.py).
2. **Grade one of $13n+1$** (`papers/prediction_13n1`). The numerical bound ($5.37\cdot10^{-31}$) was correct, but the reduction of $k/r$ before Legendre's theorem was missing, and only convergents with $q>3000$ were listed. Both fixed; the result (no grade-one cycle for $r\le10^{30}$) is unchanged.
3. **Range and gap tests** (`papers/mersenne_systems_sawknot`, Corollary "One condition"). Version 1 called the range test and the gap test equivalent to $\mu_Q\mid b$. They are only necessary. Example: $a=5$, $b=1$, $Q=(2,3)$ gives $D=7$, $S=9$; the window $[7,21]$ contains multiples of $7$, but $7\nmid9$. Also, Theorem "The official upper channel is empty" now states the trivial layer $L=3$ for $a=3$ as an exception.
4. **Inheritance for prime $b$** (`papers/system_7n61`, Proposition in Section 1). A prime $b$ inherits $b$ times **every** cycle of $7n+1$. Only $n=b$ is known, and only up to $L=10{,}000$; version 1 stated this without the depth limit.
5. **First negative fertile layer** (`papers/mersenne_pure_systems`, end of Section 9). Version 1 said it always comes from a fixed point with $(2^r-1-2^k)\mid b$. False: $7n+11$ has no negative fixed point but has the cycle

   $$-3\xrightarrow{q=1}-5\xrightarrow{q=3}-3,\qquad (t,k,L)=(2,4,6),\quad D=-33,\quad S=9 .$$

   The statement is withdrawn. In the same paper the counts are corrected: **502** pure systems (not 512) and **96** positive native cycles (not 104; of these 54 on the ray, 15 fixed points, 27 off the ray).
6. **Native-cycle count factor** (`papers/birth_lattice_random_systems`). On a lattice pair the chance of a native support is $\varphi(b)/|D|$, not $b/|D|$. This correction had already been made in `papers/system_7n45` (Section 9) but was not carried back. A remark now gives both forms, recomputed from the stored tables; 700 draws contain 660 distinct systems.
7. **Grade and orientation** (`papers/escaping_word_3n1`, Theorem "Channels and grades"). Grade belongs to the cyclic word. An interior oriented word can be a rotation of a grade-one edge word, e.g. $(1,5,1)$ in $5n+1$ ($S=99$, $D=3$, $n=33$).
8. **Lattice density and the point $-9$** (`papers/system_7n45`). The lattice of $7n+45$ keeps $6$ of the $144$ residue pairs modulo $12$, that is $1/24$ (version 1 said one sixth). The block law now excludes $x=-9$, where $v_2(x+9)$ is infinite.
9. **The "no bit at position $k$" premise** (`papers/three_channel_framework`, item (A) and its uses). False because of carries: $Q=(3,2,1)$ in $3n+1$ has $k=6$ and $C=65=2^6+1$. Arguments that used it are withdrawn. The author's original Word manuscript is not changed.
10. **Edge cases of the injection relations** (`papers/injection_general_h`). The all-zero word ($K=0$) is stated separately, and the resonance $A=-1$, $K=0$, $t$ even lies in the coprime branch.
11. **Domain** (`papers/no_mm_selection_conditions`). The cycle and production statements assume $a\ne0$, $b\ne0$, states not divisible by $h$, and no step with output $0$.
12. **Layer window** (`analyses/sterile_survey/saw_knot_structural_cutoff.md`). $k=\lceil t\log_2 a\rceil$ is forced only while the window width $t\log_2(1+b/(aB))$ is at most $1$; for larger $t$ the Diophantine condition excludes nothing, so it does not close all depths.
13. **Idea inventory, item 286** (`outline/idea_inventory.md`). The upper end of the layer envelope is $\lceil L/(1+\log_2a)\rceil-1$ (ceiling, as in the source paper). The floor could drop a valid pair, e.g. $a=3$, $b=1$, $L=3$. The status column of the inventory records the status each source claims; it is not an independent certificate.

### Programs

14. **`analyses/effective_nuclei_scanner/scanner_check.py`** labelled a cycle native whenever $b\mid D$. That is necessary, not sufficient; the correct test is $\gcd(n,b)=1$ (equivalently $\beta=b$). Example: in $5n+3$ the cycles $39,99,249$ and $51,129,81$ are $3$ times cycles of $5n+1$. Fixed, and the floating-point bound on the seed is replaced by the exact test $2^k u^t\le(au+g)^t$. The main engine `hyb.c` uses the correct native test.
15. **Precision of `hyb.c`.** Every cycle it prints is checked with exact integers, but several pruning bounds are computed in `long double` without directed rounding. So "no other cycle with $L\le L_{\max}$" is a computation with this caveat, not a certified exclusion for every input. A certified version needs interval bounds; this has **not** been done yet. See [`analyses/hybrid_explorer/README.md`](analyses/hybrid_explorer/README.md), Section 6, and `papers/algorithms_comparison`.
16. **`neck.c`** skips pairs beyond 128 bits and prints `skip`; a census with a `skip` line is not complete.

### Acknowledgement

I thank the external reviewer for a careful, independent check of the library.
