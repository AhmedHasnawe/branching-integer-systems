import collections
from math import gcd
A=[3,7,15,31,63,127]
data=collections.defaultdict(list)   # (a,s,b) -> list of (L,t,k,native)
for a in A:
  for s in [1,-1]:
    for l in open(f'census/c_{a}_{s}.txt'):
      f=l.split(); b=int(f[2]); t=int(f[4]); k=int(f[5]); w=list(map(int,f[6:]))
      D=2**k-a**t; d=0; C=0
      for i,q in enumerate(w): C+=a**(t-1-i)*2**d; d+=q
      beta=abs(D)//gcd(abs(D),C)
      data[(a,s,b)].append((t+k,t,k,beta==b))
out=[]
P=lambda *x: out.append(' '.join(map(str,x)))
P('## 1. Fertile layers per r (union over pure b<=255), positive side')
for s in [1,-1]:
  P('sign',s)
  for a in A:
    r=a.bit_length(); Ls=collections.Counter(); Ln=collections.Counter()
    for (aa,ss,b),v in data.items():
      if aa!=a or ss!=s: continue
      for L,t,k,nat in v: Ls[L]+=1; Ln[L]+=nat
    P(f'r={r} a={a}: all {sorted(Ls)}')
    P(f'      native {sorted(L for L in Ln if Ln[L])}')
P('## 2. same b across r (b prime to 3,5,7,31,127), positive: fertile layers [t,k]')
for s in [1,-1]:
 for b in [1,11,13,17,19,23,29,37,41,43,47,53]:
  row=[]
  for a in A:
    v=sorted(data.get((a,s,b),[]))
    row.append(f'r={a.bit_length()}:'+(','.join(f'{L}' for L,t,k,n in v) or '-'))
  P(f's={s} b={b}: '+' | '.join(row))
P('## 3. ray layers (k = r t): L = t(r+1)')
for a in A:
  r=a.bit_length(); c=collections.Counter()
  for (aa,ss,b),v in data.items():
    if aa==a and ss==1:
      for L,t,k,n in v:
        c['ray' if k==r*t else 'off']+=1
  P(f'r={r}: on ray {c["ray"]}, off ray {c["off"]}')
open('layers_out.txt','w').write('\n'.join(out)); print('\n'.join(out))
