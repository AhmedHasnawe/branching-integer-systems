# SPM articles redone in the layer view (integers injected)

Ahmed Abdalmuhsin Abdalsahib
Al-Furat Al-Awsat Technical University, Samawah Technical Institute
ins.ahmd@atu.edu.iq

2 January 2027. Applies to articles 32 (Collatz_SPM, parallel report) and 33 (spm_synthesis, now version 3, Section 10).

## Coordinates

Fix the layer $L=t+k$ with $t,k$ integers:

$$D_L(t)=2^{L-t}-a^{t},\qquad X_L(t)=\frac{2^{L}}{(2a)^{t}},\qquad \mu_a=\log_2(2a),\qquad \delta_L(t)=L-t\mu_a=e+t\lambda .$$

The top pair $t^*(L)$ is the largest $t$ with $D_L(t)>0$, and

$$\frac{\delta_L(t^*)}{\mu_a}=\Big\{\frac{L}{\mu_a}\Big\}.$$

## New laws (proved)

1. Adjacent denominators:

$$D_L(t)=2D_L(t+1)+(2a-1)a^{t},\qquad \gcd(D_L(t),D_L(t+1))=\gcd(2a-1,D_L(t)).$$

   For a prime $p\nmid 2a$ with $a\equiv 2^{s}\pmod p$:

$$p\mid D_L(t)\iff L\equiv (s+1)t \pmod{\operatorname{ord}_p 2}.$$

   Primes of $2a-1$ divide all denominators of a layer or none: $5$ for $3n+1$ when $4\mid L$; $1021$ for $511n+b$ when $340\mid L$; $16381$ for $8191n+b$ when $16380\mid L$.
   Check (computational): 28,706 neighbour pairs, 1,095,194 (pair, prime) cases, 0 failures.

2. Top-pair law: while $R_{t^*}<2a$, at most one pair of a layer passes the ordered test, the top pair, and it passes exactly when

$$\Big\{\frac{L}{\mu_a}\Big\}\le\frac{G(t^*)}{\mu_a}.$$

   Corollary: for every SPM infinitely many layers survive the ordered test (Kronecker), so the ordered test alone never closes all layers.

## Recomputed (computational, exact integers)

| system | layers | surviving | layers with 2+ passing pairs | survivor not top | criterion mismatches |
|---|---|---|---|---|---|
| 511n+165 | 11..40,000 | 141 | 0 | 0 | 0 |
| 8191n+129 | 15..80,000 | 3 | 0 | 0 | 0 |
| 3n+1 | 4..20,000 | 9,701 | 0 | 0 | 0 |

- 511n+165: per deficit d=1..10 the survivors are 11,11,12,12,13,13,14,13,14,14 layers, the same pairs as the per-deficit certificate; all were closed by the trace. First open layer 38,989 (t=3900, d=11).
- 8191n+129: survivors only at L=79,491, 79,505, 79,519 (d=1), not traced, open.
- 3n+1: first surviving layer L=13, pair (5,8); share 0.544 near L=20,000 against the predicted 0.547.

No number of articles 32 or 33 changes. The numerator-along-a-layer question becomes a top-pair question for SPM; neighbouring numerators matter only for 3n+1 beyond t=11,461,397.

Files: `surviving_layers_*.csv`, `layer_view_checks.py` (code of the checks).
