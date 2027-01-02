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

## Programs and data

The programs, tables and notes that the papers cite are in [analyses](analyses/README.md), with the commands to rerun the main checks. One paper also refers to a stored source conversation, which is not in this repository.

## Comments and corrections

Corrections already made are listed in [ERRATA.md](ERRATA.md). The revision of 1 January 2027 follows an external review of the whole library.

Please open an issue on this repository, naming the paper and the statement or equation number. The author can also be reached at the address above.

## License

The papers, figures, outline, programs and data are available under the [Creative Commons Attribution 4.0 International License](LICENSE) (CC BY 4.0). You may share and adapt them, provided you credit the author.
