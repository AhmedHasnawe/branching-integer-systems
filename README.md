# Branching Integer Systems: An Exploratory Library

Papers on branching integer systems, the maps that divide by $h$ when they can and apply $an+b$ when they cannot. The Collatz map $3n+1$ is the best-known member. The library studies when such a system has a cycle, which cycles a system shares with its relatives, and why new cycles seem to stop after some layer.

**Author:** Ahmed Abdalmuhsin Abdalsahib
Al-Furat Al-Awsat Technical University, Samawah Technical Institute
ins.ahmd@atu.edu.iq

These are working papers. They have not been peer reviewed, and **none of them claims a proof of the Collatz conjecture**. Corrections, counterexamples and references to earlier work are welcome.

## How this library was made

This library is the result of about a year and a half of conversations with AI assistants. The following ideas are my own: the three-channel framework, the layer picture, and the classification of systems by the relation between the divisor and the multiplier of $n$. I directed the conversations and chose the research directions. Most of the mathematical formulations and write-ups were produced by the AI. The results are published for readers to review, check and criticise.

Computations were also carried out with the assistance of AI systems. Most papers say so in an acknowledgement.

## The central criterion

For a word with $t$ multiplications and $k$ divisions in a system $an+b$ with $a,b$ odd and $h=2$, write the denominator as $D=2^k-a^t$ and the numerator as $b\bar C$, where $\bar C$ does not depend on $b$. The support of the word is

$$
\beta=\frac{|D|}{\gcd(|D|,\bar C)}
$$

The word closes an integer cycle of $an+b$ if and only if

$$
\beta\mid b
$$

The cycle is *native* when $\beta=b$ and *inherited* from a smaller system when $\beta<b$.

## Reading order

Read the papers from top to bottom. The number before the dot is the chapter and the number after it is the place inside the chapter, so each paper has its own number. The third column says what each paper adds to the ones before it. The papers were not written in this order, so a paper may cite one that comes later in the table.

