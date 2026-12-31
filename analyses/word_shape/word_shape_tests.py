"""Which words are compatible with a fixed set of allowed supports (divisors of B)?
Reduced map U(n) = (A n + B)/h^e.  Word w=(e_0..e_{t-1}), K=sum e_i, s_i partial sums.
Delta = h^K - A^t, Chat = sum A^{t-1-i} h^{s_i}, n0 = B*Chat/Delta.
Tests (coprime branch, gcd(A,h)=1):
 T1  beta|B  <=>  Delta' | Chat,  Delta' = |Delta|/gcd(Delta,B)
 T2  support d  =>  every cycle element is a multiple of B/d
 T3  per prime power q of Delta': rate of q | Chat versus 1/q
 T4  automaton (Horner DP, state = Chat mod Delta') counts exactly the enumerated passing words
 T5  phase-walk histogram: for prime p | Delta', p | Chat depends only on the visit counts
     N_r of x_i = s_i*log h - i*log A  (mod p-1)
Run: python3 word_shape_tests.py
"""
import itertools, math
from math import gcd
from collections import defaultdict, Counter


def comps(K, t, minl):
    K2 = K - minl * t
    if K2 < 0:
        return
    for c in itertools.combinations(range(K2 + t - 1), t - 1):
        prev = -1; w = []
        for x in c:
            w.append(x - prev - 1 + minl); prev = x
        w.append(K2 + t - 2 - prev + minl)
        yield tuple(w)


def Chat(w, A, h):
    t = len(w); s = 0; C = 0
    for i, e in enumerate(w):
        C += A ** (t - 1 - i) * h ** s; s += e
    return C


def run_map(n, A, B, h, steps):
    seq = [n]; word = []
    for _ in range(steps):
        m = A * n + B
        if m == 0:
            return None, None
        e = 0
        while m % h == 0:
            m //= h; e += 1
        word.append(e); n = m; seq.append(n)
    return seq, word


def primitive(w):
    t = len(w)
    return all(w != w[d:] + w[:d] for d in range(1, t) if t % d == 0)


def canon(w):
    return min(w[i:] + w[:i] for i in range(len(w)))


from functools import lru_cache


@lru_cache(maxsize=None)
def factor_c(n):
    return tuple(sorted(factor(n).items()))


def factor(n):
    f = {}; d = 2
    while d * d <= n:
        while n % d == 0:
            f[d] = f.get(d, 0) + 1; n //= d
        d += 1
    if n > 1:
        f[n] = f.get(n, 0) + 1
    return f


