#!/usr/bin/env python3
# Claude Science — the python cells of one conversation, exported 2027-01-02 15:18 UTC
# assembled by Claude Science from its record of each cell (the cell's code as read back after it ran) — the code that RAN, nothing re-derived but for ACCOUNT-ID-REMOVED, which stands for an account's folder in a path, and for a cell marked kept, which stands indented inside try/except and ends with the statement that failed; run it top to bottom in one interpreter

# ── cell 1 · run_cta2gc85gx5k7mrbv621eymfqh · succeeded ─────────────────────────────────────────────
from fractions import Fraction as Fr
import math, itertools
# Theorem 3 (Collatz)
A=B=1; rej=[]; first2=None
us=[]; j=1
while len(us)<700: us+= [6*j-1,6*j+1]; j+=1
for t in range(1,651):
    u=us[t-1]; A*=3*u+1; B*=3*u
    k0=(3**t).bit_length()
    if 2**k0*B>3**t*A: rej.append(t)
    if first2 is None and A>=2*B: first2=t
print('Thm3', first2, len(rej), rej[-1])
# Prop 4 brute force t<=7
def C(a,Q):
    t=len(Q); s=0; c=0
    for j in range(t): c+=a**(t-1-j)*2**s; s+=Q[j]
    return c
def comps(k,t):
    for cut in itertools.combinations(range(1,k),t-1):
        p=(0,)+cut+(k,); yield tuple(p[i+1]-p[i] for i in range(t))