| No. | Paper | What it adds | Files |
|:-:|:--|:--|:--|
| | **PART I: FOUNDATIONS** | | |
| | **Chapter 1: The three channels** | | |
| **1.1** | Analysis of Two-Branch Transformations on the Odd Integers Using a Three-Channel Framework | **Start here.** Derives the equations of each layer and splits their constants into a lower, a middle and an upper channel. | [PDF](papers/three_channel_framework.pdf) · [TeX](papers/three_channel_framework.tex) |
| | **Chapter 2: Which systems to study** | | |
| **2.1** | Which Systems Are No-MM? The Generating Relations for Every Divisor $h$ | 1.1 works for a triple $(a,b,h)$. This paper fixes which triples are worth studying. | [PDF](papers/no_mm_selection_conditions.pdf) · [TeX](papers/no_mm_selection_conditions.tex) |
| | **Chapter 3: Word and layer** | | |
| **3.1** | From Transformation Layers to Positive-Cycle Pair Space in Odd Accelerated Affine Systems | Takes the layers of 1.1 and keeps only the pairs $(t,k)$ that can hold a positive cycle. | [PDF](papers/Pair_Transfer_Framework_Odd_Affine_Systems.pdf) |
| | **Chapter 4: The cycle criterion** | | |
| **4.1** | The Tail-Family Law for Active Nuclei in Accelerated Affine Systems | Inside the pairs of 3.1, the last letter of the word restricts the starting number to a few residue families. | [PDF](papers/Tail_Family_Law_Article.pdf) |
| | **Chapter 5: The injection method** | | |
| **5.1** | Shared-Relations Injection for Every Divisor $h$ | Puts all the relations between $a,b,h$ and the cycle equation together, and gives the cycle criterion for every $h$ chosen in 2.1. | [PDF](papers/injection_general_h.pdf) · [TeX](papers/injection_general_h.tex) |
| | **PART II: THE FAMILY OF SYSTEMS** | | |
| | *Chapters 6 and 7 (the father and his children; the mixing law): planned* | | |
| | **Chapter 8: Sterile and fertile systems** | | |
| **8.1** | Totally Sterile Systems $an+b$: The Support Sieve of the Root | Applies the criterion of chapter 5 to all values of $b$ at once: which systems have a cycle at all? | [PDF](papers/sterile_systems_sieve.pdf) · [TeX](papers/sterile_systems_sieve.tex) |
| | **Chapter 9: The birth lattice** | | |
| **9.1** | The Birth Lattice of Native Cycles | 8.1 says which systems can have a cycle. This paper says in which pairs $(t,k)$ a native cycle can be born. | [PDF](papers/birth_lattice_random_systems.pdf) · [TeX](papers/birth_lattice_random_systems.tex) |
| | **PART III: INSIDE THE MIDDLE CHANNEL** | | |
| | *Chapters 10 to 12 (blocks and grades; the denominator and the shape of the word; numerator generation): planned* | | |
| | **PART IV: THE SAW KNOT** | | |
| | *Chapters 13 and 14 (local and network locks; what has been closed by proof): planned* | | |
| | **Chapter 15: Search algorithms** | | |
| **15.1** | Algorithms for Cycles of Systems $an+b$: What the Literature Has, What This Archive Uses | Turns the criterion and the sieve into complete searches, and compares them with published methods. | [PDF](papers/algorithms_comparison.pdf) · [TeX](papers/algorithms_comparison.tex) |
| | *Chapter 16 (the last fertile layer): planned. Paper 18.2 already treats it for Mersenne systems* | | |
| | **PART V: APPLICATIONS** | | |
| | **Chapter 17: Testing the tools on two roots** | | |
| **17.1** | An Eight-Step Method for Root Systems $an+b$, Calibrated on $5n+1$ | Gathers the tools into one method and tests it where the cycles are already known. | [PDF](papers/method_5n1.pdf) · [TeX](papers/method_5n1.tex) |
| **17.2** | Predicting Before Computing: the Eight-Step Method Applied Blind to $13n+1$ | Uses the method of 17.1 on a new root: predictions first, computation after. | [PDF](papers/prediction_13n1.pdf) · [TeX](papers/prediction_13n1.tex) |
| | **Chapter 18: Mersenne systems, $a=2^r-1$** | | |
| **18.1** | Pure Mersenne Systems $an+b$, $a=2^r-1$ | Shows what the special form of $a$ adds: self-similarity, and a law for the fertile layers. | [PDF](papers/mersenne_pure_systems.pdf) · [TeX](papers/mersenne_pure_systems.tex) |
| **18.2** | Mersenne No-MM Systems $(2^r-1)n+b$ and the Structural Cut Problem (the "Saw-Knot") | Asks the main question about these systems: why do new cycles stop after some layer? | [PDF](papers/mersenne_systems_sawknot.pdf) · [TeX](papers/mersenne_systems_sawknot.tex) |
| **18.3** | Super-Pure Mersenne (SPM) Systems: How the Fertile Layers Thin Out as $r$ Grows ($r=2,\dots,12$) | Follows the question of 18.2 as $r$ grows, for $b\le255$: from $r=8$ on, one or two positive fertile layers remain. | [PDF](papers/spm_fertile_layers.pdf) · [TeX](papers/spm_fertile_layers.tex) |
| **18.4** | Denominator Absorption in Super-Pure Mersenne Systems: Cyclotomic Blocks, Ray Cycles of Every Length, and One-Defect Cycles | Looks for the reason behind 18.3: how much of the denominator the numerator can absorb. | [PDF](papers/spm_denominator_absorption.pdf) · [TeX](papers/spm_denominator_absorption.tex) |
| **18.5** | Super-Pure Mersenne Systems: A Unified Account (fertile layers, denominator absorption, the ordered product, the region below the ray) | Joins 18.3 and 18.4 in one account, adds the region below the ray, and states what remains open. | [PDF](papers/spm_synthesis.pdf) · [TeX](papers/spm_synthesis.tex) |
| | **Chapter 19: Two systems under the microscope** | | |
| **19.1** | All Tools on One New System: the Composite Child $7n+45$ | Runs every tool on one system whose cycles are all inherited. | [PDF](papers/system_7n45.pdf) · [TeX](papers/system_7n45.tex) |
| **19.2** | A Pure Native Cycle Born Late: the System $7n+61$ | The opposite case to 19.1: a system with a native cycle of its own, born at layer 50. | [PDF](papers/system_7n61.pdf) · [TeX](papers/system_7n61.tex) |
| | **Chapter 20: Back to the Collatz root** | | |
| **20.1** | The Escaping Word of the Root System $3n+1$ | Returns to $3n+1$: what would a word that never reaches 1 look like, and what is still open? | [PDF](papers/escaping_word_3n1.pdf) · [TeX](papers/escaping_word_3n1.tex) |

