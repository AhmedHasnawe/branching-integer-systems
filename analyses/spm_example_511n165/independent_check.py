"""Independent checks for 511n+165 (pure Python, no use of the ordered-product theory)."""
from fractions import Fraction as Fr
from math import gcd
a,b=511,165
def v2(x): return (x&-x).bit_length()-1
# 1) brute force: every odd m<30000, 600 steps, report returns
found=set()
for m in range(1,30000,2):
    x=m;k=0
    for t in range(1,600):
        y=a*x+b;q=v2(y);x=y>>q;k+=q
        if x<m: break
        if x==m: found.add((m,t,k));break
print('brute force returns:',sorted(found))
# 2) cycle product, inheritance
print('F(85)F(2725)=',Fr(a*85+b,512*85)*Fr(a*2725+b,512*2725))
print('511n+33 cycle:',(a*17+33)//16,(a*545+33)//2**14, 'scaled x5 ->',85,2725, 'gcd(85,165)=',gcd(85,165))
# 3) d=1 window recomputed with plain Python: every odd m<=781*165 (no residue filter), t<=365
import sys
ret=[]
for m in range(1,781*165+1,2):
    x=m;k=0
    for t in range(1,366):
        y=a*x+b;q=v2(y);x=y>>q;k+=q
        if x<m: break
        if x==m:
            if 9*t-k==1: ret.append((m,t,k))
            break
print('d=1 returns (all odd m, no residue filter):',ret)
