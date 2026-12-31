"""Divisors of words inside ONE layer (fixed t multiplications, K divisions), as the
positions of multiplications/divisions vary.  Coprime branch gcd(A,h)=1.
Word = nondecreasing heights 0=s_0<=s_1<=...<=s_{t-1}<=K  (letters e_i>=minl;
h=2 binary branch: minl=1, then s_i = d_i, original division positions).
Delta = h^K - A^t,  Chat(w) = sum_i A^{t-1-i} h^{s_i}.
Checks:
 L1  move law: raising one height s_j by 1 changes Chat by (h-1) A^{t-1-j} h^{s_j}
 L2  forced divisor of the layer: gcd over all words of gcd(Delta,Chat) = gcd(Delta, Chat(w*), h-1)
     for any word w*  (layer with >=2 words)
 L3  every other prime p | Delta divides Chat for SOME and fails for SOME word (when layer big enough)
 L4  fraction of words with p | Chat versus 1/p, p not dividing h-1
 L5  the extreme words: gcd(Delta, Chat_min) = gcd((A^t-1)/(A-1), h^K-1) (minl=0)
"""
import itertools, math, random
from math import gcd
from collections import Counter, defaultdict


def words(t, K, minl):
    K2 = K - minl * t
    if K2 < 0:
        return
    for c in itertools.combinations(range(K2 + t - 1), t - 1):
        prev = -1; w = []
        for x in c:
            w.append(x - prev - 1 + minl); prev = x
        w.append(K2 + t - 2 - prev + minl)
        yield tuple(w)


def heights(w):
    s = 0; out = []
    for e in w:
        out.append(s); s += e
    return out


def Chat(w, A, h):
    t = len(w)
    return sum(A ** (t - 1 - i) * h ** s for i, s in enumerate(heights(w)))


def pfactors(n):
    n = abs(n); f = []; d = 2
    while d * d <= n and d < 10 ** 5:
        if n % d == 0:
            f.append(d)
            while n % d == 0:
                n //= d
        d += 1
    if n > 1 and n < 10 ** 10:
        f.append(n)
    return f


def layer_report(A, h, t, K, minl, show=True):
    D = h ** K - A ** t
    W = list(words(t, K, minl))
    rows = []
    for w in W:
        C = Chat(w, A, h)
        g = gcd(abs(D), C)
        rows.append((w, heights(w), C, g, abs(D) // g))
    if show:
        print(f"layer t={t}, K={K}: Delta={D}, words={len(W)}")
        for w, s, C, g, b in rows:
            print(f"  e={w}  s={s}  Chat={C}  gcd={g}  beta={b}")
    return D, rows


def big_check(nsys=400, seed=1):
    rnd = random.Random(seed)
    nl = 0; nw = 0; badL1 = badL2 = badL5 = 0
    reach = Counter(); frac = defaultdict(lambda: [0, 0])
    for _ in range(nsys):
        h = rnd.choice([2, 3, 4, 5, 6, 7, 10, 12])
        while True:
            A = rnd.choice([x for x in range(-31, 32) if abs(x) >= 2])
            if gcd(A, h) == 1:
                break
        minl = 1 if h == 2 else 0
        for t in range(2, 8):
            for K in range(max(1, minl * t + 1), minl * t + 9):
                D = h ** K - A ** t
                if D == 0:
                    continue
                W = list(words(t, K, minl))
                if len(W) < 2 or len(W) > 4000:
                    continue
                nl += 1; nw += len(W)
                Cs = {w: Chat(w, A, h) for w in W}
                # L1 move law
                for w in W[:50]:
                    s = heights(w)
                    for j in range(1, t):
                        if s[j] + 1 <= (s[j + 1] - minl if j + 1 < t else K - minl) and w[j - 1] + 1 >= minl:
                            w2 = list(w); w2[j - 1] += 1; w2[j] -= 1; w2 = tuple(w2)
                            if Cs[w2] - Cs[w] != (h - 1) * A ** (t - 1 - j) * h ** s[j]:
                                badL1 += 1
                # L2 forced divisor
                G = 0
                for w in W:
                    G = gcd(G, gcd(abs(D), Cs[w]))
                if G != gcd(gcd(abs(D), Cs[W[0]]), h - 1):
                    badL2 += 1
                # L5
                if minl == 0 and A != 1:
                    Cmin = (A ** t - 1) // (A - 1)
                    if gcd(abs(D), Cmin) != gcd(abs(Cmin), abs(h ** K - 1)):
                        badL5 += 1
                # L3/L4
                for p in pfactors(D):
                    if (h - 1) % p == 0 or p > 10 ** 6:
                        continue
                    m = sum(1 for w in W if Cs[w] % p == 0)
                    key = "all" if m == len(W) else ("none" if m == 0 else "some")
                    reach[(key, len(W) >= 3 * p)] += 1
                    if p <= 50:
                        frac[p][0] += len(W); frac[p][1] += m
    print(f"random pure coprime-branch layers: {nl} layers, {nw} words")
    print(f"L1 move law failures: {badL1}")
    print(f"L2 forced-divisor formula failures: {badL2}")
    print(f"L5 extreme-word formula failures: {badL5}")
    print("L3 primes p|Delta, p not | h-1:  (all / some / none words divisible), split by layer size >= 3p:")
    for k in sorted(reach):
        print(f"   {k}: {reach[k]}")
    print("L4 fraction of words with p | Chat (p not | h-1):")
    for p in sorted(frac):
        n, m = frac[p]
        if n >= 2000:
            print(f"   p={p:2d}: {m}/{n} = {m/n:.4f}   1/p = {1/p:.4f}")


if __name__ == "__main__":
    print("=== Example 1: 7n+b, h=2 (binary branch, letters>=1), layer t=3, k=9")
    layer_report(7, 2, 3, 9, 1)
    print("\n=== Example 2: (21,70,7) reduced A=3, h=7, layer t=4, K=3")
    layer_report(3, 7, 4, 3, 0)
    print()
    big_check()
