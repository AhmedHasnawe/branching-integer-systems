# Tests for analyses/injection/injection_general_h.md (2026-12-30).
# Reduced map U(n) = (A n + B)/h^e on h-free n, for pure branch-(ii) systems a=hA, b=hB.
import random, collections
from math import gcd
from fractions import Fraction

def primes_of(n):
    n=abs(n); ps=[]; p=2
    while p*p<=n:
        if n%p==0:
            ps.append(p)
            while n%p==0: n//=p
        p+=1
    if n>1: ps.append(n)
    return ps
def is_pure_ii(h,A,B):
    return A!=0 and all(h%p==0 for p in primes_of(gcd(h*A,h*B)))
def branch(h,A,B):
    sh=[p for p in primes_of(h) if A%p==0]
    if not sh: return "coprime"
    return "blocked" if any(B%p for p in sh) else "shared"
def vh(x,h):
    e=0
    while x!=0 and x%h==0: x//=h; e+=1
    return e
def Chat(e,A,h):
    t=len(e); s=0; C=0
    for i in range(t): C+=A**(t-1-i)*h**s; s+=e[i]
    return C
def Delta(e,A,h): return h**sum(e)-A**len(e)
def rot(e,i): return e[i:]+e[:i]
def beta_hat(e,A,h):
    D=Delta(e,A,h); return abs(D)//gcd(abs(D),Chat(e,A,h))
def actual_cycle_on_word(e,A,B,h):
    D=Delta(e,A,h)
    if D==0: return False
    num=B*Chat(e,A,h)
    if num%D: return False
    n0=num//D; n=n0
    for ei in e:
        if n%h==0: return False
        y=A*n+B
        if y==0 or vh(y,h)!=ei: return False
        n=y//h**ei
    return n==n0
def predicted(e,A,B,h):
    t=len(e); D=Delta(e,A,h); br=branch(h,A,B)
    if sum(e)==0: return B%(1-A)==0 and (B//(1-A))%h!=0
    if br=="blocked": return False
    if br=="coprime":
        return B%beta_hat(e,A,h)==0 and all((B*Chat(rot(e,i),A,h))%h for i in range(t))
    return all((B*Chat(rot(e,i),A,h))%D==0 and ((B*Chat(rot(e,i),A,h))//D)%h!=0 for i in range(t))
def compositions(K,t):
    if t==1: yield (K,); return
    for x in range(K+1):
        for r in compositions(K-x,t-1): yield (x,)+r

if __name__=="__main__":
    random.seed(7); syss=[]
    while len(syss)<600:
        h=random.choice([2,3,4,5,6,7,8,9,10,12,15,16,18,30])
        A=random.choice([x for x in range(-30,31) if abs(x)>=2]); B=random.choice([x for x in range(-300,301) if x!=0])
        if is_pure_ii(h,A,B) and (h,A,B) not in syss: syss.append((h,A,B))
    st=collections.Counter()
    for (h,A,B) in syss:
        G0=gcd(h-1,A-1); need=G0//gcd(G0,B)
        for t in range(1,6):
            for K in range(0,9):
                for e in compositions(K,t):
                    e=list(e)
                    if Delta(e,A,h)==0: continue
                    act=actual_cycle_on_word(e,A,B,h)
                    st["words"]+=1; st["cycles"]+=act
                    st["mismatch"]+= act!=predicted(e,A,B,h)
                    st["length_law_fail"]+= act and t%need!=0
    print(dict(st))
