from math import gcd, log2
from fractions import Fraction as Fr
from itertools import product
def v2(x): return (x&-x).bit_length()-1
def cycles_e_nonneg(r, maxsteps=3000):
    a=2**r-1; out=[]
    for b in range(1,256,2):
        if gcd(a,b)>1: continue
        out.append((b,b,1,r))   # fixed point b
        for m in range(1,b,2):   # ALL odd m<b, no residue filter
            x=m;k=0
            for t in range(1,maxsteps):
                y=a*x+b;q=v2(y);x=y>>q;k+=q
                if x<m: break
                if x==m:
                    if k>=r*t: out.append((b,m,t,k))
                    break
    return out
# (a)+(g)
for r in range(2,14):
    cs=cycles_e_nonneg(r)
    ep=sum(1 for c in cs if c[3]>r*c[2]); e0=sum(1 for c in cs if c[3]==r*c[2])
    lay=sorted({c[2]+c[3] for c in cs})
    extra=[c for c in cs if c[1]!=c[0]] if r>=8 else ''
    print('r',r,'e>0',ep,'e=0',e0,'layers',len(lay), extra)
# (b) r>=14: any admissible odd residue < b ?
bad=[(r,b) for r in range(14,41) for b in range(1,256,2) if gcd(2**r-1,b)==1
     for j in range(r) if (v:=(b<<j)%(2**r-1))%2 and v<b]
print('r14-40 admissible starts below b:',bad)
# (c) U max independent: product over ALL admissible n<b
for r in range(8,14):
    a=2**r-1;best=0
    for b in range(1,256,2):
        if gcd(a,b)>1: continue
        res={(b*pow(2,j,a))%a for j in range(r)}
        U=Fr(1)
        for n in range(1,b,2):
            if n%a in res: U*=Fr(a*n+b,(a+1)*n)
        best=max(best,U)
    print('r',r,'maxU',best,float(best))
# (d) t0
for r in range(8,14):
    a=2**r-1;t=1
    while not a**t<2**(r*t-1): t+=1
    print('t0',r,t,(r+1)*t-1)
# (e) support minima t=2..4 on ray
def CD(Q,a):
    t=len(Q);d=0;C=0
    for j in range(t):
        C+=a**(t-1-j)*2**d; d+=Q[j]
    return C,2**d-a**t
def comps(n,t):
    if t==1: yield (n,);return
    for f in range(1,n-t+2):
        for rest in comps(n-f,t-1): yield (f,)+rest
def prim(Q):
    t=len(Q); return all(Q!=Q[p:]+Q[:p] for p in range(1,t) if t%p==0)
for r in range(8,14):
    a=2**r-1;row=[]
    for t in (2,3,4):
        best=None
        for Q in comps(r*t,t):
            if not prim(Q): continue
            C,D=CD(Q,a);be=abs(D)//gcd(abs(D),C)
            if best is None or be<best[0]: best=(be,Q)
        row.append(best)
    print('B',r,row)
# (f) negative fixed points with b<=255 pure
for r in range(8,14):
    a=2**r-1
    print('negfix',r,[(b,q,b//(a-2**q)) for q in range(1,r) for b in range(1,256,2) if gcd(a,b)==1 and b%(a-2**q)==0])
