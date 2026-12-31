# exact count of words at lattice pairs with M = |D|/45 dividing C (all words, any rotation), for M <= 3e5
import numpy as np
from math import comb
exec(open('bias0.py').read().split("print('t,k")[0].replace("PMAX=int(sys.argv[1]) if len(sys.argv)>1 else 40000; LMAX=int(sys.argv[2]) if len(sys.argv)>2 else 100","PMAX=0;LMAX=0"))
print('t k L sign M words hits(M|C) expected=words/M')
for L in range(8,121,4):
    for t in range(2,L,2):
        k=L-t
        if (k-t)%12 or k<=t: continue
        D=2**k-7**t; M=abs(D)//45
        if M>300000: continue
        c=dist(t,k,M); W=comb(k-1,t-1)
        print(t,k,L,1 if D>0 else -1,M,W,int(c[0]),round(W/M,3))
