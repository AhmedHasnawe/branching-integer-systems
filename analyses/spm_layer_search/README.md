# Exact layer search for SPM systems

Programs and results behind the finite searches in `papers/spm_synthesis`. Systems $an+b$ with $a=2^r-1$, $b$ odd, $b\le255$, $\gcd(a,b)=1$.

- `search.cpp`: searches both signs for $r=8,\dots,12$. Writes `cycles.csv` (every cycle found, read from its smallest element) and `coverage.csv` (layer bound, starts, steps). A full second run on 2 January 2027 gave both files again, byte for byte.
- `ray.py`: positive cycles with $k\ge rt$.
- `deficit.py`: the strip of negative excess just beyond the search.
- `audit.py`: checks the words, the supports and the search results. Run `ray.py` first.
- `example_8191.py`: the worked example $8191n+129$.
- `independent_check.py`: a separate check that uses none of the code above.
- `plot.py`: draws the layer figure. Needs `matplotlib`, and writes the figure to the parent folder.

Run from inside this folder:

```
python3 ray.py
python3 deficit.py
python3 audit.py
python3 example_8191.py
g++ -O3 -std=c++17 search.cpp -lgmpxx -lgmp -o search
./search > cycles_new.csv 2> coverage_new.csv     # about 15 minutes
diff cycles.csv cycles_new.csv
diff coverage.csv coverage_new.csv
```
