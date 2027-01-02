# ماسح دورات أنظمة ميرسين النقية — MersenneScanner.exe (2026-12-31)

Windows 10/11 program, Arabic window, for the pure Mersenne systems $a=2^{r}-1$ ($r=2..13$), $h=2$, $b$ odd.
Theory: analyses/mersenne_pure/mersenne_all_tools.md.

## Methods
1. **Peak (maximum) tracer** — complete at every layer for cycles with maximum $\le B$.
   PROVED: positive side $T(n)<n\Rightarrow n\equiv b \pmod{2^{r}}$; negative side ($x=|n|$, map $(ax-b)/2^{q}$)
   $T(x)<x\Rightarrow x\equiv -b \pmod{2^{r}}$ or $x<b/(2^{r-1}-1)$. So only those candidates can be a cycle maximum.
   From each candidate $M$ the walk is kept while values stay $\le M$, so it always ends.
2. **Hybrid tree** (`hyb.c`, unchanged) — complete for $L\le L_{\max}$; run as a child process of the same exe.
   The window shows which method found each cycle, and warns if they disagree where both are complete.

Purity first: $b$ must be odd; a common factor $g=\gcd(a,b)$ is removed, and the cycles shown are $g\times$ those of $an+b/g$.
Each cycle: min, max, $L,t,k$, $\beta=b/\gcd(b,\text{all elements})$, native/inherited, word from the minimum.
Clicking a cycle shows its elements in binary with the letter $q$ and a `*` on elements in the falling class.
For one positive system the window also gives the first $t$ allowed for a cycle with all elements $>B$ (Eliahou condition).
Save to CSV.

Command line: `MersenneScanner.exe --cli a b_lo b_hi sign(0 both, 1, -1) B Lmax(0 = no hybrid) out.csv`.

## Checks (COMPUTED, Windows exe under Wine, command line)
- a = 7, 15, 31, 63, 127, b = 1..255, both signs, B = 10^7, hybrid L = 300: pure systems give exactly today's census
  (257/247, 90/31, 161/28, 81/7, 143/7 cycles; 124, 29, 19, 14, 14 native); peak and hybrid agree on every cycle.
- Linux build of the same core: positive and negative sides match the census cycle by cycle (a = 3..127).
- 7n+61, B = 10^9, L = 1000: the two cycles (61; native L = 50 with min 41, max 39,973).
- Non-pure: 7n+21 = 7 × (7n+3).
- GUI run under Wine (screenshot.png). Not tested on real Windows; unsigned, so SmartScreen may ask to confirm.

Speed: the peak tracer reads about $B/2^{r}$ starts per system; a = 7, b <= 255, B = 10^7 takes about a minute.
Build: source/build.sh (MinGW-w64).

## Fix of 2027-01-02 (version 2)
The hybrid child used to send its output through a pipe on its standard output. On real Windows a window program can have
no valid standard output, so the hybrid part could return nothing (the same bug was seen in the hybrid nuclei scanner:
$3n+1$ gave 0 cycles; under Wine the pipe worked, so the tests did not catch it). The child now writes to a temporary file
(`source/hybout.h`) ending with an `END` mark; a missing mark is reported as an error. Check under Wine: $a=7,15,31$,
$b=1..255$, both signs, $B=10^6$, $L\le300$: the same rows as version 1. The peak tracer was never affected (it runs
inside the window program).
