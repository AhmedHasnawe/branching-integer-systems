# Programs and data

For what the search programs do and how deep they went, see the Programs section of the [main page](../README.md#programs).

The programs, small data tables and notes behind the papers. Folder names match the paths cited in the papers.

| Folder | What it holds | Cited by |
|:--|:--|:--|
| `cutoff_layer` | `cyc.c`, the minimum search; table of native layers for $a=3,5,7$ | algorithms_comparison, system_7n45, system_7n61 |
| `necklace_explorer` | `neck.c`, one word per rotation class; result tables | algorithms_comparison, system_7n45 |
| `hybrid_explorer` | `hyb.c`, the hybrid word tree; checks and result tables | algorithms_comparison, sterile_systems_sieve |
| `hybrid_explorer/windows`, `necklace_explorer/windows` | Source of the Windows versions of `hyb.c` and `neck.c` | |
| `method_compare` | Source of the program that times three search methods on one system | |
| `android_app` | One web page that runs the searches in a browser | |
| `relation_injection_scanner` | Source of the relation-injection scanner | algorithms_comparison |
| `sterility` | Sieve generators, deep checks, `inv.c` (divisor-first search) | sterile_systems_sieve, algorithms_comparison |
| `sterile_survey` | Notes and programs on what follows the last birth | algorithms_comparison |
| `injection` | Relations for every divisor $h$, and their tests | injection_general_h |
| `word_shape` | Word shape from divisors: notes, tests, saved output | algorithms_comparison |
| `mersenne` | `checks.py` | mersenne_systems_sawknot |
| `mersenne_pure` | `maxtrace.c` (peak tracer), census, check scripts | mersenne_pure_systems |
| `spm_layer_search` | `search.cpp`, the exact search of SPM systems $r=8,\dots,12$, with its results and check scripts | spm_synthesis |
| `spm_example_511n165` | `deficit_search.cpp`, the worked example $511n+165$ deficit by deficit | spm_synthesis |
| `spm_layer_view` | `layer_view_checks.py`, layer-by-layer checks ($L=t+k$ fixed): adjacent-denominator law, top-pair law, surviving layers of $511n+165$, $8191n+129$, $3n+1$ | spm_synthesis |
| `spm_layer_numerator` | `layer_numerator.c` (every word of every pair in a layer: best absorption $\gcd(C,D)$, $\beta_{\min}$) , `move_check.py` (three-move law) , `prime_demand_rotation.py` (rotation of the prime demand, phase walk mod p) , `layer_inheritance.py` (prime inheritance between layers) , `walk_3n17/` (worked example: every word of the top pairs of 3n+17, L up to 55) and `pursuit/` (numerator recurrence mod p and the lag law, 3n+17 to L=4000) | spm_synthesis |
| `bits_survey` | `best_absorb.c` (every word of a pair: best gcd with the demand), `bits_survey.py` (demand, supply and lag in bits for every pair of every layer up to 300 in 16 systems: 3n+1, 3n+17, 5n+1, 7n+5, (2^r-1)n+1 for r=4..13, 511n+165, 8191n+129), one CSV per system | spm_synthesis |
| `inherited_defect` | `bestword.c` (every word of a pair: best leftover and the best word), `inherited_defect.py` (best leftover per pair against an exact random yardstick, repetitions, inherited primes; 3n+17, 3n+1, 7n+5, 511n+165) | spm_synthesis |
| `same_shape` | `same_shape.py` (D written in the numerator's shape: identity check on 632,938 words, average-letter law n = b/(Qbar - a), joint prefix walk) | spm_synthesis |
| `shape_scan` | `shape_scan.py`, `bestword_n1.c` (same-shape scan over a=3,5,7 and SPM r=4..9, b=±1..31: 337 cycles, best near miss of 5,127 layers with n >= 1; cancellation depth kappa = (n/\|b\|) x mean pull >= max(1, n/\|b\|), sign of Qbar - a = sign of b; no shape marks fertile layers) | spm_synthesis |
| `mersenne_scanner` | Source of the Mersenne scanner | mersenne_pure_systems |
| `effective_nuclei_scanner` | `scanner_check.py`, a re-implementation of the scanner's engine (native test corrected 2027-01-01) | mersenne_systems_sawknot, system_7n45, system_7n61 |
| `grade1_certificate` | `grade1_certificate.py` and its output: the corrected grade-one certificate for $5n+1$ and $13n+1$ (see `ERRATA.md`) | method_5n1, prediction_13n1 |
| `random100` | Protocol, predictions and tables of the 700 random systems | birth_lattice_random_systems |
| `7n+45`, `7n+61`, `13n+1` | Predictions, cycle tables and scripts for each system | system_7n45, system_7n61, prediction_13n1 |
| `count_law_new` | Native-cycle census used by `sterility/sterility.py` | sterile_systems_sieve |

## Requirements

A C and C++ compiler, and Python 3 with `numpy`, `matplotlib` and `sympy`. The relation-injection scanner also needs the Boost headers, and so do the other Windows programs. `search.cpp` and `deficit_search.cpp` need GMP.

## Quick start

Run these from inside `analyses/`:

```
gcc -O2 -o hyb hybrid_explorer/hyb.c -lm
./hyb 3 5 5 1 300 | python3 hybrid_explorer/post.py    # all positive cycles of 3n+5 with L <= 300
bash hybrid_explorer/verify.sh                          # hybrid search against three earlier tables
python3 injection/injection_general_h_tests.py          # relations for every h
python3 sterility/sterility.py                          # sterility sieve from the census
```

Run the scripts in `7n+45`, `7n+61`, `word_shape`, `sterile_survey` and `mersenne_pure` from inside their own folder.
The shell scripts under `sterility/deep` and `sterility/inverse` record how the runs were made: they expect the
compiled `hyb` and `inv` in the working folder, and output folders named `deep` and `invout`.

## Not included

- One generated table of about 440 MB (`pairs_all.csv`).
- The source conversation and the two notes that `mersenne_systems_sawknot` mentions.
- Compiled Windows programs. Their source is here, with on-screen text in Arabic.
