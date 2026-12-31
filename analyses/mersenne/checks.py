"""Checks behind the paper mersenne_systems_sawknot (run with python3 -I checks.py). Needs numpy."""
import numpy as np
from math import comb, log2, gcd, lgamma, log, exp
# T1: official upper channel. f(t) = a^{t-1} + 2^{L-2t+1}(a^{t-1}-2^{t-1})/(a-2) = C_max^loc(t, L-t)/b
def f(a,L,t): return a**(t-1) + 2**(L-2*t+1)*((a**(t-1)-2**(t-1))//(a-2))
bad=[]
for a in list(range(5,130,2))+[255,511,1023]:
    for L in range(2,400):
        T=L//2; v=[f(a,L,t) for t in range(1,T+1)]; tm=1+max(range(T),key=v.__getitem__)
        if tm!=T or 2**(L-T)-a**T>=0: bad.append((a,L))
print('T1 a>=5: argmax t = floor(L/2) and D<0 there; violations:',len(bad))
print('T1 a=3 argmax t:',[(L,1+max(range(L//2),key=lambda i:f(3,L,i+1))) for L in range(2,20)])
# D1: words at (t,k)=(14,40), a=7, with S = 0 mod p
def count_mod(a,t,k,p):
    cnt=np.zeros((k+1,p),dtype=np.int64); cnt[0,0]=1; r=np.arange(p)
    for j in range(t):
        new=np.zeros_like(cnt)
        for d in range(k):
            v=cnt[d]
            if not v.any(): continue
            w=np.zeros(p,dtype=np.int64); np.add.at(w,(a*r+pow(2,d,p))%p,v)
            if j<t-1: new[d+1:k]+=w
            else: new[k]+=w
        cnt=new
    return cnt[k]
tot=comb(39,13)
for p in (35323,75011):
    c=count_mod(7,14,40,p); print('D1 p=',p,'hits',int(c[0]),'expected',round(tot/p,1))
# D2: counting expectation sum binom(k-1,t-1)/t * gcd(D,b)/D by layer range
def E(a,b,Lmax,bins):
    out={x:0.0 for x in bins}
    for t in range(1,Lmax):
        for k in range(int(t*log2(a))+1,Lmax-t+1):
            D=2**k-a**t
            if D<=0: continue
            e=exp(lgamma(k)-lgamma(t)-lgamma(k-t+1)-log(t)+log(gcd(D,b))-log(D))
            for lo,hi in bins:
                if lo<=t+k<=hi: out[(lo,hi)]+=e
    return out
bins=[(1,12),(13,42),(43,100),(101,300),(301,1000)]
for a,b in [(7,5),(15,31),(31,9),(127,51),(3,1),(3,7)]:
    print('D2',f'{a}n+{b}',{k:round(v,3) for k,v in E(a,b,1000 if a>3 else 600,bins).items()})
