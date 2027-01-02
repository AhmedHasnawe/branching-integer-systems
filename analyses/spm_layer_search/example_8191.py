"""Verify the worked example and export the thirteen two-step layouts."""
from math import gcd
from fractions import Fraction as F
import csv
if not __debug__: raise RuntimeError("Enable assertions")
a,b,r=8191,129,13
res=[(b<<j)%a for j in range(r)]
roots=sorted(v if v%2 else v+a for v in res)
assert roots==[65,129,8321,8449,8451,8707,8711,9223,9231,10255,10271,12319,12351]
P=F(1)
for x,target in zip([65,8321,8449],[F(8321,8320),F(1),F(540671,540736)]):
    P*=F(a*x+b,(a+1)*x)
    assert P==target
assert a*b+b==b<<r
assert a*65+b==8321<<6 and a*8321+b==65<<20
D=2**26-a*a
assert D==129*127
with open('example_8191.csv','w',newline='') as out:
    w=csv.writer(out)
    w.writerow(['q','26-q','C','gcd_C_D','gcd_bC_D','uncancelled','n0'])
    for q in range(1,14):
        C=a+2**q
        g=gcd(D,C); h=gcd(D,b*C)
        assert g==2**gcd(14,q+1)-1
        assert (h==D)==(q in (6,13))
        w.writerow([q,26-q,C,g,h,D//h,str(F(b*C,D))])
assert a**5677>2**(13*5677-1) and a**5678<2**(13*5678-1)
assert 13*5678-1==73813 and 5678+73813==79491
print(res, roots)