**Short on time?** Read 1.1, 5.1 and 8.1 for the method, then 18.5 for the most recent results.

The library is planned as a book of 20 chapters, called articles in the [outline](outline/library_book_outline.md). Chapters marked as planned have no paper yet, and the outline describes them.

The [inventory of ideas](outline/idea_inventory.md) lists 311 definitions, results, tools and open questions, each with its source, its status and its place in the outline.

## How claims are labelled

- **Proved:** a proof valid for every case in the statement.
- **Computed:** an exact and complete computation inside a stated range. It says nothing beyond that range.
- **Open:** not settled. This includes observations that held in every case checked.

Some papers use finer labels, such as Observed or Heuristic, and define them in the text.

## Building the papers

Each `.tex` file compiles from inside `papers/`, where it finds its images in `papers/figures/`:

```
cd papers
pdflatex three_channel_framework.tex
pdflatex three_channel_framework.tex
```

Two papers, Pair Transfer and Tail Family, are available as PDF only.

## Programs

These programs search systems $an+b$ for cycles, some of them to very deep layers. The layer of a cycle is $L=t+k$, the number of multiplications plus the number of divisions. Every depth below is the range of a finished run, and says nothing beyond that range.

### How the programs evolved

Each program grew out of a limit of the one before it. Read in this order, they show how the ideas followed one another.

1. **Minimum search** ([`cyc.c`](analyses/cutoff_layer/cyc.c)). Every cycle has a smallest element $m$, and its length bounds $m$: $m\le b/(2^{k/t}-a)$. So each pair $(t,k)$ leaves only finitely many starts. Limit: 128-bit numbers, so for $a\ge5$ some starts grow too large and stay undecided.
2. **Words and necklaces** ([`neck.c`](analyses/necklace_explorer/neck.c)). Instead of numbers, read the words $Q$ themselves, one per rotation class, and test $D\mid bC$. Exhaustive, but the number of words doubles with each layer, so it stops near $L=50$.
3. **Effective nuclei scanner** ([original program](analyses/effective_nuclei_scanner/original_program/README.md), re-implemented in [`scanner_check.py`](analyses/effective_nuclei_scanner/scanner_check.py)). Written in an earlier AI conversation. For each pair $(t,k)$ it divides out $g=\gcd(D,b)$, so it searches the smaller system $an+g$, and it writes a full structural report for every word: the families $G_Q$, $L_Q$ and $B_Q$, the C-defect $E_Q$, the cycle lock and the channel of $C$. Exact Python integers, positive cycles only. Limit: it walks again for every pair, and there are about $L^2/2$ pairs, so its time grows about as $L^{3.4}$.
4. **Hybrid tree** ([`hyb.c`](analyses/hybrid_explorer/hyb.c)). Joins 1 and 2: each prefix of a word fixes the smallest element to one residue class, so the words form a tree that is cut by the bound of step 1. Dividing by $b$ turns every system $an+b$ into the root $an+1$, so one tree serves every $b$ at once. Each start is walked only once, with exact integers and both signs.
5. **Divisor first** ([`inv.c`](analyses/sterility/inverse/inv.c), then the [relation-injection scanner](analyses/relation_injection_scanner/README.md)). Keep only the pairs whose $D$ can divide $bC$, then meet in the middle modulo $N=\lvert D\rvert/\gcd(\lvert D\rvert,b)$. A check by a different route, limited to $L$ near 50 to 60.
6. **Peak tracer** ([`maxtrace.c`](analyses/mersenne_pure/maxtrace.c), [Mersenne scanner](analyses/mersenne_scanner/README.md)). For $a=2^r-1$ the largest element of a cycle lies in one class modulo $2^r$, which gives every layer at once for cycles below a size bound.
7. **Exact deep searches** ([`search.cpp`](analyses/spm_layer_search/search.cpp), [`deficit_search.cpp`](analyses/spm_example_511n165/deficit_search.cpp)). Exact big integers also in the bounds, to reach $L=10{,}000$ to $40{,}000$ for SPM systems.
8. **Pure Mersenne nuclei scanner** ([source and checks](analyses/hybrid_nuclei_scanner/README.md)). Joins 3 and 4: the window and options of the nuclei scanner, the search of the hybrid tree, each cycle as its chain of odd elements with the nuclei scanner's full report, and only pure Mersenne systems ($a=2^r-1$, $b$ odd, $\gcd(a,b)=1$) can be entered. On 108 cycles and 6,000 words its report equals the original scanner's field by field.

