# NO-MM Pure Mersenne Nuclei Scanner (HybridNucleiScanner.exe, version 3.3, 2027-01-02)

Windows 10/11, English window. It has the layout and options of the **NO-MM Effective Nuclei Scanner**
(`NO_MM_Nuclei_Scanner_EN.exe`, see ../effective_nuclei_scanner/original_program): title bar, sections
1 Define the system, 2 Layer range, 3 Run, 4 Export results, and the tabs Effective nuclei, Detailed report, Layer statistics.
Inside it joins two earlier programs:

- **Search: the hybrid tree `hyb.c`** (../hybrid_explorer). Every cycle with $L_{\min}\le L\le L_{\max}$,
  positive, negative or both, all or native only. It is the fastest search in this library.
- **Report: the effective nuclei scanner's per-word report**, computed with exact big integers, and each cycle as its
  chain of odd elements from the smallest $\lvert n\rvert$, e.g. $3\to13\to3$ or $-1\to-1$ in $7n+5$.

## Only pure Mersenne systems can be entered
- The user types the exponent $r$ ($2\le r\le 63$); the window computes and shows $a=2^{r}-1$ (SPM$_r$ for $r\ge3$, Collatz family PM$_2$ for $r=2$). Any other $r$ is refused in red.
- $h=2$ is fixed.
- $b$ is chosen from a list that holds only odd $b$ with $\gcd(a,b)=1$ (the first $N$ of them; "Number of b options").
  These are the purity conditions of the library for $h=2$: No-MM needs $a,b$ odd, and no common factor of $a$ and $b$.
- "Start scan" checks the system again and refuses anything else with a message; the command line refuses it too
  (exit code 5, reason written to the output file).

| Control | What it does |
|:--|:--|
| Refresh b options / Show | rebuild the list of legal $b$ for the chosen $a$ |
| Cycles | positive, negative or both signs; all or native only |
| Lmin, Lmax | layer range; every cycle in it is found (Lmax at most 20,000) |
| Calculate recommended depth | runs the hybrid at $L=100,200,400,\dots$ and proposes the largest $L$ whose search (both signs) ended within 3 s |
| Start / Stop scan | run, or end the search at once |
| Progress bar | real progress: the share of the search space (odd residue classes of the hybrid tree) already finished, with the time left; at the end "100 %, all layers Lmin..Lmax complete" |
| Copy report, Clear results, Save CSV, Save JSON | as in the nuclei scanner; CSV has every report field and the odd elements |
| Effective nuclei tab | #, nucleus (smallest element, with sign), $L$, $(t,k)$, $Q$, cycle (odd elements), channel of $C$, native or inherited, $\beta$, status, C-defect; double-click a row for its full report |
| Detailed report tab | the report of every cycle |
| Layer statistics tab | for each layer with a cycle (and $L_{\min}$, $L_{\max}$): pairs $(t,k)$ with $D>0$, pairs with $D<0$ and $k\ge t$, positive and negative cycles, native |

Command line: `HybridNucleiScanner.exe --cli a b sign(0 both,1,-1) Lmin Lmax native(0/1) out.csv`.
Test switches: `--auto` (runs $7n+5$, both signs), `--autorec` (recommended depth), `--autotab` (opens Layer statistics).
Versions 1 and 2 (any odd $a$, $b$ range, Arabic window) are in the git history of this folder.

## The report for one word (formulas of the nuclei scanner, $h=2$, $a,b$ odd)
Word $Q=(q_1,\dots,q_t)$ read from the smallest element $m$, $k=q_1+\dots+q_t$, $L=t+k$, $S_j=q_1+\dots+q_j$:

$$D=2^{k}-a^{t},\qquad \bar C(Q)=\sum_{j=0}^{t-1}a^{t-1-j}\,2^{S_j},\qquad C=b\,\bar C,\qquad m\,D=C.$$

