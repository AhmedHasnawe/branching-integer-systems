# Necklace cycle explorer (rotation compression)

Date: 2026-12-25. Files in this folder: `neck.c` (C enumerator), `post.py` (exact check and labels),
`explore.sh` (runs layers in parallel), `results/`.
Labels: PROVED, COMPUTED (complete in the stated range), OPEN.

## 1. What we already had
- `cutoff_layer/cyc.c` is a **minimum-bound search**: it walks from each candidate minimum x and stops when the
  orbit drops below x. Each cycle is met only at its minimum, so it already never sees a rotation twice.
  It works on numbers, not on words, and is the fastest tool for one system (3n+5 to L=44 in 0.003 s;
  it reached L=3000 for 5n+27). It finds only cycles with gcd(x,b)=1 (Native) and gives no word census.
- The word censuses of earlier work (beta census L<=36, random systems L<=30) were run without saved code.
- So there was no saved tool that enumerates **words** once per cycle. This folder adds it.

## 2. Method
- PROVED (rotation law, cutoff report section 8.1): 2^{q_0} C(rot Q) = a C(Q) + D, so all t rotations of a word
  give the same cycle; a cycle is a primitive necklace of positive letters q_0..q_{t-1} with sum k.
  Powers Q^m (ruminations) are the same cycle, so only primitive (Lyndon) necklaces are needed.
- `neck.c` generates exactly the Lyndon words of t letters with sum k (FKM recursion with the sum fixed),
  carrying C mod m by Horner (C <- aC + 2^{d_j}): one multiply-add per tree node.
  - `sys a b`: word closes in an+b iff m = |D|/gcd(|D|,b) divides C; n = bC/D.
  - `census a Bmax`: support beta = |D|/gcd(|D|,C) of every Lyndon word; a word is a cycle of an+b for **every**
    b that beta divides (Native for b = beta, Inherited for multiples). One pass serves all b <= Bmax at once.
  - `brute`: all words, for comparison.
- `post.py` (exact big integers): checks the orbit closes, gives the minimum (smallest |n|), the word read from the
  minimum and its C, beta, Native / Inherited (scale b/beta), and the bundle's signed-support Atomic / Composite
  label (some rotation splits into >= 2 contiguous blocks with |beta_U| < |beta_Q|).
- Limits: u128 arithmetic, k <= 120 (census: t log2 a + k <= ~125). Cost grows like 1.618^L / (0.276 L).

## 3. Counting (PROVED formulas, COMPUTED check)
Per (t,k): words W = C(k-1,t-1); primitive necklaces P = (1/t) sum_{d | gcd(t,k)} mu(d) C(k/d-1, t/d-1).
The generator's Lyndon count equals P exactly at L = 10, 20, 30, 40 (11; 750; 61,967; 5,720,274).
Per layer W/P = 3.09, 5.57, 8.30, 11.06, 12.16, 13.82 at L = 10, 20, 30, 40, 44, 50, i.e. about 0.276 L.

## 4. Verification (COMPUTED)
| system, range | necklace explorer | known |
|---|---|---|
| 3n+1, L<=48 | +1 (L3); -1, -5, -17 | same; min-search same |
| 3n+5, L<=44 | Native 1, 19, 23, 187, 347; Inherited 5 (from 3n+1); negatives -5, -25, -85 all inherited | same; brute force over all words gives the identical table |
| 5n+27, L<=44 | Native 1; Inherited 9, 27, 351, 459, 387, 477, 549, 3, 267 (L<=30) | report lists these 10 + the L=90 one (beyond range) |
| 5n+1, L<=44 | 1, 13, 17; negative -1 | same |
| 3n+23, L<=44 | Native 5, 7 (L7); 8 negative Native at L=31 | min-search gives the same 10 |
| 100 random systems (seed 20261224), L<=30, both signs | census mode, all b at once | 470 of 470 cycles identical (min, t, k, Native flag); nat30 and tot30 match in all 100 systems |
Labels agree with the earlier notes: 3n+5 cycle 23 (word 1 2 2) Composite, 19 and the two L=44 cycles Atomic.
Tables: `results/*.csv`.

Correction (2026-12-25): column C was wrong in some rows of `results/3n+23_L44.csv` and `results/5n+27_L44.csv`
(it was not the C of the word read from the minimum, so n_min = b C / D failed). Both tables were regenerated with the
current `neck.c` and `post.py`; only column C changed. The 3n+1, 3n+5 and 5n+1 tables were already right.

## 5. Speed (COMPUTED, one core = one C process)
| test | all words | necklaces | speed-up |
|---|---|---|---|
| 3n+5, L 2..44 (CPU s) | 20.8 | 3.23 | 6.4x |
| 3n+1, layer L=48 alone (s) | 56.7 | 8.4 | 6.8x |
The ideal speed-up is W/P (12.2 at L=44). The FKM tree has about 4.4 nodes per Lyndon word against 2.6 per word
for plain enumeration, which takes about half of it.
- Against the minimum-bound search for one system: the min-search is much faster (0.003 s vs 3.2 s for 3n+5 to
  L=44) and reaches L in the thousands. Keep it for deep single-system searches.
- Where the necklace explorer wins: a census over many b. All b <= 999 for a=3, both signs, L<=44, took 12.4 s on
  one core (97,139,034 Lyndon words; 927 words with beta <= 999; table `results/census_a3_*`). For the 100 random
  systems, census mode took 0.16 s against 0.3 s for the min-search, and gives Inherited cycles and the full word
  list too.

## 6. Skipped pairs (added 2027-01-01, after an external review)
`neck.c` uses 128-bit integers. A pair $(t,k)$ whose numbers would exceed that is skipped with a `skip (t,k)` line
on stderr. A census is complete only if no `skip` line was printed (the reruns of the stored small scans made by the
review were inside the safe range); a request that prints `skip` must not be called complete.

## 7. OPEN
- Depth: the census is exponential in L (about 1.618^L); L ~ 50 is the practical end on 4 cores. Deeper work must
  stay with the minimum-bound search, or prune by the minimum bound inside the necklace tree (not done).
- A sharper generator (Sawada's fixed-density necklace algorithm, constant time per necklace) could get closer to
  the 12x ideal.

## Usage
    gcc -O2 -o neck neck.c -lm
    bash explore.sh sys 3 5 44 0 4 > out.csv          # a b Lmax sign(0=both) jobs ; NECK_BIN=./neck
    ./neck census 3 2 44 999 > census.txt
    python3 post.py --census 3 5,23,431 < census.txt > cycles.csv
