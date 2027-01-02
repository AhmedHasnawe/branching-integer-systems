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

The library is being arranged as a book of 20 articles in five parts. The table lists the papers that exist now, in the order of that outline. A paper may later be merged with others or split. The articles without a paper yet are described in the [outline](outline/library_book_outline.md).

| Outline article | Paper | Files |
|:-:|:--|:--|
| | **Part I: Foundations** | |
| 1 | Analysis of Two-Branch Transformations on the Odd Integers Using a Three-Channel Framework | [PDF](papers/three_channel_framework.pdf) · [TeX](papers/three_channel_framework.tex) |
| 2 | Which Systems Are No-MM? The Generating Relations for Every Divisor $h$ | [PDF](papers/no_mm_selection_conditions.pdf) · [TeX](papers/no_mm_selection_conditions.tex) |
| 3, 4 | From Transformation Layers to Positive-Cycle Pair Space in Odd Accelerated Affine Systems | [PDF](papers/Pair_Transfer_Framework_Odd_Affine_Systems.pdf) |
| 4, 5 | The Tail-Family Law for Active Nuclei in Accelerated Affine Systems | [PDF](papers/Tail_Family_Law_Article.pdf) |
| 5 | Shared-Relations Injection for Every Divisor $h$ | [PDF](papers/injection_general_h.pdf) · [TeX](papers/injection_general_h.tex) |
| | **Part II: The family** | |
| 8 | Totally Sterile Systems $an+b$: The Support Sieve of the Root | [PDF](papers/sterile_systems_sieve.pdf) · [TeX](papers/sterile_systems_sieve.tex) |
| 9 | The Birth Lattice of Native Cycles | [PDF](papers/birth_lattice_random_systems.pdf) · [TeX](papers/birth_lattice_random_systems.tex) |
| | **Part IV: The saw knot** | |
| 15 | Algorithms for Cycles of Systems $an+b$: What the Literature Has, What This Archive Uses | [PDF](papers/algorithms_comparison.pdf) · [TeX](papers/algorithms_comparison.tex) |
| | **Part V: Applications** | |
| 17 | An Eight-Step Method for Root Systems $an+b$, Calibrated on $5n+1$ | [PDF](papers/method_5n1.pdf) · [TeX](papers/method_5n1.tex) |
| 17 | Predicting Before Computing: the Eight-Step Method Applied Blind to $13n+1$ | [PDF](papers/prediction_13n1.pdf) · [TeX](papers/prediction_13n1.tex) |
| 18 | Pure Mersenne Systems $an+b$, $a=2^r-1$ | [PDF](papers/mersenne_pure_systems.pdf) · [TeX](papers/mersenne_pure_systems.tex) |
| 18 | Super-Pure Mersenne (SPM) Systems: How the Fertile Layers Thin Out as $r$ Grows ($r=2,\dots,12$) | [PDF](papers/spm_fertile_layers.pdf) · [TeX](papers/spm_fertile_layers.tex) |
| 18 | Denominator Absorption in Super-Pure Mersenne Systems: Cyclotomic Blocks, Ray Cycles of Every Length, and One-Defect Cycles | [PDF](papers/spm_denominator_absorption.pdf) · [TeX](papers/spm_denominator_absorption.tex) |
| 18 | Super-Pure Mersenne Systems: A Unified Account (fertile layers, denominator absorption, the ordered product, the region below the ray) | [PDF](papers/spm_synthesis.pdf) · [TeX](papers/spm_synthesis.tex) |
| 16, 18 | Mersenne No-MM Systems $(2^r-1)n+b$ and the Structural Cut Problem (the "Saw-Knot") | [PDF](papers/mersenne_systems_sawknot.pdf) · [TeX](papers/mersenne_systems_sawknot.tex) |
| 19 | All Tools on One New System: the Composite Child $7n+45$ | [PDF](papers/system_7n45.pdf) · [TeX](papers/system_7n45.tex) |
| 19 | A Pure Native Cycle Born Late: the System $7n+61$ | [PDF](papers/system_7n61.pdf) · [TeX](papers/system_7n61.tex) |
| 20 | The Escaping Word of the Root System $3n+1$ | [PDF](papers/escaping_word_3n1.pdf) · [TeX](papers/escaping_word_3n1.tex) |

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
