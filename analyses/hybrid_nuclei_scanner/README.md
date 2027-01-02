# Hybrid nuclei scanner (الماسح الهجين للأنوية), 2027-01-02

`HybridNucleiScanner.exe` (Windows 10/11, Arabic window). It joins two earlier programs:

- **Search: the hybrid tree `hyb.c`** (../hybrid_explorer). Finds every cycle with $L\le L_{\max}$, both signs,
  native and inherited, one system or many $b$ in one tree. It is the fastest search in this library.
- **Report: the effective nuclei scanner** (`NO_MM_Nuclei_Scanner_EN.exe`, see ../effective_nuclei_scanner/original_program).
  For every cycle the window shows the scanner's full per-word report, computed with exact big integers.

The nuclei scanner's own search (one walk per pair $(t,k)$, in Python) is not used: it finds the same cycles, much more slowly.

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
