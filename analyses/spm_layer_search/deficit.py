"""Certify a complete strip of negative excess for POSITIVE cycles."""
from math import gcd
from fractions import Fraction as F
import csv
if not __debug__: raise RuntimeError("Run without -O")
with open('deficit.csv','w',newline='') as f:
    w=csv.writer(f)
    w.writerow(['r','A','d_max','T','J','b_at_max','upper_thousandths','first_t_next','first_layer_next'])
    for r,A,d,J in [(8,10000,6,512),(9,10000,2,64),(10,10000,1,64),(11,20000,1,64),(12,40000,1,64)]:
        a=2**r-1
        T=(A+d)//(r+1)+1
        assert T==(A+1)//(r+1)+1
        ratios=[]
        for b in range(1,256,2):
            if gcd(a,b)>1: continue
            roots=sorted({(b*pow(2,i,a))%a for i in range(r)})
            U=sorted({x+(1-x%2)*a+2*a*j for x in roots for j in range(J//r+2)}-{b})
            p=1<<d; q=1
            for n in U[:J]:
                p*=a*n+b
                q*=(a+1)*n
            # n is u_J, and all later factors are smaller.
            assert J<T and n>b and len(U)>=J
            p*=(a*n+b)**(T-J)
            q*=((a+1)*n)**(T-J)
            assert p<q
            ratios.append((F(p,q),b))
        z,b=max(ratios)
        upper=(1000*z.numerator)//z.denominator+1
        assert upper<=1000
        # First layer allowed by sign for excess at most -(d+1).
        t=1; value=a
        while (value<<(d+1))>=(1<<(r*t)):
            t+=1;value*=a
        L=t*(r+1)-d-1
        assert value.bit_length()==r*t-d-1
        w.writerow([r,A,d,T,J,b,upper,t,L])
        print(r,A,d,T,J,b,upper,t,L)