Speed of step 3 against steps 4 and 8, on the same systems and layers (positive cycles, one core). Both find exactly the same cycles in all 17 runs (11 systems).

| System | $L$ | Nuclei scanner (step 3) | Hybrid tree (step 4) | Hybrid nuclei scanner (step 8) |
|:--|:--|:--|:--|:--|
| $5n+27$ | 300 | 1.04 s | 0.011 s | 0.017 s |
| $7n+45$ | 300 | 0.76 s | 0.009 s | 0.015 s |
| $7n+5$ | 1000 | 30.0 s | 0.036 s | 0.041 s |
| $5n+27$ | 1000 | 60.1 s | 0.084 s | 0.090 s |
| $3n+1$ | 2000 | 598 s | 0.005 s | 0.010 s |

About 30 to 50 times of this gap come from Python against C; the rest comes from one shared tree instead of one search per pair $(t,k)$.

### Deep searches

| Program | What it does | How far it went | Papers |
|:--|:--|:--|:--|
| [`hyb.c`](analyses/hybrid_explorer/hyb.c) | The main search. Finds all cycles of one system, or of many $b$ at once, up to a chosen layer. | $L\le10{,}000$ for $3n+1$, $7n+1$, 57 sterile systems, and the SPM systems $r=8,9,10$ with $b\le255$ | 8.1, 15.1, 18.3, 19.1, 19.2 |
| [`search.cpp`](analyses/spm_layer_search/search.cpp) | Searches every pure SPM system with $b\le255$, both signs, using exact big integers throughout. | $L\le10{,}000$ for $r=8,9,10$; $L\le20{,}000$ for $r=11$; $L\le40{,}000$ for $r=12$ | 18.5 |
| [`deficit_search.cpp`](analyses/spm_example_511n165/deficit_search.cpp) | Takes one system, $511n+165$, and excludes its possible cycles one deficit $d=9t-k$ at a time. | Deficits 1 to 10 at every length, which settles all positive cycles with $L\le38{,}988$ | 18.5 |
| [`trace_min_bound.c`](analyses/sterile_survey/trace_min_bound.c) | Follows every odd start up to a bound, with no limit on the layer. | $3n+17$, all starts up to $10^{10}$: the fertile layers below $L=122{,}703$ are exactly 3, 9 and 49 | 15.1 |
| [`maxtrace.c`](analyses/mersenne_pure/maxtrace.c) | The peak tracer. Finds every positive cycle whose largest element is below a bound, at any layer. | Largest element up to $10^{9}$, for $a=7,15,31,63,127$ and $b\le255$ | 18.1 |
| [`min_trace_search.py`](analyses/mersenne_pure/r8_12/min_trace_search.py) | Searches the SPM systems from the smallest element of the cycle, with exact big integers. | Up to 2,838 multiplications for $r=12$, about $L=36{,}900$ | 18.3 |
| [`ray_min_trace.py`](analyses/ray_gcd_law/ray_min_trace.py) | Finds the cycles that lie exactly on the ray $k=rt$. | Every length, for $r=10,\dots,16$ and $b\le255$ | 18.4 |

### Searches by word, and cross-checks

These read the words themselves. Their cost grows quickly with the layer, so they serve to confirm the deep searches by a different route.

