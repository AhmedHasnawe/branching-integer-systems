# Check: for a=2^r-1 and m | 2^r+1:  m | C  <=>  sum_i (-1)^i 2^{d_i - i} == 0 mod m ;
#        m | D  <=> 2^k == (-2)^t mod m ; and for m=2^r+1: k == t + r*[t odd] mod 2r
import itertools
from math import log2
def words(t,k):
    for cut in itertools.combinations(range(1,k),t-1):
        p=(0,)+cut+(k,); yield [p[i+1]-p[i] for i in range(t)]
bad=0; n=0
for r in [2,3,4,5]:
  a=2**r-1; M=2**r+1
  ms=[m for m in range(3,M+1,2) if M%m==0]
  for t in range(1,8):
    for k in range(t, t*r+4):
      if 2**k<=a**t: continue
      D=2**k-a**t
      for m in ms:
        if (D%m==0) != (pow(2,k,m)==pow(-2,t,m)%m): bad+=1
      if (D%M==0) != ((k-(t+r*(t%2)))%(2*r)==0): bad+=1
      for w in words(t,k):
        d=0; C=0; S=0
        for i,q in enumerate(w):
          C+=a**(t-1-i)*2**d; S+=(-1)**i*2**(d-i); d+=q
        n+=1
        for m in ms:
          if (C%m==0)!=(S%m==0): bad+=1
print('words',n,'mismatches',bad)
