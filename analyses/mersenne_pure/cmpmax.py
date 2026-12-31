import sys
from math import gcd
B=int(sys.argv[1]); tag=sys.argv[2]
for a in [3,7,15,31,63,127]:
  try: mx=open(f'max_{a}_B{tag}.txt').read().split('\n')
  except: continue
  M=set(); Lmaxm=0
  for l in mx:
    if not l: continue
    f=l.split(); b,mn,MX,t,k=map(int,f[1:6]); M.add((b,mn)); Lmaxm=max(Lmaxm,t+k)
  H=set(); big=0
  for l in open(f'census/c_{a}_1.txt'):
    f=l.split(); b=int(f[2]); t=int(f[4]); k=int(f[5]); w=list(map(int,f[6:]))
    D=2**k-a**t; d=0; C=0
    for i,q in enumerate(w): C+=a**(t-1-i)*2**d; d+=q
    n=b*C//D; els=[n]; x=n
    for _ in range(t-1):
      y=a*x+b
      while y%2==0: y//=2
      x=y; els.append(x)
    if max(els)<=B: H.add((b,min(els)))
    else: big+=1
  print(a,'maxtrace',len(M),'hyb(max<=B)',len(H),'hyb max>B',big,'only maxtrace',sorted(M-H)[:5],'only hyb',sorted(H-M)[:5],'longest L in maxtrace',Lmaxm)