bad=0;n=0
for t in range(2,8):
    for k in range(math.floor(t*math.log2(3))+1,2*t+1):
        Cs=sum(3**(t-1-j)*2**((j*k)//t) for j in range(t))
        best=max(min(C(3,Q[i:]+Q[:i]) for i in range(t)) for Q in comps(k,t))
        n+=1; bad+= best!=Cs
print('Prop4 pairs',n,'mismatch',bad)
# R_t law for SPM: ln R_t vs (b r/(2a^2)) ln t
def adm(r,b,cnt):
    a=2**r-1; res={(b*pow(2,j,a))%a for j in range(r)}
    lifts=sorted(v if v%2 else v+a for v in res); out=[];h=0
    while len(out)<cnt+r+1: out+=[u+2*a*h for u in lifts]; h+=1
    return sorted(x for x in out if x!=b)[:cnt]
for (r,b) in [(2,1),(9,165),(8,73),(3,5)]:
    a=2**r-1; u=adm(r,b,200000); lr=0; pts={}
    for i,x in enumerate(u,1):
        lr+=math.log1p(b/(a*x))
        if i in (1000,10000,100000,200000): pts[i]=lr
    slope=(pts[200000]-pts[1000])/(math.log(200000)-math.log(1000))
    print('r,b',r,b,'slope',round(slope,6),'pred',round(b*r/(2*a*a),6))

# ── cell 2 · run_hwc0ewa1fkr3j9b7y7w2015xhm · succeeded ─────────────────────────────────────────────
a,b,r=511,165,9
wins={1:(355,365),2:(710,720),3:(1064,1075),4:(1419,1430),5:(1773,1785),6:(2128,2140),7:(2482,2495),8:(2837,2849),9:(3191,3204),10:(3546,3559)}
Z={1:781,2:781,3:2911,4:1730,5:6416,6:2911,7:13264,8:4419,9:32603,10:6416}
for d,(t0,t1) in wins.items():
    best=0
    for t in range(t0,t1+1):
        k=r*t-d; D=2**k-a**t
        if D<=0: continue
        Cs=sum(a**(t-1-j)*2**((j*k)//t) for j in range(t))
        best=max(best,b*Cs//D)
    print(d, Z[d]*b, best, round(Z[d]*b/best,3))

# ── cell 3 · run_qjs7ts9egskg5v7fj28ca825df · succeeded ─────────────────────────────────────────────
bad=0;n=0
for a,r in [(7,3),(15,4)]:
    for t in range(2,7):
        lo=math.floor(t*math.log2(a))+1
        for k in range(lo, r*t+3):
            Cs=sum(a**(t-1-j)*2**((j*k)//t) for j in range(t))
            best=max(min(C(a,Q[i:]+Q[:i]) for i in range(t)) for Q in comps(k,t))
            n+=1; bad+= best!=Cs
print(n,bad)

# ── added by Claude Science, not run in the chat ──
# These cells ran in separate Python sessions. Each __variables__ call simulates a session switch by saving, clearing or restoring variables (keep and back are cell numbers).
# If you re-run this file, the working directory, global random seeds, open figures and library settings will still carry over between cells.
def __variables__(keep, names, back, saved={}):
    now = __import__("sys")._getframe(1).f_locals
    if keep:
        saved[keep] = {**now}
    for n in names.split():
        now.pop(n, None)
    now.update({**saved.pop(back, {}), **now})

# ── A separate Python from here: the variables above aren't in it ──
__variables__(keep=0, names="a i lo rej t u x", back=0)

# ── cell 4 · run_7g3yzq34h0dz83vang8aqkxqr5 · succeeded ─────────────────────────────────────────────
import numpy as np, math
from fractions import Fraction as Fr
T=11_700_000
i=np.arange(1,T+1,dtype=np.int64)
u=np.where(i%2==1, 6*((i+1)//2)-1, 6*(i//2)+1).astype(np.float64)
terms=np.log1p(1.0/(3.0*u))/math.log(2)
# compensated cumulative sum via chunking with math.fsum at chunk ends
G=np.cumsum(terms)
# correct drift: exact-ish fsum at checkpoints
chk=math.fsum(terms.tolist()); print('drift at end', G[-1]-chk)
alpha=math.log2(3)
t=i.astype(np.float64)
base=t*(1+alpha)      # layers L with L-base in (0,log2 6]
lo=base+G; hi=base+math.log2(6)
# rejected layer exists iff floor(hi) > lo  (integer L with lo < L <= hi)
Lcand=np.floor(hi)
rej=Lcand>lo
idx=np.nonzero(rej)[0]
last=idx[-1]
print('last t with a rejected layer', last+1, 'L', int(Lcand[last]), 'margin', Lcand[last]-lo[last], hi[last]-Lcand[last])
cross6=np.argmax(G>=math.log2(6)); print('G>=log2 6 first at t', cross6+1)
# small check vs table
for L in (1342,1343,1344,1345):
    # best t: largest t with 2^(L-t)>3^t
    tt=max(x for x in range(1,L) if 2**(L-x)>3**x)
    X=Fr(2**(L-tt),3**tt)
    R=Fr(1)
    for x in u[:tt]: R*=Fr(3*int(x)+1,3*int(x))
    print(L,tt,L-tt,'reject' if X>R else 'pass')

# ── cell 5 · run_wrvfm3h1sm3yjapyzy4p43agz5 · failed — kept as far as the statement that failed in the chat, since later cells may use what it set before that; a re-run prints its error and goes on ──
try:
    import numpy as np, math
    T=11_470_000
    i=np.arange(1,T+1,dtype=np.int64)
    u=np.where(i%2==1, 6*((i+1)//2)-1, 6*(i//2)+1).astype(np.float64)
    G=np.cumsum(np.log1p(1.0/(3.0*u))/math.log(2))
    from mpmath import mp, mpf, log
except Exception:
    __import__("builtins").print("cell 5 failed; going on:", __import__("builtins").ascii(__import__("sys").exc_info()[1]))

# ── cell 6 · run_88mpy9p0c34ey4s6wr5b3pz6f8 · succeeded ─────────────────────────────────────────────
from decimal import Decimal, getcontext
getcontext().prec=50
ln3=Decimal(3).ln(); ln2=Decimal(2).ln(); a=ln3/ln2
t=i.astype(np.float64); base=t*(1+float(a))
lo=base+G; hi=base+math.log2(6); Lc=np.floor(hi)
s=slice(11449815, 11461397)
print('min pass margin after last', float(np.min(lo[s]-Lc[s])))
tt=11449815; L=29597345
print('L - t(1+a) =', L-tt*(1+a), ' G =', repr(G[tt-1]))

# ── cell 7 · run_q1hq1jzv3dayfq8jna641vrw1y · cancelled — left out: it did not succeed, so a re-run skips it ──

# ── cell 8 · run_k7j8yhvbxhx604ks9v07eass8p · cancelled — left out: it did not succeed, so a re-run skips it ──

# ── A separate Python from here: the variables above aren't in it ──
__variables__(keep=0, names="A B D G L None R T a b d i j k last n r s t tt u x", back=0)

# ── cell 9 · run_xt3esg3aa5qkrt13e8wfmgyz3d · succeeded ─────────────────────────────────────────────

from math import gcd
def primes(n):
    s=bytearray([1])*(n+1); s[0]=s[1]=0
    for i in range(2,int(n**.5)+1):
        if s[i]: s[i*i::i]=bytearray(len(s[i*i::i]))
    return [i for i in range(3,n+1) if s[i]]
PR=primes(300)
ORD={}; LOG={}
for p in PR:
    x,o,lg=1,0,{}
    while True:
        lg[x]=o; x=x*2%p; o+=1
        if x==1: break
    ORD[p]=o; LOG[p]=lg
bad1=bad2=c1=c2=0
for a in [3,7,15,31,63,127,255,511,8191]:
    plist=[(p,ORD[p],LOG[p][a%p]) for p in PR if a%p and (a%p) in LOG[p]]
    for L in range(2,200):
        ts=[t for t in range(1,L) if 2**(L-t)>a**t]
        Ds={t:2**(L-t)-a**t for t in ts}
        for t in ts:
            D=Ds[t]
            if t+1 in Ds:
                D2=Ds[t+1]; c1+=1
                if D!=2*D2+(2*a-1)*a**t or gcd(D,D2)!=gcd(2*a-1,D2): bad1+=1
            for p,o,s in plist:
                c2+=1
                if (D%p==0)!=((L-(s+1)*t)%o==0): bad2+=1
print(f"adjacent-D law: {c1} neighbour pairs, {bad1} failures; residue law: {c2} (pair,prime) cases, {bad2} failures")
# all-or-nothing primes p | 2a-1
for a,r in [(3,2),(7,3),(511,9),(8191,13)]:
    m=2*a-1; fs=[p for p in PR if m%p==0]
    print(a, "2a-1 =",m, "small prime factors",fs, "orders",[ORD[p] for p in fs])

# ── cell 10 · run_96j5nqt9z9925vsb7bwqb2ft1q · failed — kept as far as the statement that failed in the chat, since later cells may use what it set before that; a re-run prints its error and goes on ──
try:

    import math, sympy
except Exception:
    __import__("builtins").print("cell 10 failed; going on:", __import__("builtins").ascii(__import__("sys").exc_info()[1]))

# ── cell 11 · run_6qbtkrsc7t6eytyfa4qyf1hp3c · succeeded ────────────────────────────────────────────

import math
from collections import Counter
def order2(p):
    x,o=2%p,1
    while x!=1: x=x*2%p; o+=1
    return o
def isprime(n): return n>1 and all(n%q for q in range(2,int(n**.5)+1))
for m in (1021,16381): print(m,"prime" if isprime(m) else "composite","ord2 =",order2(m))
def states_spm(a,b,r,n):
    lifts=[(b<<j)%a for j in range(r)]; lifts=[v if v%2 else v+a for v in lifts]
    st=sorted({u+2*a*h for u in lifts for h in range(n//r+5)}-{b})
    return st[:n]
def collatz_states(n):
    u=[];m=5
    while len(u)<n:
        if m%6 in (1,5): u.append(m)
        m+=2
    return u
def tstar(a,L):
    t=int(L/math.log2(2*a))+1
    while t>=1 and not 2**(L-t)>a**t: t-=1
    while 2**(L-t-1)>a**(t+1): t+=1
    return t
def scan(a,b,u,Lmax,r):
    mu=math.log2(2*a); T=int(Lmax/mu)+3
    A=[1];B=[1];G=[0.0]
    for i in range(T):
        A.append(A[-1]*(a*u[i]+b)); B.append(B[-1]*(a*u[i])); G.append(G[-1]+math.log2(1+b/(a*u[i])))
    multi=nottop=mism=0; surv=[]; lastrej=None
    for L in range(r+2,Lmax+1):
        ts=tstar(a,L)
        if ts<1: continue
        passing=[t for t in range(max(1,ts-3),ts+1) if (2**(L-t))*B[t] <= (a**t)*A[t] and (r+1)*t-L>=1]
        if len(passing)>1: multi+=1
        if passing and passing!=[ts]: nottop+=1
        crit=(L-ts*mu<=G[ts]) and ((r+1)*ts-L>=1)
        if crit!=bool(passing): mism+=1
        if passing: surv.append((L,ts,(r+1)*ts-L))
        elif (r+1)*ts-L>=1: lastrej=L
    return dict(multi=multi,nottop=nottop,mism=mism,surv=surv,lastrej=lastrej,G=G)
R={}
for name,a,b,r,Lmax,u in [("511n+165",511,165,9,40000,states_spm(511,165,9,5000)),
                          ("8191n+129",8191,129,13,80000,states_spm(8191,129,13,7000)),
                          ("3n+1",3,1,2,20000,collatz_states(9000))]:
    res=scan(a,b,u,Lmax,r); R[name]=res; S=res['surv']
    c=Counter(s[2] for s in S)
    print(f"\n{name} layers up to {Lmax}: >1 passing pair in a layer: {res['multi']}; passing pair not the top pair: {res['nottop']}; criterion mismatches: {res['mism']}")
    print(f"  surviving layers: {len(S)}; first {S[:3]}; last {S[-2:]}")
    print(f"  per-deficit counts d=1..12: {[c[d] for d in range(1,13)]}")
    mu=math.log2(2*a); tt=int(Lmax/mu)
    print(f"  G(t*) at top layer: {res['G'][tt]:.6g}, mu={mu:.6f}, predicted surviving share {res['G'][tt]/mu:.5f}, observed share in last 10%: {sum(1 for s in S if s[0]>0.9*Lmax)/(0.1*Lmax):.5f}")

# ── cell 12 · run_js4fhj35k8te4zresd5mvpmseb · succeeded ────────────────────────────────────────────

import os
os.makedirs('layer_view',exist_ok=True)
for name,res in R.items():
    fn='layer_view/surviving_layers_'+name.replace('+','p')+'.csv'
    with open(fn,'w') as f:
        f.write('L,t_top,k,deficit_d\n')
        for L,t,d in res['surv']: f.write(f'{L},{t},{L-t},{d}\n')
    print(fn,len(res['surv']),'last fully rejected layer in range:',res['lastrej'])

