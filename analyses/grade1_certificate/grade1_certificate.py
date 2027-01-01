"""Grade-one certificate for 5n+1 and 13n+1 (corrected version, 1 January 2027).

For a in {5, 13}: every convergent p/q of log2(a) with q <= 10^30 satisfies
    |q*log2(a) - p| > 2^-102   (checked with 400-digit interval arithmetic),
so, after reducing k/r to p/q (Legendre's theorem applies to the reduced fraction), no run length
3000 < r <= 10^30 can satisfy |r*log2(a) - k| < 4*2^-r.
The grade-one words (1^(r-1), 1+v) with r <= 3000 are checked directly with exact integers.
Also lists the convergents that fall below 2^-25 (the false bound of version 1 for a = 5).
Requires mpmath.  Usage: python3 grade1_certificate.py
"""
from math import gcd
from mpmath import mp, iv, mpf, floor, log

mp.dps = 400
iv.dps = 400

def convergents(a, qmax=10**30):
    x = log(a) / log(2)
    h0, h1, k0, k1 = 0, 1, 1, 0
    out = []
    while True:
        ai = int(floor(x))
        h0, h1 = h1, ai * h1 + h0
        k0, k1 = k1, ai * k1 + k0
        if k1 > qmax:
            return out
        out.append((h1, k1))
        x = 1 / (x - ai)

for a in (5, 13):
    A = iv.log(a) / iv.log(2)
    conv = convergents(a)
    lows = []
    for p, q in conv:
        d = abs(q * A - p)
        assert d.a > iv.mpf(2) ** -102, (a, q)
        lows.append((mpf(d.a), q, p))
    m = min(lows)
    below25 = [(q, p) for d, q, p in lows if d < mpf(2) ** -25]
    print(f"a={a}: {len(conv)} convergents with q<=1e30; all |q*log2(a)-p| > 2^-102; "
          f"smallest {mp.nstr(m[0], 6)} at q={m[1]}")
    print(f"       {len(below25)} of them are below 2^-25; first: q={below25[0][0] if below25 else None}")
    sols = []
    for r in range(1, 3001):
        ar = a ** r
        kb = ar.bit_length()
        for k in (kb - 1, kb, kb + 1):
            v = k - r
            if v < 1:
                continue
            D = 2 ** k - ar
            if D == 0 or abs(D) > 2 ** v - 1:
                continue
            C = (ar - 2 ** r) // (a - 2)
            if abs(D) // gcd(abs(D), C) == 1:
                sols.append((r, v, D, C // D))
    print(f"       grade-one solutions with r<=3000 (r, v, D, n): {sols}")
