# Exact cycle search for pure Mersenne systems a=2^r-1, h=2, b odd <=255, gcd(a,b)=1, both signs.
# Run on 2027-01-01 (Claude Science kernel on the person's computer). Output: cycles_r2_12.json, search_bounds.json.
# Positive side: every cycle with t < 1/lambda (lambda=log2(1+1/a)) has min <= b (ray theorem), so walking from
#   every odd m <= b for up to T=ceil(1/lambda)-1 odd steps (stop when the orbit drops below m) finds ALL of them.
# Negative side (n<0, written as m=-n with m -> (a m - b)/2^v): min <= b/(a(1-2^(-1/t)(1+1/a))); Tneg chosen so
#   that bound <= 4000 for b=255; every odd m up to the bound walked for Tneg steps.
import math, json, os, collections
from math import gcd
def tmax_pos(a):
    lam=math.log2(1+1/a); T=math.ceil(1/lam)-1
    while T*lam>=1: T-=1
    return T,lam
def neg_bound(a,b,t):
    x=1-2**(-1/t)*(1+1/a); return math.inf if x<=0 else b/(a*x)
def search(a,b,sign,T,mmax):
    out=[]; sb=sign*b
    for m in range(1,mmax+1,2):
        n=m
        for s in range(1,T+1):
            x=a*n+sb
            if x<=0: break
            x>>=((x&-x).bit_length()-1)
            if x==m:
                w=[]; y=m
                for _ in range(s):
                    z=a*y+sb; q=(z&-z).bit_length()-1; w.append(q); y=z>>q
                out.append((m,s,sum(w),tuple(w))); break
            if x<m: break
            n=x
    return out
res={}; meta={}
for r in range(2,13):
    a=2**r-1; T,lam=tmax_pos(a); Tn=1
    while neg_bound(a,255,Tn+1)<=4000: Tn+=1
    Tn=min(Tn,T); meta[r]=dict(a=a,Tpos=T,Tneg=Tn,neg_mmax_b255=neg_bound(a,255,Tn))
    for sign in (1,-1):
        rows=[]
        for b in range(1,256,2):
            if gcd(a,b)!=1: continue
            if sign==1: Tm,mm=T,b
            else: Tm=Tn; mm=int(max(neg_bound(a,b,t) for t in range(1,Tn+1)))+1
            for (m,t,k,w) in search(a,b,sign,Tm,mm):
                D=2**k-a**t; C=0; d=0
                for i,q in enumerate(w): C+=a**(t-1-i)*2**d; d+=q
                beta=abs(D)//gcd(abs(D),C)
                rows.append(dict(b=b,min=m,t=t,k=k,L=t+k,e=k-r*t,native=(beta==b),word=list(w)))
        res[f'{r}_{sign}']=rows
json.dump(res,open('cycles_r2_12.json','w')); json.dump(meta,open('search_bounds.json','w'),indent=1)
# Independent check used (same day): enumerate every primitive word with t<=4 and e in the window,
# beta=D/gcd(D,C), every pure b that is an odd multiple of beta, verify the word from n=bC/D -> same cycle list.