| Item | Definition |
|:--|:--|
| Channel of $C$ | lower if $C=b$; upper if $C$ is the largest $C$ of layer $L$ (word $(k-t+1,1,\dots,1)$); otherwise middle |
| Denominator family | $N=\dfrac{\lvert D\rvert}{\gcd(\lvert D\rvert,b)}$ must divide $\bar C$ |
| General-condition family $G_Q$ | $2^{q_t}m\equiv b \pmod a$, written as one odd residue $g_Q \bmod 2a$ |
| Local-consistency family $L_Q$ | $m\equiv\rho_Q=a^{-t}\,(2^{k}-C) \pmod{2^{k+1}}$ |
| Legal nucleus family $B_Q$ | $G_Q\cap L_Q=\{m_Q+j\,a\,2^{k+1}\}$, $1\le m_Q\le a\,2^{k+1}$ |
| C-defect | $E_Q=\dfrac{C-D\,m_Q}{a\,2^{k+1}}$; first legal nucleus if $E_Q=0$, higher phase if $D\mid E_Q$, wrong phase otherwise |
| Cycle lock | $m^{*}=C/D=m_Q+u\,a\,2^{k+1}$ with $u\ge0$, then the word is executed on $m^{*}$ |
| Rotations | the values $C(R)/D$ of all rotations $R$ (the cycle's elements), effective seed = the smallest |
| Status | primitive birth, power of a shorter word, $D\le0$, denominator failure, and so on |

Families $G_Q$, $L_Q$, $B_Q$ and $E_Q$ are defined for $D>0$ (positive cycles). For negative cycles the window gives
$D$, $\bar C$, $C$, $N$, the channel and the status "$D\le0$". From the hybrid side each row also has
min and max $\lvert n\rvert$, the support $\beta=b/\gcd(b,\text{all elements})$ and native or inherited.

**Cycle elements.** Each row shows the cycle as its chain of odd elements from the smallest $\lvert n\rvert$ back to the start,
e.g. $1\to1$ in $3n+1$, or $87\to231\to591\to\dots\to87$ in $5n+27$ (negative cycles with their signs, e.g. $-5\to-7\to-5$).
The table shows the first 12 elements; clicking a row shows all of them, then the report. The CSV has the whole chain.

Purity first: $a$ and $b$ must be odd; a common factor $g$ of $a$ and $b$ is removed and the rows of such a $b$ are
$g$ times the cycles of $an+b/g$ (the report is for the reduced system). Save: table as CSV (every report field),
and the full text report of all cycles as TXT.

Command line: `HybridNucleiScanner.exe --cli a b_lo b_hi sign(0 both,1,-1) Lmax native(0/1) out.csv`.
Build: `source/build.sh` (MinGW-w64 and Boost headers). Linux test driver of the same report core:
`./hyb a b b sign L | ./nrep` (`source/nrep_cli.cpp`).

## Version 3.3 (same day): any r up to 63
- The person asked why $r$ was limited to a list. Now $r$ is typed freely, from 2 to 63.
- Why 63: $a=2^r-1$ must fit a signed 64-bit integer ($a<2^{63}$); the engine works with residues mod $2^{64}$ and products $a\,x<2^{128}$. Larger $r$ would need a new engine with 128-bit $a$.
- Limits removed on the way: `long` is 32 bits on Windows, so $a$ and $b$ were cut at $2^{31}$; all are now 64-bit. For $a=2^r-1$ the engine computes $t\log_2 a=rt+t\log_2(1-2^{-r})$ with the small part in full relative precision (the plain $\log_2 a$ in long double cannot tell $k=rt$ from $rt+1$ once $r\gtrsim55$), and $2^{k/t}-a=2^r(2^{(k-rt)/t}-1)+1$, which is exactly 1 for $k=rt$. The walk switches to big numbers early enough that $a\,x+b<2^{128}$ for every $a$.
- Checks (COMPUTED): an independent exact search (`tests/brute_mersenne.py`: walks every odd $x_0\le b\,Z_{\max}$ with Python integers) against the engine for $r=3,5,13,20$ ($b\le11$, $L\le300$) and $r=13,20,31,40,50,55,61,62,63$ (40 legal $b$ each, both signs, $L\le2000$): about 760 runs, no mismatch. Old cycles unchanged on the usual 6 systems; $2^{61}-1$ and $2^{63}-1$ at Lmax $=20000$ finish at once (exe under Wine).

## Version 3.2 (same day): cycles lost at large Lmax
- Found by the person: $8191n+29$ showed its fixed point $29$ ($L=14$) at small Lmax, but nothing at Lmax $=20000$, while the window said "100 %, complete".
- Cause: `hyb.c` follows a long walk in a big-number buffer of fixed size (160 limbs, 10,240 bits). For $a=8191$ each letter can add 13 bits, so walks with more than about 800 letters passed the buffer. The engine then stopped with code 3, and version 3.1 showed the stopped search as a complete one with no cycles.
- Fix 1: the buffer (and the word arrays, fixed at 4,096 letters before) is now sized from $a$ and Lmax. A walk has $i+d\le L_{\max}$ and each letter adds at most $\log_2 a+1$ bits, so $128+(\log_2 a+1)L_{\max}$ bits always suffice (PROVED bound, no overflow possible).
- Fix 2: any failure of the search is shown as FAILED with the reason and no result (a partial list could miss cycles); the command line returns code 6. Tested by building the window with the old engine: it now says FAILED for $8191n+29$, Lmax $=20000$.
- Checks (COMPUTED, `tests/large_L_checks_v3_2.txt`): $a=2^r-1$, $r=2..13$, first 5 legal $b$, both signs, Lmax up to 20,000 (4,000 for $a\le15$, 12,000 for $a=31,63$): 116 runs, never an overflow, and the cycles with $L\le1500$ equal those of the old engine; 4 more runs took over 200 s and were stopped. For $a=127$ and $255$ at Lmax $=20000$ the old engine overflowed in all 12 runs compared; the new one gives the same cycles without overflow.
- Now $8191n+29$ at Lmax $=20000$: the fixed point $29$ is found (exe under Wine, CLI).

## Version 3.1 (same day)
- The window opens at 1100 × 700 (it was 1400 × 900) and can be maximized.
- The moving bar was replaced by a real progress bar. `hyb.c` now counts the finished share of the residue classes: a class mod $2^{E}$ weighs $2^{-(E-1)}$, and the finished shares add up to exactly 1 at the end (checked on 7 systems). On $7n+61$ and $7n+5$ the share grows almost linearly with time, so the time-left estimate is usable.
- Cycles unchanged: the same 6 systems give the same rows. Version 3 is in the git history of this folder.

## Version 3 checks (COMPUTED, exe under Wine against the Linux build)
- $3n+1$ ($L\le1000$, positive native; both signs), $7n+61$, $31n+5$, $127n+7$ (positive), $7n+5$ with $L_{\min}=10$: same rows.
- Refused: $7n+21$ ($\gcd=7$), $9n+5$ ($a$ not $2^r-1$), $7n+6$ ($b$ even).
- Recommended depth for $7n+5$: $L_{\max}=6400$.

## Fix of 2027-01-02 (version 2)
Version 1 read the hybrid child's output through a pipe on its standard output. On real Windows a window program started
without a console can have no valid standard output, so the child wrote nothing and the window reported 0 cycles
(seen for $3n+1$, positive, native only, $L\le1000$). Under Wine the pipe worked, so the tests did not catch it.
Now the child writes to a temporary file named on its command line (`hybout.h` sends `hyb.c`'s output there) and ends
it with an `END` mark; a missing mark is reported as an error instead of an empty list. The child was also tested with
its standard output closed. The box for analysing a word by hand was removed.

## Checks (COMPUTED)
- **Report = the original scanner's report.** `tests/vrep.py` runs the original scanner's certifier (its own bytecode,
  CPython 3.14) on every positive cycle found by the hybrid in 74 systems (14 named ones at $L\le300$ or $200$,
  60 random pure systems $a<64$, $b<400$, $L\le60$): 108 cycles, every field equal
  ($D,N,\bar C,C$, channel, $C \bmod a$, $C \bmod 2a$, family residue, $g_Q,\rho_Q,m_Q$, step, $E_Q$, its status, $m^{*}$, $u$, lock,
  rotations, effective seed, necklace, status).
- `tests/vword.py`: 6,000 random words (cycles and non-cycles, two seeds), same fields: 0 differences.
- **Cycles = the hybrid's and the scanner's.** Same cycle sets as the original scanner on 17 runs (see
  ../effective_nuclei_scanner/original_program/speed_report.md). Windows exe under Wine, `--cli`:
  $5n+27$ and $7n+45$ at $L\le300$ and $a=3$, $b=1..99$ at $L\le200$ give exactly the rows of the Linux build.
- Version 2, exe under Wine against the Linux build (cycle rows equal): $3n+1$ at $L\le1000$ (positive native, positive all,
  negative, both signs), $5n+27$ (all, native), $7n+45$ negative, $a=3$ with $b=1..99$ (all; positive native), $a=7$ with $b=1..61$.
- GUI run under Wine only (screenshot.png). Not tested on real Windows; unsigned, so SmartScreen may ask to confirm.

## Speed (Linux, one core; positive cycles, search + report)
| system | L | original nuclei scanner | hybrid search | hybrid + report |
|:--|:--|:--|:--|:--|
| 5n+27 | 300 | 1.04 s | 0.011 s | 0.017 s |
| 7n+45 | 300 | 0.76 s | 0.009 s | 0.015 s |
| 3n+1 | 1000 | 39.2 s | 0.006 s | 0.011 s |
| 5n+27 | 1000 | 60.1 s | 0.084 s | 0.090 s |
| 7n+61 | 1000 | 30.1 s | 0.40 s | 0.40 s |
| 3n+1 | 2000 | 598 s | 0.005 s | 0.010 s |
| 5n+27 | 2000 | not run (over 10 min expected) | 1.58 s | 1.58 s |
The report costs about 5 ms per system at these depths; the search time is the hybrid's.