def analyse(A, B, h, tmax, Kmax_fn, minl, necklaces=True):
    res = []
    for t in range(1, tmax + 1):
        for K in range(max(minl * t, 1), Kmax_fn(t) + 1):
            D = h ** K - A ** t
            if D == 0:
                continue
            Dp = abs(D) // gcd(abs(D), B)
            for w in comps(K, t, minl):
                if necklaces and (not primitive(w) or w != canon(w)):
                    continue
                C = Chat(w, A, h)
                beta = abs(D) // gcd(abs(D), C)
                ok = (B % beta == 0)
                assert ok == (C % Dp == 0)                       # T1
                n0 = B * C // D if ok else None
                cyc = False
                if ok and n0 % h != 0:
                    seq, ww = run_map(n0, A, B, h, t)
                    cyc = seq is not None and seq[-1] == n0 and tuple(ww) == w
                    if cyc:                                      # T2
                        assert all(x % (B // beta) == 0 for x in seq)
                res.append((t, K, w, D, C, beta, ok, n0, cyc))
    return res


def dp_count(A, h, t, K, minl, M):
    """number of words (all rotations) of size (t,K), letters>=minl, with Chat = 0 mod M."""
    # state after i letters: (s_i, r_i) with r = Horner partial value mod M
    st = Counter({(0, 0): 1})
    for i in range(t):
        nxt = Counter()
        for (s, r), c in st.items():
            r2 = (A * r + pow(h, s, M)) % M
            if i == t - 1:
                if s + minl <= K:  # last letter takes the rest
                    nxt[(K, r2)] += c
                continue
            for e in range(minl, K - s - minl * (t - 1 - i) + 1):
                nxt[(s + e, r2)] += c
        st = nxt
    return sum(c for (s, r), c in st.items() if s == K and r == 0)


def report(name, A, B, h, R, minl, dp_cases):
    print(f"==== {name}: A={A}, B={B}, h={h}; primitive necklaces examined: {len(R)}")
    print("words with beta|B:")
    for (t, K, w, D, C, beta, ok, n0, cyc) in R:
        if ok:
            print(f"  t={t} K={K} w={w} Delta={D} beta={beta} n0={n0} B/beta={B//beta} cycle={cyc}")
    st = defaultdict(lambda: [0, 0])
    for (t, K, w, D, C, beta, ok, n0, cyc) in R:
        Dp = abs(D) // gcd(abs(D), B)
        if Dp > 10 ** 12:
            continue
        for p, k in factor_c(Dp):
            if p <= 50:
                q = p ** k; st[q][0] += 1; st[q][1] += (C % q == 0)
    print("T3 rate of q | Chat among words with q || Delta' (q<=50 prime power, >=200 words):")
    for q in sorted(st):
        n, m = st[q]
        if n >= 200:
            print(f"  q={q:3d}: {m}/{n} = {m/n:.4f}   1/q = {1/q:.4f}")
    H = defaultdict(lambda: [0, 0.0, 0])
    for (t, K, w, D, C, beta, ok, n0, cyc) in R:
        Dp = abs(D) // gcd(abs(D), B)
        H[t][0] += 1; H[t][1] += 1 / Dp; H[t][2] += ok
    print("per t: necklaces, sum of 1/Delta' (expected passes if Chat were random), actual passes")
    for t in sorted(H):
        print(f"  t={t}: {H[t][0]}  {H[t][1]:.3f}  {H[t][2]}")
    print("T4 automaton count vs enumeration (all rotations):")
    for (t, K) in dp_cases:
        D = h ** K - A ** t; Dp = abs(D) // gcd(abs(D), B)
        enum = sum(1 for w in comps(K, t, minl) if Chat(w, A, h) % Dp == 0)
        print(f"  t={t} K={K} Delta'={Dp}: DP={dp_count(A,h,t,K,minl,Dp)}  enumeration={enum}")


def discrete_log_table(g, p):
    T = {}; x = 1
    for k in range(p - 1):
        T[x] = k; x = x * g % p
    return T


def primroot(p):
    for g in range(2, p):
        if all(pow(g, (p - 1) // q, p) != 1 for q in factor(p - 1)):
            return g


def histogram_test(A, h, minl, cases):
    """T5: words with equal visit histogram of the phase walk give equal (Chat mod p == 0)."""
    print("T5 phase-walk histogram test:")
    for (t, K, p) in cases:
        g = primroot(p); L = discrete_log_table(g, p)
        lh, lA = L[h % p], L[A % p]
        groups = defaultdict(set); n = 0
        for w in comps(K, t, minl):
            s = 0; xs = []
            for i, e in enumerate(w):
                xs.append((s * lh - i * lA) % (p - 1)); s += e
            key = tuple(sorted(Counter(xs).items()))
            groups[key].add(Chat(w, A, h) % p == 0); n += 1
        bad = sum(1 for v in groups.values() if len(v) > 1)
        print(f"  t={t} K={K} p={p}: {n} words, {len(groups)} histograms, mixed histograms: {bad}")


if __name__ == "__main__":
    # (21,70,7) reduced: A=3, B=10, h=7, zero letters allowed
    R7 = analyse(3, 10, 7, 9, lambda t: math.ceil(t * math.log(13) / math.log(7)) + 2, 0)
    report("(21,70,7)", 3, 10, 7, R7, 0, [(6, 5), (7, 4), (8, 4), (8, 6)])
    histogram_test(3, 7, 0, [(6, 5, 5), (7, 6, 19), (8, 5, 11)])
    # 3n+5 (h=2), letters >= 1
    R2 = analyse(3, 5, 2, 8, lambda t: 3 * t, 1)
    report("3n+5", 3, 5, 2, R2, 1, [(5, 8), (6, 10), (7, 12), (8, 13)])
    histogram_test(3, 2, 1, [(6, 10, 5), (7, 12, 13), (8, 14, 11)])
