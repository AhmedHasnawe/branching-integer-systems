# Re-implementation of the reduced-seed engine (positive cycles, h=2). usage: python3 scanner_check.py a b Lmax
# Corrected 2027-01-01 after an external review:
#  - a cycle is Native iff gcd(n, b) = 1 (equivalently beta = b); b | D (s = 1) is only necessary;
#  - the bound on the minimum u is now tested with exact integers: 2^k u^t <= (a u + g)^t.
import sys
from math import gcd
def scanner(a,b,Lmax):
    found={}
    for t in range(1,Lmax):
        for k in range(1,Lmax-t+1):
            D=2**k-a**t
            if D<=0: continue
            g=gcd(D,b); s=b//g
            u=1
            while 2**k*u**t <= (a*u+g)**t:   # exact form of u <= g/(2^(k/t)-a)
                x=u; kk=0; ok=True
                for _ in range(t):
                    y=a*x+g; v=(y&-y).bit_length()-1; kk+=v; x=y>>v
                    if x<u: ok=False; break
                if ok and x==u and kk==k:
                    n=u*s
                    lab='Native' if gcd(n,b)==1 else 'Inherited'
                    if n not in found or t<found[n][0]: found[n]=(t,k,lab)
                u+=2
    return found
if __name__=='__main__':
    a,b,L=map(int,sys.argv[1:4])
    for n,(t,k,lab) in sorted(scanner(a,b,L).items()): print(n,t,k,t+k,lab)
