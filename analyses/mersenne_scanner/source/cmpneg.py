import subprocess
for a in [3,7,15,31,63,127]:
  out=subprocess.run(['./lcli',str(a),'1','255','-1','10000000'],env={'PUREONLY':'1'},capture_output=True,text=True).stdout.split('\n')
  P=set((int(l.split()[1]),int(l.split()[2])) for l in out if l)
  H=set(); big=0
  for l in open(f'../../mersenne_pure/census/c_{a}_-1.txt'):
    f=l.split(); b=int(f[2]); t=int(f[4]); k=int(f[5]); w=list(map(int,f[6:]))
    D=2**k-a**t; d=0; C=0
    for i,q in enumerate(w): C+=a**(t-1-i)*2**d; d+=q
    n=abs(b*C//D); els=[n]; x=n
    for q in w[:-1]: x=(a*x-b)>>q; els.append(x)
    if max(els)<=10**7: H.add((b,min(els)))
    else: big+=1
  print(a,'peak',len(P),'hyb',len(H),'hyb max>B',big,'diff',sorted(P^H)[:6])
