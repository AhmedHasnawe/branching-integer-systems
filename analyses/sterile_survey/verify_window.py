# Exact check of the cycle product identity and the window inequality on pure No-MM systems, any h.
# System (a,b,h). Purity, checked explicitly:
#   P1 (No-MM): (h=2 and a = b mod 2) or (h|a and h|b)
#   P2: every prime dividing gcd(a,b) divides h
# Reduced map on integers n with h not dividing n:
#   odd branch (h=2, a,b odd): A=a, B=b, U(n)=(A n+B)/2^e, e=v2(An+B)>=1, K=k (all divisions)
#   shared branch (h|a, h|b):  A=a/h, B=b/h, U(n)=(A n+B)/h^e, e=v_h(An+B)>=0, and k=t+K
# For every cycle n_0..n_{t-1}:
#   identity:  h^K * prod n_i == prod (A n_i + B)              (exact integers)
#   positive cycle: A^t < h^K  and  h^K m^t <= (A m + B)^t,  m = min n_i   [= t log_h A < K <= t log_h(A+B/m)]
#   negative cycle: h^K < A^t  and  h^K |m|^t >= (A|m| - B)^t, |m| = min |n_i|
#   original form:  a^t < h^k <= (a + b/m)^t  (positive) checked as h^k m^t <= (a m + b)^t
import sys, math, csv
from sympy import primefactors
def pure(a,b,h):
    p1 = (h==2 and (a-b)%2==0) or (a%h==0 and b%h==0)
    g = math.gcd(a,b)
    p2 = all(h%p==0 for p in primefactors(g)) if g>1 else True
    return p1 and p2
def vh(x,h):
    e=0
    while x%h==0: x//=h; e+=1
    return x,e
def cycles(A,B,h,starts,cap=3000,big=10**40):
    seen=set(); found={}
    for s in starts:
        if s%h==0 or s in seen: continue
        path=[]; pos={}; x=s
        for _ in range(cap):
            if x in pos:
                cyc=path[pos[x]:]
                key=min(cyc)
                if key not in found: found[key]=cyc
                break
            if x in seen: break
            pos[x]=len(path); path.append(x)
            y=A*x+B
            if y==0: break
            x,_=vh(y,h)
            if abs(x)>big: break
        seen.update(path)
    return list(found.values())
systems=[]
for a in range(3,46,2):
    for b in range(1,100,2):
        if pure(a,b,2): systems.append((a,b,2,'odd'))
for h in range(2,11):
    for A in range(1,16):
        for B in range(1,41):
            a,b=h*A,h*B
            if pure(a,b,h): systems.append((a,b,h,'shared'))
        # impure ones are skipped; count them for the record
nimp=sum(1 for h in range(2,11) for A in range(1,16) for B in range(1,41) if not pure(h*A,h*B,h))
N0=int(sys.argv[1])
rows=[]; viol=[]; ncyc=0
for (a,b,h,br) in systems:
    A,B=(a,b) if br=='odd' else (a//h,b//h)
    st=[n for n in range(1,N0+1)]+[-n for n in range(1,N0+1)]
    if br=='odd': st=[n for n in st if n%2]
    for cyc in cycles(A,B,h,st):
        t=len(cyc); K=0
        for x in cyc: K+=vh(A*x+B,h)[1]
        k=K if br=='odd' else t+K
        lhs=h**K*math.prod(cyc); rhs=math.prod(A*x+B for x in cyc)
        ok_id = lhs==rhs
        if all(x>0 for x in cyc):
            sign='+'; m=min(cyc)
            low = A**t < h**K
            up  = h**K*m**t <= (A*m+B)**t
            up_orig = h**k*m**t <= (a*m+b)**t and a**t < h**k
            eq = h**K*m**t == (A*m+B)**t
        else:
            sign='-'; m=min(abs(x) for x in cyc)
            low = h**K < A**t
            up  = h**K*m**t >= (A*m-B)**t
            up_orig = h**k*m**t >= (a*m-b)**t and h**k < a**t
            eq = h**K*m**t == (A*m-B)**t
        ok = ok_id and low and up and up_orig
        ncyc+=1
        rows.append(dict(a=a,b=b,h=h,branch=br,A=A,B=B,sign=sign,t=t,K=K,k=k,min_abs=m,identity=ok_id,lower=low,upper=up,original_form=up_orig,upper_equality=eq))
        if not ok: viol.append(rows[-1])
with open('window_check_cycles.csv','w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(rows[0])); w.writeheader(); w.writerows(rows)
import collections
print("pure systems:",len(systems)," (odd branch h=2:",sum(s[3]=='odd' for s in systems),", shared branch:",sum(s[3]=='shared' for s in systems),"); impure skipped in shared grid:",nimp)
print("systems by h:",dict(collections.Counter(s[2] for s in systems)))
print("cycles checked:",ncyc," positive:",sum(r['sign']=='+' for r in rows)," negative:",sum(r['sign']=='-' for r in rows))
print("cycles by h:",dict(collections.Counter(r['h'] for r in rows)))
print("violations:",len(viol), viol[:5])
print("upper bound reached with equality:",sum(r['upper_equality'] for r in rows), [ (r['a'],r['b'],r['h'],r['t'],r['min_abs']) for r in rows if r['upper_equality']][:8])
print("longest cycle t:",max(r['t'] for r in rows))
