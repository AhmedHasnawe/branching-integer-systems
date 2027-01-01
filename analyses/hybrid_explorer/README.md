# Hybrid cycle explorer (minimum bound + word tree)

Date: 2026-12-25. Files: `hyb.c` (C program), `post.py` (exact check and labels; copy of the necklace one plus `--noblock`),
`verify.sh` + `verify_*.py` (all checks of section 4), `results/`.
Labels: PROVED, COMPUTED (complete in the stated range), OPEN.

## 1. Idea
Read every cycle from its minimum m. Build the word letter by letter (word side). Each prefix fixes m to one 2-adic
residue class (number side). Cut a prefix as soon as it would drop below its start or break the minimum bound.
When the class holds at most one number below the bound, stop the tree and walk that number directly.

## 2. What is proved
Notation: s = +1 for positive cycles, s = -1 for negative ones (x = |n|, map (a x - b)/2^q). Prefix q_0..q_{i-1},
d = q_0+...+q_{i-1}, c_0 = 0, c_{j+1} = a c_j + 2^{d_j}. Then x_i = (a^i x_0 + s b c_i)/2^d.

**P1. Prefix and residue (PROVED).** The odd x_0 whose first i letters are exactly q_0..q_{i-1} form one residue class
mod 2^(d+1). Proof by induction: N = a^(i+1) x_0 + s b c_(i+1) is linear in x_0 with odd slope, and v2(N) = d + q
exactly is one class mod 2^(d+q+1) inside the class mod 2^(d+1). So the prefixes form a tree that splits the odd
numbers; a prefix with j divisions fixes x_0 mod 2^(j+1) (mod 2^j if the last letter is only "at least q").

**P2. One tree for every b (PROVED).** Put z = x/b (a 2-adic unit and a positive rational). Then
v2(a x + s b) = v2(a z + s), so the letters of x in an+b are the letters of z under the root map (a z + s)/2^v.
The drop bounds (P3) and the minimum bounds (P4) are also bounds on z with no b in them. So one tree serves all b
at once; only the final numbers x = z b differ. Restated: every cycle of an+b is a rational cycle of the root an+1
whose denominator divides b. This is the "children inherit from the father" picture in exact form. (The rational
cycles of 3x+1 are a known topic, Lagarias 1990; the use here is as a shared search tree.)

**P3. Drop bound (PROVED).** x_i >= x_0 is equivalent to
- s = +1: if 2^d > a^i then x_0 <= b c_i / (2^d - a^i) (else no condition);
- s = -1: a^i > 2^d is needed (else the prefix is cut) and then x_0 >= b c_i / (a^i - 2^d).

**P4. Minimum bound by length (PROVED, used before in cyc.c).** A cycle with t letters and k divisions has
m <= b/(2^(k/t) - a) (s = +1) or m <= b/(a - 2^(k/t)) (s = -1). For each t only the k with the largest bound
inside L <= Lmax is kept, giving Z_t. A node with i letters needs t >= i+1, so z_0 <= max over t > i of Z_t;
a walked start x_0 needs t <= Tmax(x_0/b) = largest t with Z_t >= x_0/b.

**P5. Where a return inside the prefix can happen (PROVED).** x_0 returns to itself at step j exactly when
b c_j = x_0 (2^(d_j) - a^j) (s = +1; mirrored for s = -1). That is the drop bound of step j met with equality.
If x_0 is the minimum, every earlier element is larger, so this bound is strictly the tightest so far.
Hence the program checks one step only: the step that set the tightest bound. A prefix that is a full cycle word
is emitted at its tree node (for every b that its support divides), and is not walked again.

