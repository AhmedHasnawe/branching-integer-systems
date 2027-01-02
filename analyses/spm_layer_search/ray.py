"""Exact certificate for the positive, nonnegative-excess region (Python 3.10+)."""
import csv
from fractions import Fraction as F
from math import gcd
from pathlib import Path

def allowed(a):
    return [b for b in range(1,256,2) if gcd(a,b)==1]

def step(x,a,b):
    y=a*x+b
    assert y>0
    q=(y&-y).bit_length()-1
    return y>>q,q

def ray(r,b):
    a=2**r-1
    roots=sorted({v if v%2 else v+a for j in range(r) if (v:=(b<<j)%a)})
    assert len(roots)==r and (b-1)%(2*a)+1 in roots
    small=sorted(v for w in roots for v in range(w,b,2*a))
    peak=F(1)
    for v in small:
        peak*=F(a*v+b,(a+1)*v)
    if r>=8:assert peak<2
    p=F(1)
    count=0
    offset=0
    while p>=1:
        for root in roots:
            v=root+offset
            if v==b: continue
            p*=F(a*v+b,(a+1)*v)
            if p<1:break
            count+=1
        offset+=2*a
    cycles=[]
    for m in small:
        x=m
        k=0
        for t in range(1,count+1):
            x,q=step(x,a,b)
            k+=q
            if x<m:break
            if x==m:
                if k>=r*t:cycles.append((r,b,m,t,k))
                break
    return peak,count,small,cycles

def main():
    if not __debug__: raise RuntimeError("Run without -O")
    records=[]; hits=[]; lower=[]
    for r in range(2,14):
        a=2**r-1
        results=[]
        for b in allowed(a):
            peak,h,small,cycles=ray(r,b)
            results.append((peak,h,len(small),b))
            records.append((r,b,peak.numerator,peak.denominator,h,' '.join(map(str,small)),len(cycles)))
            for _,_,m,t,k in cycles:
                if r<8: lower.append((r,1,b,m,t,k))
                else:
                    assert t==2 and k==2*r
                    n,q=step(m,a,b)
                    hits.append((r,b,m,n,q,k-q))
        print(r,len(results),max(x[0] for x in results) if r>=8 else '-',
              max(x[1] for x in results),sum(x[2] for x in results),
              sum(x[0]==r for x in hits+lower))
    expected=[]
    for r in range(8,14):
        a=2**r-1
        d=2*a+1
        for b in allowed(a):
            for q in range(1,r):
                beta=d//(2**gcd(r+1,q+1)-1)
                if b%beta==0:
                    expected.append((r,b,b*(a+2**q)//d,b*(a+2**(2*r-q))//d,q,2*r-q))
    assert sorted(hits)==sorted(expected)
    print(hits)
    archived=set()
    for r in range(2,8):
        a=2**r-1
        for line in Path('census/c_%d_1.txt'%a).read_text().splitlines():
            _,b,s,t,k,*q=map(int,line.split()[1:])
            if k<r*t or (t==1 and k==r):continue
            C=e=0
            for u in q:
                C=a*C+2**e;e+=u
            x=b*C//(2**k-a**t)
            m=x
            for u in q:
                x,j=step(x,a,b); assert u==j
                m=min(m,x)
            archived.add((r,1,b,m,t,k))
    assert set(lower)==archived and len(lower)==len(archived)
    for name,head,rows in [
        ('ray_bounds','r,b,peak_numerator,peak_denominator,H,starts,nonfixed_cycles',records),
        ('ray_cycles','r,b,minimum,maximum,q1,q2',hits),
        ('early_nonnegative','r,sign,b,minimum_abs,t,k',lower)]:
        with Path(name+'.csv').open('w',newline='') as f:
            w=csv.writer(f);w.writerow(head.split(','));w.writerows(rows)

if __name__=='__main__': main()
