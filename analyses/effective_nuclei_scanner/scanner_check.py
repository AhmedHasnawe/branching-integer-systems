# Re-implementation of the reduced-seed engine (positive cycles, h=2). usage: python3 scanner_check.py a b Lmax
import sys
from math import gcd
def scanner(a,b,Lmax):
    found={}
    for t in range(1,Lmax):
        for k in range(1,Lmax-t+1):
            D=2**k-a**t
            if D<=0: continue
            g=gcd(D,b); s=b//g
            ub=int(g/(2**(k/t)-a)*(1+1e-9))+1
            for u in range(1,ub+1,2):
                x=u; kk=0; ok=True
                for _ in range(t):
                    y=a*x+g; v=(y&-y).bit_length()-1; kk+=v; x=y>>v
                    if x<u: ok=False; break
                if ok and x==u and kk==k:
                    n=u*s
                    if n not in found or t<found[n][0]: found[n]=(t,k,'Native' if s==1 else 'Inherited')
    return found
if __name__=='__main__':
    a,b,L=map(int,sys.argv[1:4])
    for n,(t,k,lab) in sorted(scanner(a,b,L).items()): print(n,t,k,t+k,lab)
