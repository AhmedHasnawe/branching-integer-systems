import sys, glob, math, collections
from math import gcd, log2
def Tsgn(n,a,b):
    x=a*n+b; q=(x & -x).bit_length()-1; return x>>q, q
res=collections.defaultdict(lambda: collections.Counter())
fails=collections.Counter(); natives=[]; allc={}
for a in [3,7,15,31,63,127]:
  r=a.bit_length(); assert (1<<r)-1==a
  lam=log2(1+1/a)
  for s in [1,-1]:
    for line in open(f'census/c_{a}_{s}.txt'):
      f=line.split(); b=int(f[2]); t=int(f[4]); k=int(f[5]); w=list(map(int,f[6:]))
      assert gcd(a,b)==1 and b%2
      # rebuild elements from word: n = s*b*C/D
      D=2**k-a**t; d=0; C=0
      for i,q in enumerate(w): C+=a**(t-1-i)*2**d; d+=q
      n=b*C//D; assert n*D==b*C
      els=[]; x=n
      for q in w:
        els.append(x); y,qq=Tsgn(x,a,b); assert qq==q; x=y
      assert x==n
      beta=abs(D)//gcd(abs(D),C); assert b%beta==0
      native = (beta==b)
      prim = all(w!=w[:p]*(t//p) for p in range(1,t) if t%p==0)
      key=(a,s,b); res[key]['cycles']+=1; res[key]['native']+=native
      allc[(a,s,b,tuple(sorted(els)))]=(t,k,w,native,prim)
      mn=min(els,key=abs); mx=max(els,key=abs)
      # Lemma A (letter law): q = v2(n + b/a) 2-adically; for q<r : q = v2(n-b)
      for x,q in zip(els,w):
        v=( (x-b) & -(x-b)).bit_length()-1 if x!=b else 99
        if v<r and q!=v: fails['letter<r']+=1
        if v>=r and q<r: fails['letter>=r']+=1
        # renormalisation: if x == b mod 2^r, T(x) = oddpart(a*u+b)
        if (x-b)%(1<<r)==0:
          u=(x-b)>>r; z=a*u+b
          if z!=0:
            z2=z//((z & -z) if z>0 else ((-z)&z)); 
            if Tsgn(x,a,b)[0]!=z2: fails['renorm']+=1
      if s==1:
        # max lemma: max == b mod 2^r ; every descent from class b mod 2^r
        if (mx-b)%(1<<r): fails['max class']+=1
        for i,x in enumerate(els):
          y=els[(i+1)%t]
          if y<x and (x-b)%(1<<r): fails['descent class']+=1
        if k>=r*t and mn>b: fails['ray min']+=1
        if k<=r*t and mx<b: fails['ray max']+=1
        if mn>b and t<=1/lam: fails['t bound']+=1
        res[key]['minover_b']+= (mn>b)
      if native: natives.append((a,s,b,t,k,t+k,mn,mx,prim,w))
print('fails',dict(fails))
import json
tot=collections.Counter()
for a in [3,7,15,31,63,127]:
  for s in [1,-1]:
    sys_=[k for k in res if k[0]==a and k[1]==s]
    nb=sum(1 for b in range(1,256,2) if gcd(a,b)==1)
    fert=len(sys_); nat=sum(1 for k in sys_ if res[k]['native'])
    ncyc=sum(res[k]['cycles'] for k in sys_)
    print(a,s,'systems',nb,'fertile',fert,'natively fertile',nat,'cycles',ncyc,'native cycles',sum(res[k]['native'] for k in sys_))
open('natives.txt','w').write('\n'.join(' '.join(map(str,x[:9]))+' | '+' '.join(map(str,x[9])) for x in natives))

# generators (minimal supports) per (a,s)
print('\nminimal supports <=255 by (a,s): beta (t of smallest word)')
for a in [3,7,15,31,63,127]:
  for s in [1,-1]:
    bt={}
    for (aa,ss,b,els),(t,k,w,nat,prim) in allc.items():
      if aa!=a or ss!=s: continue
      D=2**k-a**t; d=0; C=0
      for i,q in enumerate(w): C+=a**(t-1-i)*2**d; d+=q
      be=abs(D)//gcd(abs(D),C)
      if be not in bt or bt[be][0]>t: bt[be]=(t,k)
    mins=sorted(x for x in bt if not any(y<x and x%y==0 for y in bt))
    print(a,s,[(x,bt[x]) for x in mins])
# native layers
print('\nnative cycles: a s b t k L')
for x in natives:
  if x[0]!=3: print(*x[:6], 'prim' if x[8] else 'power')
