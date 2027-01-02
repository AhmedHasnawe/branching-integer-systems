# independent exact check: all cycles of T(x)=(a x + s b)/2^v with L=t+k<=Lmax, by walking every odd x0 <= b*Zmax
import sys, math
from decimal import Decimal, getcontext
getcontext().prec=80
a,b,s,Lmax=map(int,sys.argv[1:5])
la=Decimal(a).ln()/Decimal(2).ln(); Z=Decimal(0)
for t in range(1,Lmax):
    tl=t*la; kf=int(tl)  # floor, tl>0
    k=kf+1 if s>0 else min(kf,Lmax-t)
    if k<t or t+k>Lmax: continue
    p=(Decimal(2).ln()*k/t).exp()
    z=1/(p-a) if s>0 else 1/(a-p)
    if z>Z: Z=z
xm=int(b*Z*(1+Decimal('1e-20')))+1
out=[]
for x0 in range(1,xm+1,2):
    if x0%a==0: continue
    x=x0; Q=[]; L=0
    while True:
        y=a*x+s*b
        if y<=0: break
        v=(y&-y).bit_length()-1; x=y>>v; Q.append(v); L+=1+v
        if L>Lmax or x<x0: break
        if x==x0:
            out.append("W %d %d %d %d %d %s"%(a,b,s,len(Q),sum(Q)," ".join(map(str,Q)))); break
for o in sorted(out): print(o)
