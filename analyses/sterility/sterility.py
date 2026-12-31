# Rebuilds Section 4 of sterility_cause.md from the hyb census (count_law_new/census).
import glob, collections
from math import gcd
import os
base=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','count_law_new','census','')
cyc=[]
for f in glob.glob(base+'c_a*_s*.txt'):
    for line in open(f):
        if line.startswith('W'):
            p=list(map(int,line.split()[1:])); a,b,s,t,k=p[:5]; cyc.append((a,b,s,t,k,tuple(p[5:5+t])))
def support(a,t,k,q):
    D=2**k-a**t; d=[0]
    for x in q[:-1]: d.append(d[-1]+x)
    C=sum(a**(t-1-i)*2**d[i] for i in range(t)); return abs(D)//gcd(abs(D),C), D
print('violations', sum(1 for a,b,s,t,k,q in cyc if support(a,t,k,q)[0]!=b))
S=collections.defaultdict(dict)
for a,b,s,t,k,q in cyc: S[(a,s)].setdefault(b,[]).append(t)
for a in range(17,67,2):
    for s in (1,-1):
        nat=set(S[(a,s)]); gens=sorted(b for b in nat if not any(b%d==0 for d in nat if d<b))
        bs=[b for b in range(1,1000,2) if gcd(a,b)==1]; fert=[b for b in bs if any(b%g==0 for g in gens)]
        print(a,s,len(bs),len(nat),len(fert)-len(nat),len(bs)-len(fert),gens)
