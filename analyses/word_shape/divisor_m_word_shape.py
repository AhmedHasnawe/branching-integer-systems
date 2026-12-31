"""Shape of the words whose root numerator C is divisible by a given odd m (7, 49, ...).
Binary branch (h=2, a odd), original letters q_i>=1, d_0=0, d_i=q_0+...+q_{i-1}, k=sum q_i.
   C = sum_{i<t} a^{t-1-i} 2^{d_i},   D = 2^k - a^t.
Space: cycle-equation space D>0, C>D, middle channel (the two extreme words removed:
   Cmin: d_i=i ; Cmax: d_i=k-t+i for i>=1).
Rules tested:
 R0  p | gcd(m,a)  =>  no word (C = 2^{d_{t-1}} mod p)
 R1  m | C  <=>  sum_i g^{x_i} = 0 (mod m),  x_i = d_i*ind_g(2) - i*ind_g(a)  mod phi(m)
     (m = p^e, p odd, g primitive root mod p^e)
 R2  folded form: M_r = N_r - N_{r+phi/2},  sum_{r<phi/2} M_r g^r = 0 (mod m)
 R3  m | C depends only on the histogram N of the phase walk
 R4  share of words with m | C, and with m | gcd(C,D)
"""
import itertools, math
from math import gcd
from collections import Counter, defaultdict


def is_prim_root(g, m, phi):
    fac = [p for p in range(2, phi + 1) if phi % p == 0 and all(p % q for q in range(2, int(p ** .5) + 1))]
    return gcd(g, m) == 1 and all(pow(g, phi // p, m) != 1 for p in fac)


def setup(a, p, e):
    m = p ** e; phi = (p - 1) * p ** (e - 1)
    g = next(x for x in range(2, m) if is_prim_root(x, m, phi))
    ind = {}; y = 1
    for r in range(phi):
        ind[y] = r; y = y * g % m
    return m, phi, g, ind[2 % m], ind[a % m]


def words(t, k):
    for c in itertools.combinations(range(1, k), t - 1):   # d_1<...<d_{t-1}<k
        yield (0,) + c


def run(a, p, e, tmax, extra_k):
    m, phi, g, i2, ia = setup(a, p, e)
    half = phi // 2
    print(f"--- a={a}, m={p}^{e}={m}: g={g}, ind 2={i2}, ind a={ia}, phi={phi}")
    print(f"    phase x_i = {i2}*d_i - {ia}*i (mod {phi});  step per letter q: {i2}*q - {ia}")
    tot = 0; nC = 0; nCD = 0; bad1 = bad2 = 0
    hist = defaultdict(set); examples = []
    for t in range(2, tmax + 1):
        kmin = math.floor(t * math.log2(a)) + 1
        for k in range(max(kmin, t + 1), kmin + extra_k + 1):
            D = 2 ** k - a ** t
            if D <= 0:
                continue
            for d in words(t, k):
                if d == tuple(range(t)) or d == (0,) + tuple(range(k - t + 1, k)):
                    continue  # extreme channels
                C = sum(a ** (t - 1 - i) * 2 ** di for i, di in enumerate(d))
                if C <= D:
                    continue
                tot += 1
                x = [(i2 * di - ia * i) % phi for i, di in enumerate(d)]
                S = sum(pow(g, r, m) for r in x) % m
                div = (C % m == 0)
                if div != (S == 0):
                    bad1 += 1
                N = Counter(x)
                M = [N[r] - N[r + half] for r in range(half)]
                if div != (sum(Mr * pow(g, r, m) for r, Mr in enumerate(M)) % m == 0):
                    bad2 += 1
                if t <= 7:
                    hist[(t, tuple(sorted(N.items())))].add(div)
                if div:
                    nC += 1
                    if D % m == 0:
                        nCD += 1
                    if len(examples) < 6:
                        q = [d[i + 1] - d[i] for i in range(t - 1)] + [k - d[-1]]
                        examples.append((t, k, tuple(q), C, D, x, M))
    mixed = sum(1 for v in hist.values() if len(v) > 1)
    print(f"    words in space: {tot};  m|C: {nC} (share {nC/tot:.4f}, 1/m={1/m:.4f});  m|gcd(C,D): {nCD}")
    print(f"    R1 failures: {bad1};  R2 failures: {bad2};  R3 mixed histograms: {mixed} of {len(hist)}")
    print("    first examples (t, k, letters q, C, D, phases x, folded M):")
    for ex in examples:
        print("      ", ex)
    return nC


if __name__ == "__main__":
    for a in (3, 5):
        tm = 9 if a == 3 else 7
        run(a, 7, 1, tm, 6)
        run(a, 7, 2, tm, 6)
    run(3, 11, 1, 9, 6)
    run(5, 13, 1, 7, 6)
    # R0: m sharing a prime with a
    for a, p in ((3, 3), (5, 5), (7, 7)):
        cnt = 0
        for t in range(2, 8):
            for k in range(t + 1, t + 12):
                for d in words(t, k):
                    C = sum(a ** (t - 1 - i) * 2 ** di for i, di in enumerate(d))
                    cnt += (C % p == 0)
        print(f"R0 a={a}, p={p}: words with p|C (t<=7, all k<t+12): {cnt}")
