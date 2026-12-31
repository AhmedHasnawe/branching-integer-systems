#!/usr/bin/env python3
"""post.py -- (copy of necklace_explorer/post.py, plus --noblock) exact check and labelling of the words found by neck.c (big integers).

Reads "W a b sign t k q_0 .. q_{t-1}" lines (neck sys/brute) on stdin, or, with
--census a b1,b2,..  reads "B beta sign t k q.." lines and expands them into the systems
a n + b for every listed b with beta | b.
For each cycle: verifies the orbit closes, gives its elements, its minimum (smallest |n|,
reported as a signed integer), support beta = |D|/gcd(|D|,C), and labels
  Native     beta == b
  Inherited  beta | b, beta < b   (cycle of a n + beta scaled by b/beta)
and, for Native and Inherited cycles, the bundle's signed-support label
  Composite  some rotation splits into >=2 contiguous blocks U with |beta_U| < |beta_Q|
  Atomic     otherwise.
Output: CSV on stdout.
"""
import sys
from math import gcd
from functools import lru_cache

def DC(q, a):
    t = len(q); k = sum(q); C = 0; d = 0
    for x in q:
        C = C * a + (1 << d); d += x
    return (1 << k) - a ** t, C

def support(q, a):
    D, C = DC(q, a); g = gcd(abs(D), C)
    return D // g          # signed support

def composite(q, a):
    """True if some rotation of q splits into >=2 contiguous blocks with |beta_U| < |beta_Q|."""
    B = abs(support(q, a)); t = len(q)
    for s in range(t):
        r = q[s:] + q[:s]
        small = [[j > i and abs(support(r[i:j], a)) < B for j in range(t + 1)] for i in range(t)]
        # reach[i]: prefix r[:i] can be cut into blocks all small, number of blocks tracked
        reach = [None] * (t + 1); reach[0] = 0
        for j in range(1, t + 1):
            for i in range(j):
                if reach[i] is not None and small[i][j]:
                    nb = reach[i] + 1
                    if reach[j] is None or nb > reach[j]: reach[j] = nb
        if reach[t] is not None and reach[t] >= 2: return True
    return False

def orbit(q, a, b):
    D, C = DC(q, a)
    assert (b * C) % D == 0, "word does not close"
    n = b * C // D; el = [n]; x = n
    for v in q[:-1]:
        y = a * x + b; assert y % (1 << v) == 0; x = y >> v; el.append(x)
    y = a * x + b; assert y % (1 << q[-1]) == 0 and (y >> q[-1]) == n, "orbit does not return"
    return D, C, el

NOBLOCK = False

def rows(items, a_default=None):
    out = []
    for a, b, q in items:
        D, C, el = orbit(q, a, b)
        beta = abs(D) // gcd(abs(D), C)
        cls = "Native" if beta == b else ("Inherited" if b % beta == 0 else "??")
        mn = min(el, key=abs)
        i = el.index(mn); qmin = q[i:] + q[:i]
        C = DC(qmin, a)[1]        # C of the word read from the minimum (n_min = b C / D)
        comp = composite(q, a) if (len(q) > 1 and not NOBLOCK) else False
        out.append(dict(a=a, b=b, sign=1 if D > 0 else -1, min=mn, t=len(q), k=sum(q), L=len(q) + sum(q),
                        D=D, C=C, beta=beta, cls=cls, scale=b // beta,
                        block="-" if NOBLOCK else ("Composite" if comp else "Atomic"),
                        word_from_min=" ".join(map(str, qmin))))
    return out

if __name__ == "__main__":
    items = []
    if "--noblock" in sys.argv:
        sys.argv.remove("--noblock"); NOBLOCK = True
    if len(sys.argv) > 1 and sys.argv[1] == "--census":
        a = int(sys.argv[2]); bs = [int(x) for x in sys.argv[3].split(",")]
        for line in sys.stdin:
            p = line.split()
            if not p or p[0] != "B": continue
            beta = int(p[1]); q = [int(x) for x in p[5:]]
            for b in bs:
                if b % beta == 0: items.append((a, b, q))
    else:
        for line in sys.stdin:
            p = line.split()
            if not p or p[0] != "W": continue
            items.append((int(p[1]), int(p[2]), [int(x) for x in p[6:]]))
    R = rows(items)
    R.sort(key=lambda r: (r["a"], r["b"], -r["sign"], r["L"], abs(r["min"])))
    cols = ["a", "b", "sign", "min", "t", "k", "L", "beta", "cls", "scale", "block", "D", "C", "word_from_min"]
    print(",".join(cols))
    for r in R: print(",".join(str(r[c]) for c in cols))
