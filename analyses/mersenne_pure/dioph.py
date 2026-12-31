# Case 2 (all elements > B): k = r t - floor(t*lam), need frac(t*lam) < t*log2(1+b/(a*B)).  Exact with mpmath.
from mpmath import mp, mpf, log, floor, frac
mp.dps=60
for a in [7,15,31,63,127]:
  r=a.bit_length(); lam=log(1+mpf(1)/a,2)
  for b,B in [(1,10**9),(255,10**9)]:
    eps=log(1+mpf(b)/(a*B),2); c=[]
    t=1
    while len(c)<5 and t<10**7:
      if frac(t*lam) < t*eps: c.append((t, r*t-int(floor(t*lam))))
      t+=1
    print(a,'1/lam=%.3f'%float(1/lam),'b=%d B=%g'%(b,B),'first t,k:',c)
