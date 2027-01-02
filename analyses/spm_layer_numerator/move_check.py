# Checks the three move laws (k->k+1, t->t+1, layer move) on all words, a in {3,7,15}, t<=6.
from math import gcd
from itertools import combinations
def words(t,k):
    for cut in combinations(range(1,k),t-1):
        s=(0,)+cut+(k,); yield tuple(s[i+1]-s[i] for i in range(t))
def C(a,Q):
    s=0;c=0;t=len(Q)
    for j in range(t): c+=a**(t-1-j)*2**s; s+=Q[j]
    return c
bad=0;n=0;carried=0
for a in (3,7,15):
    for t in range(1,7):
        for k in range(t+1,t*5+6):
            D=2**k-a**t
            for Q in words(t,k):
                c=C(a,Q); s_last=sum(Q[:-1]); q=Q[-1]
                if C(a,Q[:-1]+(q+1,))!=c: bad+=1
                if D>0 and gcd(D,2**(k+1)-a**t)!=1: bad+=1
                for x in range(1,q):
                    c2=C(a,Q[:-1]+(x,q-x)); n+=1
                    if c2!=a*c+2**(s_last+x) or gcd(c,c2)!=1: bad+=1
                    D2=2**k-a**(t+1)
                    if D2>0 and D>0 and gcd(gcd(c2,D2),c)!=1: carried+=1
                for x in range(1,q-1):
                    c3=C(a,Q[:-1]+(x,q-1-x)); n+=1
                    if c3!=a*c+2**(s_last+x) or gcd(c,c3)!=1: bad+=1
                    D3=2**(k-1)-a**(t+1)
                    if D3>0 and D>0 and gcd(gcd(c3,D3),gcd(c,D))!=1: carried+=1
print("move checks:",n,"failures:",bad,"absorbed primes carried over:",carried)
