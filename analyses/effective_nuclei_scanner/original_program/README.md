# NO_MM_Nuclei_Scanner_EN.exe: the original effective nuclei scanner (as received 2027-01-02)

The effective nuclei scanner was written in an earlier AI conversation (ChatGPT); `../scanner_check.py` is our
re-implementation of its engine. This folder keeps the Windows build `NO_MM_Nuclei_Scanner_EN.exe`
in a form that can be read and rerun; the .exe itself is not kept in the public repository.

## What is here
- `no_mm_effective_nuclei_gui_en.marshal`: the program's main script exactly as stored in the .exe (a PyInstaller bundle keeps
  compiled Python 3.14 bytecode, not the .py text). SHA-256 8c269ca6...e83d. Extract it yourself with `extract_from_exe.py`.
- `no_mm_effective_nuclei_gui_en_disassembly.txt`: the full bytecode listing of every function (Python `dis`).
- `function_map.txt`: every function with its arguments, line number and docstrings/messages.
- `load.py`: loads the script unchanged into CPython 3.14 (e.g. `m = load.load(); m.run_scan(7, 5, h=2, Lmin=2, Lmax=100)`).
- `bench.py`, `cmp.sh`: the speed comparison with `hyb.c`; `speed_report.md`: its results.

No decompiler handles Python 3.14 bytecode yet, so the original .py text cannot be given; the listing is complete.

## What the program does (read from the bytecode)
- $h=2$, $a,b$ odd: deep engine "reduced-seed-deep". For each pair $(t,k)$ with $D=2^k-a^t>0$, $g=\gcd(D,b)$, every odd $u$ up to
  $\lfloor g/(2^{k/t}-a)\rfloor$ (exact integer test) is walked for $t$ letters; a return with $k$ divisions is a cycle.
  Positive cycles only. Safety caps: $L\le1000$ by default, work budget $2\times10^7$.
- Each cycle gets a structural report (families $G_Q$, $L_Q$, $B_Q$, denominator $N$, C-defect $E_Q$, lock, channel of $C$,
  rotations, status), checked a second time by an affine computation of $C$ and by executing the word.
- $h>2$: exact No-MM check, two closure filters, and an exhaustive word scan (cap $L\le80$); no deep engine.
- Tkinter window: choose $a$, then $h$ and a legal $b$, recommended depth, scan, export CSV/JSON.
