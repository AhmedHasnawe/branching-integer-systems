import collections
from math import gcd
for a in [7,15,31,63,127]:
  r=a.bit_length()
  for s in [1,-1]:
    cnt=collections.Counter(); natcnt=collections.Counter(); asc=collections.Counter()
    for l in open(f'census/c_{a}_{s}.txt'):
      f=l.split(); b=int(f[2]); t=int(f[4]); k=int(f[5]); w=list(map(int,f[6:]))
      D=2**k-a**t; d=0; C=0
      for i,q in enumerate(w): C+=a**(t-1-i)*2**d; d+=q
      n=b*C//D; els=[]; x=n
      for q in w: els.append(abs(x)); y=a*x+b; x=y>>q
      if t==1: m=1
      else: m=sum(1 for i in range(t) if els[i]<els[i-1] and els[i]<els[(i+1)%t])
      beta=abs(D)//gcd(abs(D),C)
      cnt[m]+=1; natcnt[m]+= beta==b
      asc[sum(1 for q in w if q<r)]+=1
    print(a,s,'m-blocks (all):',dict(sorted(cnt.items())),' natives:',dict(sorted(natcnt.items())),' #letters<r:',dict(sorted(asc.items())))