| Program | What it does | How far it went | Papers |
|:--|:--|:--|:--|
| [`neck.c`](analyses/necklace_explorer/neck.c) | Reads each word once, without repeating its rotations. | $L\le54$ for $7n+45$ | 15.1, 19.1 |
| [`inv.c`](analyses/sterility/inverse/inv.c) | Starts from the divisors of $D$ and keeps only the pairs $(t,k)$ that can hold a native cycle. | $L\le44$ over thousands of systems | 8.1, 15.1 |
| [`cyc.c`](analyses/cutoff_layer/cyc.c) | The first and simplest search, from the smallest element. Reports the starts that grow past $2^{120}$ and are left undecided. | $L\le1000$, with undecided starts for $a\ge5$ | 15.1, 19.1, 19.2 |
| [`scanner_check.py`](analyses/effective_nuclei_scanner/scanner_check.py) | Reduces each pair $(t,k)$ by $\gcd(D,b)$ before searching. | $L\le400$ for $7n+45$ and $7n+61$ | 18.2, 19.1, 19.2 |
| [Nuclei scanner, original](analyses/effective_nuclei_scanner/original_program/README.md) | The original program behind `scanner_check.py`, kept as its Python 3.14 bytecode with a full listing. | $L\le2000$ for $3n+1$ in the speed test (598 s) | |

### Programs with a window

The on-screen text is in Arabic. The Windows programs are given as source code only, with a `build.sh` in each folder.

| Program | What it does |
|:--|:--|
| [Hybrid explorer](analyses/hybrid_explorer/windows/source) | Windows version of `hyb.c` |
| [Necklace explorer](analyses/necklace_explorer/windows/source) | Windows version of `neck.c` |
| [Method comparison](analyses/method_compare/README.md) | Runs the hybrid, minimum and divisor-first searches on one system and compares their times |
| [Relation-injection scanner](analyses/relation_injection_scanner/README.md) | The same three searches, after injecting the relations between $a$, $b$, $C$ and $D$ |
| [Mersenne scanner](analyses/mersenne_scanner/README.md) | The peak tracer and the hybrid search for systems with $a=2^r-1$ |
| [Pure Mersenne nuclei scanner](analyses/hybrid_nuclei_scanner/README.md) | The nuclei scanner's window with the hybrid search, for pure Mersenne systems only; each cycle as its odd elements with the full report |
| [Phone page](analyses/android_app/index.html) | One web page that runs the searches in any browser. Download the file and open it |

### Build and run

On Linux, with a C and C++ compiler, Python 3, and GMP for the two `.cpp` searches (`libgmp-dev` on Debian and Ubuntu):

```
cd analyses

# all positive cycles of 3n+17 with L <= 300: program, a, first b, last b, sign, largest L
gcc -O2 -o hyb hybrid_explorer/hyb.c -lm
./hyb 3 17 17 1 300 | python3 hybrid_explorer/post.py

# every odd start up to 1,000,000 in 3n+17, at any layer: a, b, bound, steps before the loop check
gcc -O2 -o trace_min sterile_survey/trace_min_bound.c
./trace_min 3 17 1000000 1000

# cycles of 7n+5 whose largest element is at most 1,000,000: a, b, bound
gcc -O2 -o maxtrace mersenne_pure/maxtrace.c
./maxtrace 7 5 1000000

# 511n+165, deficits 1 to 10 (about a minute and a half)
g++ -O2 -std=c++17 -o deficit spm_example_511n165/deficit_search.cpp -lgmpxx -lgmp
./deficit

# all SPM systems, r = 8 to 12 (about 15 minutes)
g++ -O3 -std=c++17 -o search spm_layer_search/search.cpp -lgmpxx -lgmp
./search > cycles_new.csv 2> coverage_new.csv
```

**A limit to know about:** `hyb.c` follows every number exactly, so each cycle it prints is a true cycle. Some of its stopping bounds use rounded arithmetic, so its statement that there are no other cycles is a computation and not a proof. `search.cpp` and `deficit_search.cpp` use exact integers for their bounds as well.

The other scripts, the tables and the notes are listed in [analyses](analyses/README.md). One paper also refers to a stored source conversation, which is not in this repository.

## Comments and corrections

Corrections already made are listed in [ERRATA.md](ERRATA.md). The revision of 1 January 2027 follows an external review of the whole library.

Please open an issue on this repository, naming the paper and the statement or equation number. The author can also be reached at the address above.

## License

The papers, figures, outline, programs and data are available under the [Creative Commons Attribution 4.0 International License](LICENSE) (CC BY 4.0). You may share and adapt them, provided you credit the author.
