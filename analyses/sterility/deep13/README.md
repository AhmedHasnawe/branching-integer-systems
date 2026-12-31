# 13n+1 positive cycles: deepest complete search (2026-12-28)
- hyb.c (all cycles, minimum-bound search), `hyb 13 1 1 1 25654`: complete for L <= 25,654, 0 cycles, over = 0, 39 s.
  Steps 286,920,737; walks 53,054; minimum bound Zmax = 136,924 (COMPUTED). Previous record: L = 10,000.
- Barrier at L = 25,655: pair (t,k) = (5458, 20197), k/t - log2 13 = 3.37e-9 (a continued-fraction convergent).
  There 2^20197 exceeds 13^5458 by only ~2^-16 relative, so the minimum bound jumps to Zmax = 32,944,231 (x240).
  The run at L >= 25,655 overflowed the 10,240-bit walk buffer (many OVER lines) and was stopped: not complete.
- Divisor-first view: for beta = 1 the lattice keeps every pair; the window t log2 13 < k <= t log2 14 is what hyb
  already uses. Beyond the barrier the search needs a larger number buffer and ~240x more walks.