**Completeness (PROVED for the program's rules).** The tree removes only starts that break P3 or P4 or lie outside
L <= Lmax, except starts that already closed inside the prefix, which P5 emits first. Bounds are computed from
exact 128-bit integers and widened by a relative margin of 10^-12 before any cut. Walks use exact integers of any
size (128-bit, then multi-limb). So every cycle with L <= Lmax is found once, at its minimum, with its word.

## 3. What the program does
    gcc -O2 -o hyb hyb.c -lm
    ./hyb a b_lo b_hi sign Lmax [native]       # all odd b in [b_lo, b_hi] coprime to a, in one tree
    ./hyb 5 27 27 1 3000 | python3 post.py     # one system: word, C, D, beta, Native/Inherited, Atomic/Composite
- Output lines `W a b sign t k q_0 .. q_(t-1)` (same format as neck.c), read from the minimum.
- `native` keeps only starts with gcd(x,b) = 1 (Native cycles, as cyc.c). Without it Inherited cycles come too.
- Switches for tests: `HYB_NOTREE=1` (plain minimum search), `HYB_NOTMAX=1` (no length bound in walks),
  `HYB_NORESUME=1` (walks restart from x_0 instead of from the tree node).
- Limit: b_hi * max Z_t < 2^60 (64-bit residues). Far away in practice: 3n+1 at L = 10000 needs about 2^13, and a = 3, b < 1000, L = 300 about 2^23.

## 4. Verification (COMPUTED; `verify.sh` reruns 1-3)
| test | result |
|---|---|
| 1. 100 random systems (seed 20261224), L <= 30, both signs, all cycles | 470 of 470 identical (min, t, k) |
| 2. 700 random systems (seeds 20261224, 20261225, 20261226), L <= 30 | Native and total counts equal in 700 of 700 (521 Native, 3,068 cycles) |
| 3. Cutoff study: a = 3, 5, 7; b <= 599; L <= 300/250/200; both signs | 1,988 of 1,988 Native cycles, same layers, 1,394 of 1,394 systems |
| 4. Necklace census a = 3, b <= 999, L <= 44 | same 927 Native cycles, same deepest layer for all 178 supports |
| 3n+1, L <= 10000 | 1; and -1, -5, -17. Nothing else |
| 3n+5, L <= 1000 | 1, 19, 23, 187, 347 Native; 5 Inherited; -5, -25, -85 Inherited. Nothing new between L = 300 and 1000 |
| 5n+1, L <= 3000 | 1, 13, 17; -1 |
| 5n+27, L <= 3000 | the 11 cycles of the earlier report: Native 1, the 10 Inherited ones, including the L = 90 cycle at 87 |
| 3n+23, L <= 300 | 5, 7, 41 (L = 69); the 8 negative Native at L = 31; Inherited 23, -23, -115, -391 |
An error found and fixed on the way: in an early version a start that had already closed inside the prefix could be
cut by the length rules; the 100-system test caught it (3n+217: -217 and -3689 missing). Rule P5 fixed it.
A second one: for negative cycles the largest-bound k can lie outside L <= Lmax while a smaller k fits
(11n+441: -105 at (7,23)); fixed.

## 5. Speed (COMPUTED, one core, same machine)
| task | cyc.c (minimum search) | neck.c (necklaces) | hybrid |
|---|---|---|---|
| Cutoff study, 1,394 systems, Native only | 88.4 s, and 3,414 starts passed 2^120 unresolved | not reachable (L <= ~50 only) | **18.5-18.9 s** all b in one tree; 33.1 s one system at a time; complete |
| a = 3, b <= 999, L <= 44, Native, both signs | | 15.4 s | **0.16 s** |
| a = 3, b <= 999, L <= 300, Native, both signs | | | 5.2 s, 1,565 cycles (`results/a3_b1-999_L300_native.csv`) |
| 3n+1, L <= 10000, each sign | 14.0 s / 13.7 s (mostly its loop over all (t,k) pairs) | | 0.010 s / 0.035 s |
| 5n+27, L <= 3000, Native | 9.6 s, but 2,001,952 starts passed 2^120 unresolved | | 13.0 s complete |
| 5n+27, L <= 3000, all 11 cycles | (Native only) | | 19.2 s |

Where the gain comes from (cutoff set, all b in one tree): no tree 40.7 s; no length bound in walks 25.0 s; full 18.9 s.
Running all b in one tree instead of one system at a time: 33.1 -> 18.9 s.

**Honest reading.**
- a = 3 (orbits fall): the tree is the win. For 3n+1 at L <= 10000 it keeps 28,281 of 501,816 starts (5.6%).
- a = 5, 7 (orbits rise, a > 4): almost no prefix goes above the line 2^d > a^i, so the drop bound rarely cuts.
  The tree then gives nothing (5n+27: 13.0 s with tree, 13.1 s without). The gain there comes from the length bound
  Tmax in the walk (23.8 -> 13.1 s) and from exact big integers (complete instead of unresolved).
- The estimate "about log2 M divisions instead of 3000" is right for the tree depth (about 25 for
  5n+27), but each surviving start must still be walked up to Tmax letters (hundreds of steps for a = 5).
  The walk, not the tree, is the cost for supercritical systems.
- Against the necklace census the hybrid is about 100x faster and has no depth wall; the necklace census still
  lists every word with small support, including words whose rational cycle has no integer start (useful for the
  word-shape studies, not for finding cycles).

## 6. Precision caveat (added 2027-01-01, after an external review)
Orbits, prefixes and the closing test use exact integers, so every printed cycle is a true cycle (and `post.py`
re-checks each one exactly). But several pruning bounds (the minimum window $z_0\le\max_t 1/(2^{k_t/t}-a)$, the drop
bounds and the window tables `ZT`, `SZ`, `TMZ`) are evaluated in `long double`, without directed rounding, and the
state buffer is fixed at 160 words of 64 bits (10,240 bits; overflow is reported). A rounding error in a bound could
in principle cut a branch that holds a cycle. So "no other cycle with $L\le L_{\max}$" is COMPUTED with this caveat:
it is supported by exact agreement with the necklace and minimum searches wherever both were run, but it is not a
certified exclusion for every input. A certified version needs outward-rounded (interval) bounds; this has not been
done.

## 7. OPEN
- Supercritical systems: a cut for prefixes below the line (rising orbits) would need a new bound; P3 and P4 give none.
- The per-t bound Z_t is computed in long double with a 10^-9 margin and a check that t log2 a is not within
  10^-9 of an integer; an exact integer version (as in the 5n+27 report) would remove that last floating step.
- Multi-b leaves loop over all b; a lattice enumeration of the pairs (x, b) with x = r b mod 2^e would cut that.
