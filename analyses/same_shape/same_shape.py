#!/usr/bin/env python3
# Claude Science — the python cells of one conversation, exported 2027-01-02 19:23 UTC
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

# ── A separate Python from here: the variables above aren't in it ──
__variables__(keep=0, names="C D D2 L a b bad base best c c2 d f fs i j k last m n name p primes r s t x", back=0)

# ── cell 13 · run_pcks6mdk5q17eqw0n0a0sfsvfj · succeeded ────────────────────────────────────────────

import pandas as pd, numpy as np, math
base='/mnt/project-files/analyses/spm_layer_numerator/'
fs={'3':'collatz_L5_44.csv','7':'a7_L4_46.csv','15':'a15_L5_52.csv','31':'a31_L6_58.csv'}
out=[]
for a,f in fs.items():
    df=pd.read_csv(base+f); a=int(a); r=int(math.log2(a+1))
    df=df[df.middle_words>0].copy()
    df['d']=(r+1)*df.t-df.L
    df['log2W']=np.log2(df.middle_words)
    df['demand_minus_supply']=df.log2D-df.log2_maxgcd.clip(lower=0)   # = log2 beta_min
    df['log2_beta_min']=np.log2(df.beta_min)
    # top pair of each layer
    top=df.loc[df.groupby('L').t.idxmax()]
    print(f"\n=== a={a} (r={r}) ===  pairs in middle channel: {len(df)}")
    print(" pairs whose best word has beta_min<=255:",(df.beta_min<=255).sum(),
          "; last layer with such a pair:", df[df.beta_min<=255].L.max())
    # along each layer: is beta_min monotone? correlation of log2 beta_min with log2 D
    c=np.corrcoef(df.log2D, df.log2_beta_min)[0,1]
    print(f" corr(log2 D, log2 beta_min) = {c:.3f}; mean absorbed bits = {df.log2_maxgcd.clip(lower=0).mean():.2f}, max absorbed bits = {df.log2_maxgcd.max():.2f}")
    # fit absorbed bits vs log2 words
    m=np.polyfit(df.log2W, df.log2_maxgcd.clip(lower=0),1)
    print(f" fit absorbed_bits ~ {m[0]:.3f}*log2(words) + {m[1]:.2f}")
    # layers in the last part: top pair table
    t2=top[top.L>=top.L.max()-8][['L','t','k','d','log2D','middle_words','log2_maxgcd','beta_min','b_served']]
    print(t2.to_string(index=False))
    # fraction of middle pairs where supply (log2 W) < demand(log2 D - 8)
    df['W_over_D_over_256']=df.log2W-(df.log2D-8)
    print(" pairs where words < D/256 (expected hits below 1 even for b=255):",(df.W_over_D_over_256<0).sum(),"of",len(df))
    out.append(df.assign(a=a))
allp=pd.concat(out); allp.to_csv(base+'all_pairs_summary.csv',index=False)

# ── cell 14 · run_yy17x0skw8zz860r56bjtsx2x0 · succeeded ────────────────────────────────────────────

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
                # k-move: raise last letter -> same C
                if C(a,Q[:-1]+(q+1,))!=c: bad+=1
                Dk=2**(k+1)-a**t
                if D>0 and gcd(D,Dk)!=1: bad+=1
                # t-move (t+1,k): split last letter q into (x,q-x)
                for x in range(1,q):
                    c2=C(a,Q[:-1]+(x,q-x)); n+=1
                    if c2!=a*c+2**(s_last+x) or gcd(c,c2)!=1: bad+=1
                    D2=2**k-a**(t+1)
                    if D2>0 and D>0:
                        g=gcd(c2,D2)
                        if gcd(g,c)!=1: carried+=1
                # layer move (t+1,k-1): split q into (x,q-1-x)
                for x in range(1,q-1):
                    c3=C(a,Q[:-1]+(x,q-1-x)); n+=1
                    if c3!=a*c+2**(s_last+x) or gcd(c,c3)!=1: bad+=1
                    D3=2**(k-1)-a**(t+1)
                    if D3>0 and D>0:
                        g=gcd(c3,D3)
                        if gcd(g,gcd(c,D))!=1: carried+=1
print("move checks:",n,"failures:",bad,"absorbed primes carried over:",carried)
import math
for name,x in [("3n+1",1/math.log2(6)*1),]: pass
H=lambda p:-p*math.log2(p)-(1-p)*math.log2(1-p)
for a in (3,7,15,31,511,8191):
    # near the ray k/t ~ log2 a  -> t/k = 1/log2 a
    p=1/math.log2(a); print(a, "t/k near ray =",round(p,4)," H =",round(H(p),4))

# ── cell 15 · run_y3705rtkdp3nsfc01rehkjvpr4 · succeeded ────────────────────────────────────────────

import pandas as pd
df=pd.read_csv('/mnt/project-files/analyses/spm_layer_numerator/all_pairs_summary.csv')
full={3:'collatz_L5_44.csv',7:'a7_L4_46.csv',15:'a15_L5_52.csv',31:'a31_L6_58.csv'}
for a,f in full.items():
    raw=pd.read_csv('/mnt/project-files/analyses/spm_layer_numerator/'+f)
    raw=raw[raw.log2D>0]
    tops=raw.groupby('L').t.max()
    s=df[(df.a==a)&(df.beta_min<=255)]
    istop=s.apply(lambda r: r.t==tops[r.L],axis=1)
    print(a,"keep-up pairs",len(s),"top pairs",int(istop.sum()),"deficits",sorted(s.d.unique()))

# ── cell 16 · run_0mvn18z496b70m8cqgz5mp6bcc · cancelled — left out: it did not succeed, so a re-run skips it ──

# ── A separate Python from here: the variables above aren't in it ──
__variables__(keep=0, names="C D L Lmax None R S a b c c1 d df f g idx j k last m n name out p q r res s t words x", back=0)

# ── cell 17 · run_1fjs6bbtnb7svdzqb1pf7yn4dv · succeeded ────────────────────────────────────────────

def v2(x): return (x&-x).bit_length()-1
def cycles(a,b,N,maxsteps=3000):
    cyc=set()
    for n0 in range(1,N,2):
        n=n0; steps=0
        while steps<maxsteps:
            x=a*n+b; n=x>>v2(x); steps+=1
            if n<n0: break
            if n==n0:
                m=n0;t=k=0
                while True:
                    x=a*m+b; e=v2(x); m=x>>e; t+=1;k+=e
                    if m==n0: break
                cyc.add((n0,t,k)); break
    return sorted(cyc,key=lambda c:c[1]+c[2])
c17=cycles(3,17,200000); print("3n+17 cycles (min,t,k,L):",[(m,t,k,t+k) for m,t,k in c17])
c1=cycles(3,1,20000); print("3n+1:",[(m,t,k,t+k) for m,t,k in c1])

# ── cell 18 · run_p5xs3a58gcm16s4gx3swqzq6rm · succeeded ────────────────────────────────────────────

import numpy as np, math, random, json
from math import gcd
def is_prime(n):
    if n<2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37):
        if n%p==0: return n==p
    d=n-1;s=0
    while d%2==0: d//=2;s+=1
    for a_ in (2,3,5,7,11,13,17,19,23,29,31,37):
        x=pow(a_,d,n)
        if x in (1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
def rho(n):
    if n%2==0: return 2
    while True:
        c=random.randrange(1,n); f=lambda x:(x*x+c)%n
        x=y=random.randrange(2,n); d=1
        while d==1: x=f(x); y=f(f(y)); d=gcd(abs(x-y),n)
        if d!=n: return d
def factor(n,out=None):
    out={} if out is None else out
    for p in range(2,2000):
        while n%p==0: out[p]=out.get(p,0)+1; n//=p
    if n==1: return out
    st=[n]
    while st:
        m=st.pop()
        if m==1: continue
        if is_prime(m): out[m]=out.get(m,0)+1; continue
        d=rho(m); st+= [d, m//d]
    return out
def reach0(a,t,k,q):
    """is C = sum a^(t-1-j) 2^(s_j) == 0 mod q reachable, 0=s_0<...<s_{t-1}<=k-1"""
    idx=(a*np.arange(q))%q
    R=np.zeros((k,q),dtype=bool); R[0,1%q]=True
    p2=[pow(2,s,q) for s in range(k)]
    for m in range(1,t):
        U=np.logical_or.accumulate(R,axis=0)      # U[s] = OR_{s'<=s} R[s']
        N=np.zeros_like(R)
        for s in range(1,k):
            src=U[s-1]
            if not src.any(): continue
            tmp=np.zeros(q,dtype=bool); tmp[idx]=src
            N[s]=np.roll(tmp,p2[s])
        R=N
    return bool(R[:, 0].any())
QMAX=60000
def study(a,b,Lmin,Lmax,r):
    res=[]
    for L in range(Lmin,Lmax+1):
        for t in range(1,L):
            k=L-t
            if 2**k<=a**t: continue
            D=2**k-a**t; breq=D//gcd(D,b)
            f=factor(breq) if breq>1 else {}
            # denominator rotation law check for each prime p of D (p not dividing 2a)
            rot_ok=all( (pow(2*a,t,p)==pow(2,L,p)) for p in f )
            small={p:e for p,e in f.items() if p**e<=QMAX}
            big=[p for p in f if p**f[p]>QMAX]
            indiv=all(reach0(a,t,k,p**e) for p,e in small.items())
            prod=1
            for p,e in small.items(): prod*=p**e
            joint = reach0(a,t,k,prod) if 1<prod<=QMAX else None
            res.append(dict(L=L,t=t,k=k,d=(r+1)*t-L,breq=breq,nprimes=len(f),rot_ok=rot_ok,
                            small=len(small),big=len(big),indiv=indiv,joint=joint,full_tested=(len(big)==0)))
    return res
import time
T0=time.time()
S={}
S['3n+17']=study(3,17,3,62,2); print('3n+17 done',round(time.time()-T0))
S['3n+1']=study(3,1,3,56,2); print('3n+1 done',round(time.time()-T0))
S['7n+5']=study(7,5,4,56,3); print('7n+5 done',round(time.time()-T0))
json.dump(S,open('prime_demand_study.json','w'))

# ── cell 19 · run_swb0zd08fjaqtmenydma1sxzv4 · succeeded ────────────────────────────────────────────

import pandas as pd
Lstar={'3n+17':49,'3n+1':3,'7n+5':42}
for name,rows in S.items():
    df=pd.DataFrame(rows); Ls=Lstar[name]
    print(f"\n== {name} (last fertile layer in range {Ls}); pairs with D>0: {len(df)}; rotation-law failures: {(~df.rot_ok).sum()}")
    for lab,part in [('L<=L*',df[df.L<=Ls]),('L>L*',df[df.L>Ls])]:
        if len(part)==0: continue
        ft=part[part.full_tested & (part.breq<=QMAX)]
        print(f"  {lab}: pairs {len(part)}; every small prime power met singly: {part.indiv.sum()} ({part.indiv.mean():.2%}); "
              f"pairs with a prime >{QMAX}: {(part.big>0).sum()}")
        print(f"     fully testable pairs (beta_req<={QMAX}): {len(ft)}; singly met: {ft.indiv.sum()}; jointly met (= fertile): {ft.joint.fillna(True).sum() if len(ft) else 0}")
        fails=part[~part.indiv]
        if len(fails): print("     pairs failing for a single prime (L,t,k,d,beta_req):",fails[['L','t','k','d','breq']].head(8).values.tolist())
        jm=ft[(ft.joint==True)]
        if len(jm): print("     jointly met pairs:",jm[['L','t','k','d','breq']].values.tolist()[:12])

# ── cell 20 · run_sv97w4yyq1nc6k81y0jbxa04zf · succeeded ────────────────────────────────────────────

for name,rows in S.items():
    df=pd.DataFrame(rows); Ls=Lstar[name]; post=df[df.L>Ls]
    j=post[post.joint.notna()]
    print(name,"after L*: pairs with small-part product in (1,60000]:",len(j),
          "singly all met:",int(j.indiv.sum()),"jointly met:",int((j.joint==True).sum()),
          "| single-prime failures with t<=4:",int(((~post.indiv)&(post.t<=4)).sum()),"of",int((~post.indiv).sum()),
          "| t>=8 pairs:",int((post.t>=8).sum()),"of which singly all met:",int(post[post.t>=8].indiv.sum()))

# ── cell 21 · run_a6f99akmgpwvbs5awqffp62bvr · succeeded ────────────────────────────────────────────

from math import comb
def lp_vs_W(a,b,rows):
    out=[]
    for r in rows:
        t,k=r['t'],r['k']; D=2**k-a**t; breq=D//gcd(D,b)
        f=factor(breq) if breq>1 else {}
        P=max([p**e for p,e in f.items()],default=1)
        W=comb(k-1,t-1)
        out.append((r['L'],t,k,math.log2(P) if P>1 else 0, math.log2(W), P>W))
    return pd.DataFrame(out,columns=['L','t','k','log2P','log2W','P_gt_W'])
for name,(a,b) in {'3n+17':(3,17),'3n+1':(3,1),'7n+5':(7,5)}.items():
    d=lp_vs_W(a,b,S[name]); Ls=Lstar[name]
    for lab,part in [('<=L*',d[d.L<=Ls]),('>L*',d[d.L>Ls])]:
        if len(part): print(name,lab,"pairs",len(part),"largest demanded prime power exceeds the number of words:",int(part.P_gt_W.sum()),f"({part.P_gt_W.mean():.1%})",
                            "| among t>=8:",int(part[part.t>=8].P_gt_W.sum()),"of",int((part.t>=8).sum()))
    # the fertile L=49 pair
    if name=='3n+17': print(d[(d.L==49)&(d.t==18)])

# ── cell 22 · run_cm0g915swkgk4wtfkyag8mfchh · failed — kept as far as the statement that failed in the chat, since later cells may use what it set before that; a re-run prints its error and goes on ──
try:

    def expected(a,b,Lmax):
        E=[]
        for L in range(3,Lmax+1):
            s=0.0
            for t in range(1,L):
                k=L-t
                if 2**k<=a**t: continue
                D=2**k-a**t; breq=D//gcd(D,b)
                s+=comb(k-1,t-1)/(t*breq)
            E.append((L,s))
        return pd.DataFrame(E,columns=['L','E'])
    for name,(a,b,Lm) in {'3n+17':(3,17,400),'3n+1':(3,1,400),'7n+5':(7,5,400)}.items():
        e=expected(a,b,Lm); e['tail']=e.E[::-1].cumsum()[::-1]
        Ls=Lstar[name]
        print(name, "E at L* =",round(float(e[e.L==Ls].E.iloc[0]),4), "tail beyond L* =",round(float(e[e.L==Ls+1].tail.iloc[0]),4),
              "| tail beyond 60:",round(float(e[e.L==61].tail.iloc[0]),4),"| tail beyond 100:",round(float(e[e.L==101].tail.iloc[0]),5),
              "| E(200):",f"{float(e[e.L==200].E.iloc[0]):.2e}")
except Exception:
    __import__("builtins").print("cell 22 failed; going on:", __import__("builtins").ascii(__import__("sys").exc_info()[1]))

# ── cell 23 · run_33606wx66xxpqrmkae1nqgyr5t · succeeded ────────────────────────────────────────────

for name,(a,b,Lm) in {'3n+17':(3,17,400),'3n+1':(3,1,400),'7n+5':(7,5,400)}.items():
    e=expected(a,b,Lm); e['tl']=e['E'][::-1].cumsum()[::-1]
    Ls=Lstar[name]; g=lambda L,c: float(e.loc[e.L==L,c].iloc[0])
    print(name, "E at L* =",round(g(Ls,'E'),4), "| expected cycles beyond L* =",round(g(Ls+1,'tl'),4),
          "| beyond 60:",round(g(61,'tl'),4),"| beyond 100:",round(g(101,'tl'),5), f"| E(200) = {g(200,'E'):.2e}")

# ── A separate Python from here: the variables above aren't in it ──
__variables__(keep=0, names="C D D2 G L Lmax Ls Lstar None Q T a allp b bad best c d e expected f factor g is_prime j k lab last m n name o out p part primes q r res rho rows s study t top tstar v2 words x", back=0)

# ── cell 24 · run_n9hdbm8cpgg9mwm6scdbenf7wx · succeeded ────────────────────────────────────────────

import math, random, time
from math import gcd
def is_prime(n):
    if n<2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37):
        if n%p==0: return n==p
    d=n-1;s=0
    while d%2==0: d//=2;s+=1
    for a_ in (2,3,5,7,11,13,17,19,23,29,31,37):
        x=pow(a_,d,n)
        if x in (1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
def rho(n):
    if n%2==0: return 2
    while True:
        c=random.randrange(1,n); y=random.randrange(2,n); m=128; g=r=q=1
        while g==1:
            x=y
            for _ in range(r): y=(y*y+c)%n
            k=0
            while k<r and g==1:
                ys=y
                for _ in range(min(m,r-k)):
                    y=(y*y+c)%n; q=q*abs(x-y)%n
                g=gcd(q,n); k+=m
            r*=2
        if g==n:
            while True:
                ys=(ys*ys+c)%n; g=gcd(abs(x-ys),n)
                if g>1: break
        if g!=n: return g
def factor(n):
    out={}
    for p in range(2,5000):
        while n%p==0: out[p]=out.get(p,0)+1; n//=p
    st=[n] if n>1 else []
    while st:
        m=st.pop()
        if m==1: continue
        if is_prime(m): out[m]=out.get(m,0)+1; continue
        d=rho(m); st+=[d,m//d]
    return out
def tstar(a,L):
    t=int(L/math.log2(2*a))+1
    while t>=1 and not 2**(L-t)>a**t: t-=1
    return t
def earliest_layer(p,a,L,Lfirst):
    """smallest L'<L with some t' (D_{L'}(t')>0) and (2a)^t' == 2^L' mod p; None if none"""
    for Lp in range(Lfirst,L):
        tp_max=tstar(a,Lp)
        tl=pow(2,Lp,p); x=1; ta=(2*a)%p
        for tp in range(1,tp_max+1):
            x=x*ta%p
            if x==tl: return (Lp,tp)
    return None
def study(a,b,Lmax,Lstar,r):
    rows=[]
    for L in range(r+2,Lmax+1):
        t=tstar(a,L)
        if t<1: continue
        k=L-t; D=2**k-a**t; breq=D//gcd(D,b)
        if breq==1: continue
        f=factor(breq); P=max(f)
        inh=earliest_layer(P,a,L,r+1)
        # share of all primes of D inherited
        ninh=sum(1 for p in f if earliest_layer(p,a,L,r+1) is not None)
        rows.append((L,t,k,P,inh,len(f),ninh))
    return rows
T=time.time(); RES={}
for name,(a,b,Lmax,Ls,r) in {'3n+17':(3,17,110,49,2),'3n+1':(3,1,110,3,2),'7n+5':(7,5,100,42,3)}.items():
    RES[name]=study(a,b,Lmax,Ls,r)
    rows=RES[name]
    for lab,part in [('L<=L*',[x for x in rows if x[0]<=Ls]),('L>L*',[x for x in rows if x[0]>Ls])]:
        if not part: continue
        nP=sum(1 for x in part if x[4] is not None)
        allp=sum(x[5] for x in part); inh=sum(x[6] for x in part)
        print(f"{name} {lab}: top pairs {len(part)}; largest prime already demanded in an earlier layer: {nP}; all primes of D inherited: {inh}/{allp}")
    print("  elapsed",round(time.time()-T))

# ── cell 25 · run_qmb28d0bgazwxd4vss3ksk09dw · succeeded ────────────────────────────────────────────

for name,Lf in [('3n+17',[9,49]),('7n+5',[8,42])]:
    for x in RES[name]:
        if x[0] in Lf: print(name, "L,t,k=",x[:3],"largest prime",x[3],"first earlier layer demanding it:",x[4],"| primes",x[5],"inherited",x[6])
a,b=3,17; t,k=18,31; D=2**k-a**t; print("3n+17 L=49 D =",D, factor(D))
for p in factor(D): print("  p",p,"earliest earlier layer/t:",earliest_layer(p,3,49,3))
# the cycle word and its prefix numerators
def v2(x): return (x&-x).bit_length()-1
m=23; Q=[]
while True:
    x=3*m+17; e=v2(x); m=x>>e; Q.append(e)
    if m==23: break
print(" word",Q,"t,k",len(Q),sum(Q))
C=0; s=0; pref=[]
for j,q in enumerate(Q):
    C=3*C+2**s; s+=q; pref.append(C)
print(" C =",C," bC/D =",b*C/D)
for p in factor(D):
    print("  p",p,"divides prefix numerators at j =",[j+1 for j,c in enumerate(pref) if c%p==0])

# ── cell 26 · run_rfw1xx5cpb2gwjsm0xgme41bfn · succeeded ────────────────────────────────────────────

bad=n=0
def ordp(p):
    x,o=2%p,1
    while x!=1: x=x*2%p; o+=1
    return o
for a in (3,7,15,511):
    for L in range(3,70):
        for t in range(1,L):
            k=L-t
            if 2**k<=a**t: continue
            D=2**k-a**t
            for m in range(1,25):
                D2=2**(k+m)-a**t; n+=1
                if D2!=2**m*D+(2**m-1)*a**t: bad+=1
                g=gcd(D,D2)
                if g>1:
                    for p in factor(g):
                        if m%ordp(p): bad+=1
print("layer-return law checks:",n,"failures:",bad)

# ── cell 27 · run_c5btper9hepzpe2pgzsym6b2a8 · failed — kept as far as the statement that failed in the chat, since later cells may use what it set before that; a re-run prints its error and goes on ──
try:

    import math, random, subprocess, json, time
    from math import gcd, comb
    def is_prime(n):
        if n<2: return False
        for p in (2,3,5,7,11,13,17,19,23,29,31,37):
            if n%p==0: return n==p
        d=n-1;s=0
        while d%2==0: d//=2;s+=1
        for a_ in (2,3,5,7,11,13,17,19,23,29,31,37):
            x=pow(a_,d,n)
            if x in (1,n-1): continue
            for _ in range(s-1):
                x=x*x%n
                if x==n-1: break
            else: return False
        return True
    def rho(n):
        if n%2==0: return 2
        while True:
            c=random.randrange(1,n); x=y=random.randrange(2,n); d=1
            while d==1:
                x=(x*x+c)%n; y=(y*y+c)%n; y=(y*y+c)%n; d=gcd(abs(x-y),n)
            if d!=n: return d
    def factor(n):
        out={}
        for p in range(2,5000):
            while n%p==0: out[p]=out.get(p,0)+1; n//=p
        st=[n] if n>1 else []
        while st:
            m=st.pop()
            if m==1: continue
            if is_prime(m): out[m]=out.get(m,0)+1; continue
            d=rho(m); st+=[d,m//d]
        return out
    def tstar(a,L):
        t=int(L/math.log2(2*a))+1
        while t>=1 and not 2**(L-t)>a**t: t-=1
        return t
    def earliest(p,a,L):
        for Lp in range(2,L):
            tl=pow(2,Lp,p); x=1
            for tp in range(1,tstar(a,Lp)+1):
                x=x*(2*a)%p
                if x==tl: return (Lp,tp)
        return None
    a,b=3,17
    pairs=[(L,tstar(a,L)) for L in (3,6,12,15,20,25,30,35,40,45,48,49,50,51,52,53,54,55)]+[(9,3),(9,2)]
    pairs=sorted(pairs)
    rows=[]
    T=time.time()
    for L,t in pairs:
        k=L-t; D=2**k-a**t; M=D//gcd(D,b); f=factor(M) if M>1 else {}
        ps=sorted(f)
        out=subprocess.run(['/tmp/pw',str(a),str(b),str(t),str(k)]+[str(p**f[p]) for p in ps],capture_output=True,text=True).stdout
        W=int(out.split('W=')[1].split()[0]); hits=int(out.split('hits=')[1].split()[0])
        resid=int(out.split('residual=')[1].split()[0])
        cnts=dict((int(x.split(':')[0]),int(x.split(':')[1])) for x in out.split('counts=')[1].split()[0].split(';') if x)
        prim=[]
        for p in ps:
            q=p**f[p]; e=earliest(p,a,L)
            prim.append(dict(p=p,e=f[p],first=e,words=cnts[q],expected=W/q))
        rows.append(dict(L=L,t=t,k=k,D=D,M=M,W=W,hits=hits,residual=resid,primes=prim))
        print(f"L={L} (t,k)=({t},{k}) D={D} demand={M} words={W} cycle-words={hits} residual at best word={resid}  [{round(time.time()-T)}s]")
        for pr in prim:
            src='new' if pr['first'] is None else f"inherited from L={pr['first'][0]} (t={pr['first'][1]})"
            print(f"    p={pr['p']}^{pr['e']}: {src}; words absorbing it {pr['words']} (random count {pr['expected']:.1f})")
except Exception:
    __import__("builtins").print("cell 27 failed; going on:", __import__("builtins").ascii(__import__("sys").exc_info()[1]))

# ── cell 28 · run_17q14bb47eq8p13z7tsy8x8mv0 · succeeded ────────────────────────────────────────────

rows=[]; T=time.time()
for L,t in pairs:
    k=L-t; D=2**k-a**t; M=D//gcd(D,b); f=factor(M) if M>1 else {}
    ps=sorted(f)
    out=subprocess.run(['/tmp/pw',str(a),str(b),str(t),str(k)]+[str(p**f[p]) for p in ps],capture_output=True,text=True).stdout
    W=int(out.split('W=')[1].split()[0]); hits=int(out.split('hits=')[1].split()[0])
    resid=int(out.split('residual=')[1].split()[0])
    cpart=out.split('counts=')[1].split(' bestword')[0]
    cnts=dict((int(x.split(':')[0]),int(x.split(':')[1])) for x in cpart.split(';') if x.strip())
    best=out.split('bestword=')[1].strip()
    prim=[]
    for p in ps:
        q=p**f[p]; e=earliest(p,a,L)
        prim.append(dict(p=p,e=f[p],first=e,words=cnts[q],expected=W/q))
    rows.append(dict(L=L,t=t,k=k,D=D,M=M,W=W,hits=hits,residual=resid,best=best,primes=prim))
    print(f"L={L} (t,k)=({t},{k}) D={D} demand={M} words={W} cycle-words={hits} residual at best word={resid}  [{round(time.time()-T)}s]",flush=True)
    for pr in prim:
        src='new' if pr['first'] is None else f"inherited from L={pr['first'][0]} (t={pr['first'][1]})"
        print(f"    p={pr['p']}^{pr['e']}: {src}; words absorbing it {pr['words']} (random count {pr['expected']:.1f})",flush=True)
json.dump(rows,open('walk_3n17.json','w'),default=str)

# ── cell 29 · run_29cng3hq6b0qpsnz0egby077nj · succeeded ────────────────────────────────────────────

import os
try:  # load Claude Science's figure helpers
    exec(open(os.environ["CS_PLUGINS"] + "/claude-science/skills/sci-core-figure-style/kernel.py", "rb").read())
except (KeyError, OSError):
    print("figure helpers not loaded")
    apply_figure_style = set_frame = panel_letter = goodness_arrow = check_figure = render_check = panel_crops = lambda *a, **k: {}
import matplotlib.pyplot as plt, numpy as np, math
apply_figure_style(sizes=(9,8,7), grid=True)
top=[r for r in rows if not (r['L']==9 and r['t']==2)]
L=np.array([r['L'] for r in top]); dem=np.array([math.log2(r['M']) if r['M']>1 else 0 for r in top])
sup=np.array([math.log2(r['W']) for r in top]); res=np.array([math.log2(r['residual']) for r in top])
for r in top: print(r['L'], round(math.log2(r['M']) if r['M']>1 else 0,2), round(math.log2(r['W']),2), r['residual'])
fig,ax=plt.subplots(figsize=(7.2,3.0),layout="constrained")
ax.plot(L,dem,'-o',color='#B2182B',ms=4,lw=1.5,label='demand: $\\log_2$ of $D/\\gcd(D,17)$')
ax.plot(L,sup,'-s',color='#2166AC',ms=4,lw=1.5,label='supply: $\\log_2$ of the number of words')
ax.plot(L,res,'^',color='#333333',ms=5,ls='none',label='left over at the best word ($\\log_2$)')
ax.axvline(49,color='#999999',lw=0.8,ls=':',zorder=0)
ax.annotate('last cycle, $L=49$',xy=(49,0),xytext=(41.5,27),fontsize=8,arrowprops=dict(arrowstyle='-',color='#6B6B6B',lw=0.6))
ax.set_xlabel('layer $L=t+k$ (top pair $t^*$ of each layer)'); ax.set_ylabel('bits')
ax.set_title('3n+17: the numerator meets the whole demand only at layers 3 to 15 and 49')
fig.legend(loc="outside lower center",ncols=3,fontsize=7)
ax.margins(0.04)
# Shows: 3n+17 top pairs: line plot, layer across, bits up; demand, supply, residual at best word. Residual is 0 only at L=3..15 (repeats of 17) and L=49; after 49 it is 3.7 to 15 bits.
# Methods:
# 1. For each chosen layer L, take the top pair t* (largest t with 2^(L-t) > 3^t).
# 2. Demand = D/gcd(D,17), D = 2^k - 3^t; supply = all words (compositions of k into t letters), enumerated exactly in C.
# 3. For each word C = sum 3^(t-1-j) 2^(s_j); residual = demand / max gcd(C, demand) over all words.
# 4. Residual 0 bits means a word satisfies the cycle condition (at L=3..15 the repeats of the fixed point 17).
fig.savefig('/mnt/project-files/paper/figures/walk_3n17.pdf')
check_figure(fig,'/mnt/project-files/paper/figures/walk_3n17.pdf',final_width_in=7.2,min_pt=7)
plt.close(fig)

# ── cell 30 · run_ghedtak1c7dvtchf8e280nzeye · succeeded ────────────────────────────────────────────

from math import comb
gaps=[]
for Lx in range(3,201):
    t=tstar(3,Lx); k=Lx-t; D=2**k-3**t; M=D//gcd(D,17)
    g=math.log2(comb(k-1,t-1))-math.log2(M) if M>1 else float('inf')
    gaps.append((Lx,t,k,D%17==0,round(g,2)))
pos=[x for x in gaps if x[4]>=0]; print("top pairs with supply >= demand:",pos)
print("top pairs with 17|D:",[(x[0],x[4]) for x in gaps if x[3]])
print("largest gap without 17|D for L>=20:",max(x[4] for x in gaps if x[0]>=20 and not x[3]))
print("17-lattice: 17 | D_L(t) iff 6^t == 2^L mod 17; ord_17(2)=",[o for o in range(1,20) if pow(2,o,17)==1][0],"ord_17(6)=",[o for o in range(1,20) if pow(6,o,17)==1][0])

# ── cell 31 · run_4hs918g97d1zqfmwnjq06e8dcd · succeeded ────────────────────────────────────────────

apply_figure_style(sizes=(9,8,7), grid=True)
fig,(ax,bx)=plt.subplots(2,1,figsize=(7.2,5.4),layout="constrained")
ax.plot(L,dem,'-o',color='#B2182B',ms=4,lw=1.5,label='demand: $\\log_2(D/\\gcd(D,17))$')
ax.plot(L,sup,'-s',color='#2166AC',ms=4,lw=1.5,label='supply: $\\log_2$(number of words)')
ax.plot(L,res,'^',color='#333333',ms=5,ls='none',label='left over at the best word')
ax.axvline(49,color='#999999',lw=0.8,ls=':',zorder=0)
ax.text(49.6,2.0,'last cycle\n$L=49$',fontsize=8,color='#333333')
ax.set_ylabel('bits'); ax.set_xlabel('layer $L$ (top pair of the layer)')
ax.set_title('Demand, supply and what the best word leaves over, at sampled layers')
ax.legend(loc='upper left',fontsize=7,ncols=1)
ax.margins(0.04); panel_letter(ax,'a')
Lg=np.array([x[0] for x in gaps if x[0]>=6]); G=np.array([x[4] for x in gaps if x[0]>=6]); m17=np.array([x[3] for x in gaps if x[0]>=6])
bx.axhline(0,color='#6B6B6B',lw=0.8)
bx.plot(Lg[~m17],G[~m17],'o',ms=2.5,color='#2166AC',label='top pair, $17\\nmid D$')
bx.plot(Lg[m17],G[m17],'D',ms=5,color='#E08214',mec='#7F3B08',label='top pair, $17\\mid D$ (demand 4.1 bits lower)')
for Lx,gx in [(49,0.21),(119,0.46),(44,0.07)]:
    bx.annotate(f'$L={Lx}$',xy=(Lx,gx),xytext=(Lx+4,gx+1.6),fontsize=7,arrowprops=dict(arrowstyle='-',color='#6B6B6B',lw=0.6))
bx.set_xlabel('layer $L$'); bx.set_ylabel('supply $-$ demand (bits)')
bx.set_title('Supply minus demand at every top pair, $L\\leq200$')
bx.legend(loc='lower left',fontsize=7); bx.margins(0.04); panel_letter(bx,'b')
# Shows: 3n+17: (a) line plot of demand, supply, residual bits vs layer; (b) supply minus demand vs layer, 17|D marked. Gap >= 0 after L=20 only at L=44, 49, 119; 49 and 119 have 17|D.
# Methods:
# 1. For each layer L take the top pair t* (largest t with 2^(L-t) > 3^t); D = 2^k - 3^t, demand M = D/gcd(D,17).
# 2. Supply = number of words, binom(k-1, t-1); in (a) all words were enumerated exactly in C for the sampled layers.
# 3. Residual in (a) = M / max gcd(C, M) over all words; 0 bits means a cycle word (L=3..15: repeats of the fixed point 17).
# 4. (b) uses the count only, for every layer 6..200; orange diamonds are layers whose top pair has 17 | D.
fig.savefig('/mnt/project-files/paper/figures/walk_3n17.pdf')
check_figure(fig,'/mnt/project-files/paper/figures/walk_3n17.pdf',final_width_in=7.2,min_pt=7)
plt.close(fig)

# ── cell 32 · run_y10vwq5kgt7dzbwcykz5n50g3f · succeeded ────────────────────────────────────────────

apply_figure_style(sizes=(9,8,7), grid=True)
fig,(ax,bx)=plt.subplots(2,1,figsize=(7.2,5.4),layout="constrained")
ax.plot(L,dem,'-o',color='#B2182B',ms=4,lw=1.5,label='demand: $\\log_2(D/\\gcd(D,17))$')
ax.plot(L,sup,'-s',color='#2166AC',ms=4,lw=1.5,label='supply: $\\log_2$(number of words)')
ax.plot(L,res,'^',color='#333333',ms=5,ls='none',label='left over at the best word')
ax.axvline(49,color='#999999',lw=0.8,ls=':',zorder=0)
ax.annotate('last cycle, $L=49$',xy=(49,0.3),xytext=(37.5,13.5),fontsize=8,color='#333333',arrowprops=dict(arrowstyle='-',color='#6B6B6B',lw=0.6))
ax.set_ylabel('bits'); ax.set_xlabel('layer $L$ (top pair of the layer)')
ax.set_title('Demand, supply and what the best word leaves over, at sampled layers')
ax.legend(loc='upper left',fontsize=7,ncols=1)
ax.margins(0.04); panel_letter(ax,'a')
bx.axhline(0,color='#6B6B6B',lw=0.8)
bx.plot(Lg[~m17],G[~m17],'o',ms=2.5,color='#2166AC',label='top pair, $17\\nmid D$')
bx.plot(Lg[m17],G[m17],'D',ms=5,color='#E08214',mec='#7F3B08',label='top pair, $17\\mid D$ (demand 4.1 bits lower)')
for Lx,gx,xt in [(44,0.07,(28,-2.6)),(49,0.21,(56,1.3)),(119,0.46,(126,1.3))]:
    bx.annotate(f'$L={Lx}$',xy=(Lx,gx),xytext=xt,fontsize=7,arrowprops=dict(arrowstyle='-',color='#6B6B6B',lw=0.6))
bx.set_ylim(top=2.6)
bx.set_xlabel('layer $L$'); bx.set_ylabel('supply $-$ demand (bits)')
bx.set_title('Supply minus demand at every top pair, $L\\leq200$')
bx.legend(loc='lower left',fontsize=7); bx.margins(x=0.04); panel_letter(bx,'b')
# Shows: 3n+17: (a) line plot of demand, supply, residual bits vs layer; (b) supply minus demand vs layer, 17|D marked. Gap >= 0 after L=20 only at L=44, 49, 119; 49 and 119 have 17|D.
# Methods:
# 1. For each layer L take the top pair t* (largest t with 2^(L-t) > 3^t); D = 2^k - 3^t, demand M = D/gcd(D,17).
# 2. Supply = number of words, binom(k-1, t-1); in (a) all words were enumerated exactly in C for the sampled layers.
# 3. Residual in (a) = M / max gcd(C, M) over all words; 0 bits means a cycle word (L=3..15: repeats of the fixed point 17).
# 4. (b) uses the count only, for every layer 6..200; orange diamonds are layers whose top pair has 17 | D.
# Changed: annotations moved off the data and off each other.
fig.savefig('/mnt/project-files/paper/figures/walk_3n17.pdf')
check_figure(fig,'/mnt/project-files/paper/figures/walk_3n17.pdf',final_width_in=7.2,min_pt=7)
plt.close(fig)

# ── cell 33 · run_nrxmds29sp80a004rqs2wx4b5k · succeeded ────────────────────────────────────────────

apply_figure_style(sizes=(9,8,7), grid=True)
fig,(ax,bx)=plt.subplots(2,1,figsize=(7.2,5.4),layout="constrained")
ax.plot(L,dem,'-o',color='#B2182B',ms=4,lw=1.5,label='demand: $\\log_2(D/\\gcd(D,17))$')
ax.plot(L,sup,'-s',color='#2166AC',ms=4,lw=1.5,label='supply: $\\log_2$(number of words)')
ax.plot(L,res,'^',color='#333333',ms=5,ls='none',label='left over at the best word')
ax.axvline(49,color='#999999',lw=0.8,ls=':',zorder=0)
ax.annotate('last cycle, $L=49$',xy=(49,0.3),xytext=(37.5,13.5),fontsize=8,color='#333333',arrowprops=dict(arrowstyle='-',color='#6B6B6B',lw=0.6))
ax.set_ylabel('bits'); ax.set_xlabel('layer $L$ (top pair of the layer)')
ax.set_title('Demand, supply and what the best word leaves over, at sampled layers')
ax.legend(loc='upper left',fontsize=7,ncols=1)
ax.margins(0.04); panel_letter(ax,'a')
bx.axhline(0,color='#6B6B6B',lw=0.8)
bx.plot(Lg[~m17],G[~m17],'o',ms=2.5,color='#2166AC',label='top pair, 17 does not divide $D$')
bx.plot(Lg[m17],G[m17],'D',ms=5,color='#E08214',mec='#7F3B08',label='top pair, 17 divides $D$ (demand 4.1 bits lower)')
for Lx,gx,xt in [(44,0.07,(28,-2.6)),(49,0.21,(56,1.3)),(119,0.46,(126,1.3))]:
    bx.annotate(f'$L={Lx}$',xy=(Lx,gx),xytext=xt,fontsize=7,arrowprops=dict(arrowstyle='-',color='#6B6B6B',lw=0.6))
bx.set_ylim(top=2.6)
bx.set_xlabel('layer $L$'); bx.set_ylabel('supply $-$ demand (bits)')
bx.set_title('Supply minus demand at every top pair, $L\\leq200$')
bx.legend(loc='lower left',fontsize=7); bx.margins(x=0.04); panel_letter(bx,'b')
# Shows: 3n+17: (a) line plot of demand, supply, residual bits vs layer; (b) supply minus demand vs layer, 17|D marked. Gap >= 0 after L=20 only at L=44, 49, 119; 49 and 119 have 17|D.
# Methods:
# 1. For each layer L take the top pair t* (largest t with 2^(L-t) > 3^t); D = 2^k - 3^t, demand M = D/gcd(D,17).
# 2. Supply = number of words, binom(k-1, t-1); in (a) all words were enumerated exactly in C for the sampled layers.
# 3. Residual in (a) = M / max gcd(C, M) over all words; 0 bits means a cycle word (L=3..15: repeats of the fixed point 17).
# 4. (b) uses the count only, for every layer 6..200; orange diamonds are layers whose top pair has 17 | D.
# Changed: legend text for the blue points written in words.
fig.savefig('/mnt/project-files/paper/figures/walk_3n17.pdf')
check_figure(fig,'/mnt/project-files/paper/figures/walk_3n17.pdf',final_width_in=7.2,min_pt=7)
plt.close(fig)

# ── A separate Python from here: the variables above aren't in it ──
__variables__(keep=0, names="D H L M W a apply_figure_style ax b c check_figure d e f fails fig g goodness_arrow i j k ln2 m p pairs panel_crops panel_letter part r render_check rho rows s set_frame slope t top ts words x", back=0)

# ── cell 34 · run_2vg4r6t3frkp51xfgrzf040j21 · succeeded ────────────────────────────────────────────

import math, itertools, json, os
from math import comb, gcd, log2
a,b=3,17
# ---- 1. exact numerator recurrence mod p vs full enumeration
def C_of(s):  # s = exponents s0=0<s1<...<s_{t-1}
    t=len(s); return sum(a**(t-1-i)*2**si for i,si in enumerate(s))
def dp_hits(t,k,p):
    # f[j][r]: words with current last exponent j, numerator residue r
    inv=pow(a,-1,p)
    f={0:{1%p:1}}
    for m in range(2,t+1):
        g={}
        for j in range(1,k):
            row={}
            for i,ri in f.items():
                if i<j:
                    for r,c in ri.items():
                        rr=(a*r+pow(2,j,p))%p; row[rr]=row.get(rr,0)+c
            if row: g[j]=row
        f=g
    return sum(row.get(0,0) for j,row in f.items() if j<=k-1)
fails=0; tested=0
for (t,k) in [(3,6),(4,8),(5,10),(6,11),(7,13),(8,14)]:
    words=[(0,)+c for c in itertools.combinations(range(1,k),t-1)]
    for p in [5,7,11,13,23,37,1201]:
        if gcd(p,6)>1: continue
        e=sum(1 for w in words if C_of(w)%p==0)
        tested+=1; fails+= (e!=dp_hits(t,k,p))
print("DP vs enumeration:",tested,"cases,",fails,"failures")
# ---- 2. lag at top pair
def H(x): return -x*log2(x)-(1-x)*log2(1-x)
rows=[]
for L in range(6,4001):
    t=int(L/log2(6))+1
    while 2**(L-t)<=a**t: t-=1
    k=L-t; D=2**k-a**t; g=gcd(D,b); M=D//g; W=comb(k-1,t-1)
    lag=log2(M)-log2(W)
    p=t/k; delta=k-t*log2(a)
    smooth=k*(1-H(p))+0.5*log2(2*math.pi*k*p*(1-p))-log2(p)
    corr=log2(1-2**-delta)-log2(g)
    rows.append(dict(L=L,t=t,k=k,lag=lag,smooth=smooth,corr=corr,eps=lag-smooth-corr,g=g,delta=delta))
eps=[abs(r['eps']) for r in rows if r['L']>=20]
print("identity residual |eps| max (L>=20):",max(eps), " bound 1/(12k ln2)-type at L=20:",1/(12*rows[14]['k']*math.log(2)))
after=[r for r in rows if r['L']>49]
neg=[(r['L'],round(r['lag'],3),r['g']) for r in rows if r['lag']<=0]
print("layers with lag<=0:",neg)
mn=min(after,key=lambda r:r['lag']); print("min lag after 49:",mn['L'],round(mn['lag'],3))
for Lq in [50,100,200,500,1000,2000,4000]:
    r=rows[Lq-6]; print(Lq,(r['t'],r['k']),"lag",round(r['lag'],2),"smooth",round(r['smooth'],2),"corr",round(r['corr'],2))
# ---- 3. pursuit steps between consecutive top pairs
ks=[];ts=[]
for r0,r1 in zip(rows,rows[1:]):
    d=r1['lag']-r0['lag']
    (ks if r1['t']==r0['t'] else ts).append(d)
import statistics as st
print("k-steps",len(ks),"mean dlag",round(st.mean(ks),4)," t-steps",len(ts),"mean dlag",round(st.mean(ts),4))
print("net drift per layer",round((rows[-1]['lag']-rows[44]['lag'])/(rows[-1]['L']-50),4))
# smooth step laws
P=1/log2(3); print("smooth k-step", round(1-log2(1/(1-P)),4)," t-step", round(log2(P/(1-P)),4))
def rho(a):
    p=1/log2(a); return (1-H(p))*log2(a)/log2(2*a)
print({aa:round(rho(aa),4) for aa in [3,7,15,31,63,127,511,8191]})
# tail: sum of W/M over top pairs after L
tail=sum(2**-r['lag'] for r in rows if r['L']>49); print("sum W/M over top pairs 50..4000:",round(tail,3))
tail120=sum(2**-r['lag'] for r in rows if r['L']>120); print("sum W/M over top pairs 121..4000:",round(tail120,4))
os.makedirs('pursuit',exist_ok=True)
json.dump(rows,open('pursuit/lag_3n17.json','w'))

# ── cell 35 · run_jmf88zh1dj5vfsnge2vy2ahpy1 · succeeded ────────────────────────────────────────────

import os, json, math
try:
    exec(open(os.environ["CS_PLUGINS"] + "/claude-science/skills/sci-core-figure-style/kernel.py", "rb").read())
except (KeyError, OSError):
    print("figure helpers not loaded")
    apply_figure_style = set_frame = panel_letter = goodness_arrow = check_figure = render_check = panel_crops = lambda *a, **k: {}
import matplotlib.pyplot as plt, numpy as np
rows=json.load(open('pursuit/lag_3n17.json'))
L=np.array([r['L'] for r in rows]); lag=np.array([r['lag'] for r in rows]); sm=np.array([r['smooth'] for r in rows]); g=np.array([r['g'] for r in rows])
apply_figure_style(sizes=(9,8,7))
fig,axs=plt.subplots(1,2,figsize=(7.2,2.9),layout="constrained")
for ax,lim in zip(axs,[300,4000]):
    m=L<=lim
    ax.plot(L[m],sm[m],color="0.45",lw=1.2,label="smooth part (closed form)")
    ax.scatter(L[m&(g==1)],lag[m&(g==1)],s=4 if lim==300 else 1.2,color="#1f5fa8",label="lag, 17 ∤ D",zorder=3)
    ax.scatter(L[m&(g==17)],lag[m&(g==17)],s=18 if lim==300 else 8,marker="D",color="#e07b00",edgecolor="k",lw=0.3,label="lag, 17 | D",zorder=4)
    ax.axhline(0,color="k",lw=0.6)
    ax.set_xlabel("layer L (top pair)"); ax.margins(0.03)
axs[0].set_ylabel("lag = log₂ M − log₂ W (bits)")
for L0 in [49,119]:
    i=L0-6; axs[0].annotate(f"L={L0}",(L0,lag[i]),xytext=(L0+12,lag[i]-2.2),fontsize=7,arrowprops=dict(arrowstyle="-",lw=0.5))
axs[0].set_title("Layers up to 300")
axs[1].set_title("Layers up to 4000: slope 0.031 bits per layer")
h,l=axs[0].get_legend_handles_labels()
fig.legend(h,l,loc="outside lower center",ncols=3)
panel_letter(axs[0],"a"); panel_letter(axs[1],"b")
# Shows: Lag of numerator behind denominator, 3n+17, top pair per layer, L to 300 and to 4000. Lag is <=0 only at L=8,13,44,49,119; grows 0.031 bits per layer.
# Methods:
# 1. For every layer L from 6 to 4000 take the top pair (largest t with 2^(L-t) > 3^t), k = L - t.
# 2. Demand M = D / gcd(D, 17) with D = 2^k - 3^t; supply W = binom(k-1, t-1), the number of words.
# 3. Lag = log2 M - log2 W, exact big-integer values.
# 4. Grey line: the closed-form smooth part k(1-H(t/k)) + 1/2 log2(2 pi k p q) + log2(k/t), without the delta and gcd terms.
# 5. Orange diamonds: layers whose top-pair D is divisible by 17.
os.makedirs('pursuit',exist_ok=True)
fig.savefig('pursuit/lag_3n17.pdf')
check_figure(fig,'pursuit/lag_3n17.pdf',final_width_in=7.2,min_pt=7)
plt.close(fig)

# ── cell 36 · run_596sbvtggr0f6rmz45zx09fyb0 · succeeded ────────────────────────────────────────────

import matplotlib.pyplot as plt, numpy as np
apply_figure_style(sizes=(9,8,7))
fig,axs=plt.subplots(1,2,figsize=(7.05,2.9),layout="constrained")
for ax,lim in zip(axs,[300,4000]):
    m=L<=lim
    ax.plot(L[m],sm[m],color="0.45",lw=1.2,label="smooth part (closed form)")
    ax.scatter(L[m&(g==1)],lag[m&(g==1)],s=4 if lim==300 else 1.2,color="#1f5fa8",label="lag, 17 ∤ D",zorder=3)
    ax.scatter(L[m&(g==17)],lag[m&(g==17)],s=18 if lim==300 else 8,marker="D",color="#e07b00",edgecolor="k",lw=0.3,label="lag, 17 | D",zorder=4)
    ax.axhline(0,color="k",lw=0.6)
    ax.set_xlabel("layer L (top pair)"); ax.margins(0.03)
axs[0].set_ylim(-4,13)
axs[0].set_ylabel("lag = log₂ M − log₂ W (bits)")
axs[0].annotate("L=49",(49,lag[43]),xytext=(20,-3.3),fontsize=7,arrowprops=dict(arrowstyle="-",lw=0.5))
axs[0].annotate("L=119",(119,lag[113]),xytext=(135,-3.3),fontsize=7,arrowprops=dict(arrowstyle="-",lw=0.5))
axs[0].set_title("Layers up to 300")
axs[1].set_title("Layers up to 4000: slope 0.031 bits per layer")
h,l=axs[0].get_legend_handles_labels()
fig.legend(h,l,loc="outside lower center",ncols=3)
panel_letter(axs[0],"a"); panel_letter(axs[1],"b")
# Shows: Lag of numerator behind denominator, 3n+17, top pair per layer, L to 300 and to 4000. Lag is <=0 only at L=8,13,44,49,119; grows 0.031 bits per layer.
# Changed: labels moved below the zero line, clear of the axis.
# Methods:
# 1. For every layer L from 6 to 4000 take the top pair (largest t with 2^(L-t) > 3^t), k = L - t.
# 2. Demand M = D / gcd(D, 17) with D = 2^k - 3^t; supply W = binom(k-1, t-1), the number of words.
# 3. Lag = log2 M - log2 W, exact big-integer values.
# 4. Grey line: the closed-form smooth part k(1-H(t/k)) + 1/2 log2(2 pi k p q) + log2(k/t), without the delta and gcd terms.
# 5. Orange diamonds: layers whose top-pair D is divisible by 17.
fig.savefig('pursuit/lag_3n17.pdf')
check_figure(fig,'pursuit/lag_3n17.pdf',final_width_in=7.2,min_pt=7)
plt.close(fig)

# ── cell 37 · run_hsgzfrsmyht8h1m8ye9pc4qys6 · succeeded ────────────────────────────────────────────

apply_figure_style(sizes=(9,8,7))
fig,axs=plt.subplots(1,2,figsize=(7.05,2.9),layout="constrained")
for ax,lim in zip(axs,[300,4000]):
    m=L<=lim
    ax.plot(L[m],sm[m],color="0.45",lw=1.0,label="smooth part (closed form)")
    ax.scatter(L[m&(g==1)],lag[m&(g==1)],s=4 if lim==300 else 1.2,color="#1f5fa8",label="lag, 17 ∤ D",zorder=3)
    ax.scatter(L[m&(g==17)],lag[m&(g==17)],s=18 if lim==300 else 8,marker="D",color="#e07b00",edgecolor="k",lw=0.3,label="lag, 17 | D",zorder=4)
    ax.axhline(0,color="k",lw=0.6)
    ax.set_xlabel("layer L (top pair)"); ax.margins(0.03)
axs[0].set_ylim(-4,14.5)
axs[0].set_ylabel("lag = log₂ M − log₂ W (bits)")
axs[0].annotate("L=49",(49,lag[43]),xytext=(20,-3.3),fontsize=7,arrowprops=dict(arrowstyle="-",lw=0.5))
axs[0].annotate("L=119",(119,lag[113]),xytext=(135,-3.3),fontsize=7,arrowprops=dict(arrowstyle="-",lw=0.5))
axs[0].set_title("Layers up to 300")
axs[1].set_title("Layers up to 4000: slope 0.031 bits per layer")
h,l=axs[0].get_legend_handles_labels()
fig.legend(h,l,loc="outside lower center",ncols=3)
panel_letter(axs[0],"a"); panel_letter(axs[1],"b")
# Shows: Lag of numerator behind denominator, 3n+17, top pair per layer, L to 300 and to 4000. Lag is <=0 only at L=8,13,44,49,119; grows 0.031 bits per layer.
# Changed: y range of panel a widened so no point is cut.
# Methods:
# 1. For every layer L from 6 to 4000 take the top pair (largest t with 2^(L-t) > 3^t), k = L - t.
# 2. Demand M = D / gcd(D, 17) with D = 2^k - 3^t; supply W = binom(k-1, t-1), the number of words.
# 3. Lag = log2 M - log2 W, exact big-integer values.
# 4. Grey line: the closed-form smooth part k(1-H(t/k)) + 1/2 log2(2 pi k p q) + log2(k/t), without the delta and gcd terms.
# 5. Orange diamonds: layers whose top-pair D is divisible by 17.
fig.savefig('pursuit/lag_3n17.pdf')
check_figure(fig,'pursuit/lag_3n17.pdf',final_width_in=7.2,min_pt=7,pictures=False)
fig.savefig('pursuit/lag_3n17.png',dpi=150)
plt.close(fig)

# ── A separate Python from here: the variables above aren't in it ──
__variables__(keep=0, names="D H L Lf Lmax M None R W a apply_figure_style ax axs b best c check_figure cycles delta e f fig g goodness_arrow h hits i k l lag last m mn n name neg o out p pairs panel_crops panel_letter ps r render_check rho rows s set_frame slope t tail top words x", back=0)

# ── cell 38 · run_3wkpfbe4jehn59zamkhmfqrtmr · succeeded ────────────────────────────────────────────

import math, json, os
from math import gcd, comb, log2
systems=[(3,1),(3,17),(5,1),(7,5)]+[(2**r-1,1) for r in range(4,14)]+[(511,165),(8191,129)]
def cycles(a,b,N=20001,steps=400,cap=1<<80):
    found={}
    for n0 in range(1,N,2):
        if gcd(n0,b)>1 and b>1 and n0% b==0: pass
        n=n0; seen={}
        for i in range(steps):
            if n in seen:
                # extract cycle
                cyc=[];m=n;t=0;k=0
                while True:
                    x=a*m+b; v=(x&-x).bit_length()-1; cyc.append(m); t+=1;k+=v; m=x>>v
                    if m==n: break
                key=min(cyc)
                if key not in found: found[key]=(t,k,t+k)
                break
            seen[n]=i
            x=a*n+b; v=(x&-x).bit_length()-1; n=x>>v
            if n>cap: break
    return found
cyc={}
for a,b in systems:
    c=cycles(a,b); cyc[f"{a}n+{b}"]=c
    print(f"{a}n+{b}:", {k:v for k,v in sorted(c.items())})
os.makedirs('bits_survey',exist_ok=True)
json.dump({k:{str(m):v for m,v in c.items()} for k,c in cyc.items()},open('bits_survey/cycles_found.json','w'))

# ── cell 39 · run_014m65wpaag68hjajt6fkhcafx · succeeded · bash — left out: not python, it cannot run in this interpreter ──

# ── cell 40 · run_yva3sbns3ht000b8z26f5cf5rj · succeeded ────────────────────────────────────────────

import subprocess, time, csv, json, os
from math import gcd, comb, log2
systems=[(3,1),(3,17),(5,1),(7,5)]+[(2**r-1,1) for r in range(4,14)]+[(511,165),(8191,129)]
cyc=json.load(open('bits_survey/cycles_found.json'))
LMAX=300; WLIM=2*10**7
def pairs(a,L):
    out=[]
    for t in range(1,L):
        k=L-t; D=2**k-a**t
        if D<=0: break
        out.append((t,k,D))
    return out
summary={}
t0=time.time()
for a,b in systems:
    name=f"{a}n+{b}"; fert={v[2]:(v[0],v[1]) for v in cyc[name].values()}
    rows=[]
    for L in range(2,LMAX+1):
        ps=pairs(a,L)
        if not ps: continue
        # lag at every pair with D>0
        lags=[]
        for (t,k,D) in ps:
            gg=gcd(D,b); M=D//gg; W=comb(k-1,t-1)
            lags.append((log2(M)-log2(W) if M>1 else -log2(W),t,k,D,M,W,gg))
        top=lags[-1]  # largest t
        best=min(lags,key=lambda x:x[0])
        r=dict(L=L,t=top[1],k=top[2],demand_bits=round(log2(top[3]),4),demand_after_b=round(log2(top[4]),4),
               supply_bits=round(log2(top[5]),4),lag=round(top[0],4),g=top[6],
               min_lag_any_pair=round(best[0],4),min_lag_t=best[1],n_pairs=len(ps),
               fertile=("yes" if L in fert else ""),fertile_pair=(str(fert[L]) if L in fert else ""),
               best_absorb_bits="",left_bits="",hits="")
        t_,k_,D_,M_,W_=top[1],top[2],top[3],top[4],top[5]
        if W_<=WLIM and M_<2**62 and M_>1:
            o=subprocess.run(['bits_survey/best_absorb',str(a),str(t_),str(k_),str(M_)],capture_output=True,text=True).stdout.split()
            Wc,h,bg=map(int,o); assert Wc==W_
            r['best_absorb_bits']=round(log2(bg),4); r['left_bits']=round(log2(M_/bg),4); r['hits']=h
        elif M_==1: r['best_absorb_bits']=0; r['left_bits']=0; r['hits']=W_
        rows.append(r)
    with open(f'bits_survey/survey_{a}n{b}.csv','w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0].keys())); w.writeheader(); w.writerows(rows)
    # summary
    neg=[r['L'] for r in rows if r['lag']<=0]
    negany=[r['L'] for r in rows if r['min_lag_any_pair']<=0]
    tail=[r for r in rows if r['L']>=200]
    slope=(rows[-1]['lag']-[r for r in rows if r['L']==150][0]['lag'])/(LMAX-150)
    enum=[r for r in rows if r['best_absorb_bits']!=""]
    summary[name]=dict(fertile=sorted(fert.items()),top_lag_le0=neg,any_pair_lag_le0=negany,
                       slope_150_300=round(slope,4),lag300=rows[-1]['lag'],enum_upto=max(r['L'] for r in enum) if enum else None,
                       enum_hits_layers=[r['L'] for r in enum if r['hits'] not in ("",0)])
    print(name, summary[name], f"{time.time()-t0:.0f}s", flush=True)
json.dump(summary,open('bits_survey/summary.json','w'),indent=1)

# ── cell 41 · run_10j3mn7tqz4b5h00z543bsg5dn · succeeded ────────────────────────────────────────────

import csv, json
from math import log2, comb, gcd
def H(x): return -x*log2(x)-(1-x)*log2(1-x)
def rho(a):
    p=1/log2(a); return (1-H(p))*log2(a)/log2(2*a)
summ=json.load(open('bits_survey/summary.json'))
tab=[]
for name,s in summ.items():
    a,b=map(int,name.split('n+'))
    cl=[]
    for L,(t,k) in s['fertile']:
        D=2**k-a**t; M=D//gcd(D,b); W=comb(k-1,t-1)
        cl.append(f"L={L} ({t},{k}) lag {log2(M)-log2(W) if M>1 else -log2(W):+.2f}")
    rows=list(csv.DictReader(open(f"bits_survey/survey_{a}n{b}.csv")))
    e=[r for r in rows if r['left_bits']!='']
    # layers with enumeration: how many had best word leaving 0 bits
    zero=[int(r['L']) for r in e if float(r['left_bits'])==0]
    tab.append(dict(system=name,fertile=" ; ".join(cl),top_lag_le0=s['top_lag_le0'],slope=s['slope_150_300'],rho=round(rho(a),4),lag300=s['lag300'],enum_upto=s['enum_upto'],zero_left=zero))
    print(tab[-1])
json.dump(tab,open('bits_survey/table.json','w'),indent=1)
# worked example rows
for L in [8,13,20,44,49]:
    r=[x for x in csv.DictReader(open('bits_survey/survey_3n17.csv')) if int(x['L'])==L][0]
    print({k:r[k] for k in ['L','t','k','demand_bits','demand_after_b','supply_bits','lag','best_absorb_bits','left_bits','hits','g']})
for L in [8,13,44]:
    r=[x for x in csv.DictReader(open('bits_survey/survey_3n1.csv')) if int(x['L'])==L][0]
    print('3n+1',{k:r[k] for k in ['L','t','k','demand_bits','supply_bits','lag','best_absorb_bits','left_bits','hits']})

# ── cell 42 · run_04vhbf7abyk43ejxcfvnyg6btt · succeeded ────────────────────────────────────────────

import os, csv, json
try:
    exec(open(os.environ["CS_PLUGINS"] + "/claude-science/skills/sci-core-figure-style/kernel.py", "rb").read())
except (KeyError, OSError):
    print("figure helpers not loaded")
    apply_figure_style = set_frame = panel_letter = goodness_arrow = check_figure = render_check = panel_crops = lambda *a, **k: {}
import matplotlib.pyplot as plt, numpy as np
summ=json.load(open('bits_survey/summary.json'))
apply_figure_style(sizes=(8,7,7))
fig,axs=plt.subplots(4,4,figsize=(7.2,7.6),layout="constrained")
for ax,(name,s) in zip(axs.flat,summ.items()):
    a,b=map(int,name.split('n+'))
    R=list(csv.DictReader(open(f"bits_survey/survey_{a}n{b}.csv")))
    L=np.array([int(r['L']) for r in R]); lag=np.array([float(r['lag']) for r in R]); mn=np.array([float(r['min_lag_any_pair']) for r in R])
    ax.plot(L,lag,color="#1f5fa8",lw=0.8,label="lag at top pair")
    ax.plot(L,mn,color="#8fb3de",lw=0.6,ls="--",label="smallest lag over all pairs")
    e=[r for r in R if r['left_bits']!='']
    ax.scatter([int(r['L']) for r in e],[float(r['left_bits']) for r in e],s=2,color="k",zorder=3,label="bits left at best word (all words tried)")
    for Lf,(t,k) in s['fertile']:
        ax.axvline(Lf,color="#e07b00",lw=0.7,zorder=1)
    ax.axhline(0,color="0.3",lw=0.5)
    ax.set_title(name,fontsize=8)
    ax.margins(x=0.02)
for ax in axs[-1]: ax.set_xlabel("layer L")
for ax in axs[:,0]: ax.set_ylabel("bits")
h,l=axs[0,0].get_legend_handles_labels()
from matplotlib.lines import Line2D
h.append(Line2D([],[],color="#e07b00",lw=0.9)); l.append("fertile layer (cycle found)")
fig.legend(h,l,loc="outside lower center",ncols=2)
# Shows: Bits survey: 16 small panels, layer L across, lag in bits up; systems 3n+1 to 8191n+129. Lag grows with L, from 7.5 bits (5n+1) to 179 bits (8191n+1) at L=300.
# Methods:
# 1. For every layer L up to 300 and every pair (t,k) with t+k=L and D=2^k-a^t>0: demand bits log2(D/gcd(D,b)), supply bits log2 binom(k-1,t-1).
# 2. Blue line: lag = demand bits - supply bits at the top pair (largest t); dashed: smallest lag over all pairs of the layer.
# 3. Black dots: every word of the top pair enumerated in C where binom(k-1,t-1) <= 2e7; bits of demand left after the best word.
# 4. Orange lines: layers of cycles found by running the map from every odd start up to 20,001.
fig.savefig('bits_survey/bits_survey.pdf')
check_figure(fig,'bits_survey/bits_survey.pdf',final_width_in=7.2,min_pt=7)
fig.savefig('bits_survey/bits_survey.png',dpi=150)
plt.close(fig)

# ── cell 43 · run_5bd4j7rz0g3effrdfd45heqe64 · succeeded ────────────────────────────────────────────

from math import log2, comb, gcd, log
def lowpairs(a,b,Lmax=300):
    out=[]; worst=0
    for L in range(3,Lmax+1):
        ps=[]
        for t in range(1,L):
            k=L-t; D=2**k-a**t
            if D<=0: break
            ps.append((t,k,D))
        if not ps: continue
        ttop=ps[-1][0]
        for t,k,D in ps[:-1]:
            M=D//gcd(D,b); W=comb(k-1,t-1)
            lag=log2(M)-log2(W) if M>1 else -log2(W)
            delta=k-t*log2(a)
            mb=b*t/(a*delta*log(2))
            if lag<=1: out.append((L,t,k,round(lag,2),round(delta,2),round(mb,1)))
            worst=max(worst,mb) if lag<=1 else worst
    return out,worst
for a,b in [(3,1),(3,17),(5,1),(7,5)]:
    o,w=lowpairs(a,b)
    print(f"{a}n+{b}: lower pairs with lag<=1: {len(o)}; largest min-bound among them {w:.1f}; first few {o[:6]}; last {o[-3:]}")

# ── cell 44 · run_vg4bd2c3jqxnwrjan0m4tskge0 · succeeded · bash — left out: not python, it cannot run in this interpreter ──

# ── A separate Python from here: the variables above aren't in it ──
__variables__(keep=0, names="D L L0 Ls None W Wc a after b best c d e f factor g hits i is_prime j k n name out p pairs pr q rho rows s systems t t0 u w words x", back=0)

# ── cell 45 · run_qahy60r6gk23tvf2d6qrmy5xat · succeeded ────────────────────────────────────────────

import subprocess, math, random, json, csv, os, time
from math import gcd, comb, log2, log1p, exp
random.seed(1)
def is_prime(n):
    if n<2: return False
    for p in [2,3,5,7,11,13,17,19,23,29,31,37]:
        if n%p==0: return n==p
    d=n-1;s=0
    while d%2==0: d//=2;s+=1
    for a in [2,3,5,7,11,13,17,19,23,29,31,37]:
        x=pow(a,d,n)
        if x in(1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
def rho(n):
    if n%2==0: return 2
    while True:
        c=random.randrange(1,n); f=lambda x:(x*x+c)%n; x=y=random.randrange(2,n); d=1
        while d==1: x=f(x); y=f(f(y)); d=gcd(abs(x-y),n)
        if d!=n: return d
def factor(n,out=None):
    out={} if out is None else out
    if n==1: return out
    for p in range(2,1000):
        while n%p==0: out[p]=out.get(p,0)+1; n//=p
    def rec(n):
        if n==1: return
        if is_prime(n): out[n]=out.get(n,0)+1; return
        d=rho(n); rec(d); rec(n//d)
    rec(n); return out
def vp(x,p):
    c=0
    while x%p==0 and x>0: x//=p;c+=1
    return c
def rand_dist(D,b,F):
    # distribution of g = gcd(D, b*r), r uniform mod D, as dict g->prob (CRT: primes independent)
    dist={1:1.0}
    for p,e in F.items():
        vb=vp(b,p); comp={}
        for j in range(0,e+1):
            pr = p**(-j)*(1-1/p) if j<e else p**(-e)
            ex=min(e,vb+j); comp[p**ex]=comp.get(p**ex,0)+pr
        nd={}
        for g1,q1 in dist.items():
            for g2,q2 in comp.items(): nd[g1*g2]=nd.get(g1*g2,0)+q1*q2
        dist=nd
    return dist
def uval(dist,best,W):
    ge=sum(q for g,q in dist.items() if g>=best); gt=sum(q for g,q in dist.items() if g>best)
    f=lambda q: 0.0 if q>=1 else exp(W*log1p(-q))
    return 0.5*(f(ge)+f(gt))
def letters(s,k):
    return [s[i+1]-s[i] for i in range(len(s)-1)]+[k-s[-1]]
def primitive_period(q):
    t=len(q)
    for d in range(1,t+1):
        if t%d==0 and q==q[:d]*(t//d): return d
CAP=3*10**7
systems=[(3,17,49,10,58),(3,1,3,6,58),(7,5,42,8,58),(511,165,20,12,72)]
os.makedirs('defect',exist_ok=True)
firstD={}  # prime -> first layer where it divides some D of the system
for a,b,Ls,L0,L1 in systems:
    name=f"{a}n+{b}"; rows=[]; seen={}
    t0=time.time(); skipped=0; done=0
    # first-appearance of primes in D over all pairs, from layer 2 (needs factoring: only small primes <1e6 by trial on D)
    for L in range(2,L1+1):
        for t in range(1,L):
            k=L-t; D=2**k-a**t
            if D<=0: break
            W=comb(k-1,t-1)
            if L<L0 or D>=2**62 or W>CAP:
                if L>=L0: skipped+=1
                # record small primes of D for inheritance (trial division up to 2000)
                x=D
                for p in range(3,2000,2):
                    if x%p==0:
                        seen.setdefault(p,L)
                        while x%p==0: x//=p
                continue
            out=subprocess.run(['defect/bestword',str(a),str(b),str(t),str(k),str(D)],capture_output=True,text=True).stdout.split()
            Wc,hits,best,nb=map(int,out[:4]); s=list(map(int,out[4:])); assert Wc==W
            F=factor(D); 
            for p in F: seen.setdefault(p,L)
            lam=D//best; Fl=factor(lam) if lam>1 else {}
            u=uval(rand_dist(D,b,F),best,W)
            q=letters(s,k); per=primitive_period(q)
            rows.append(dict(L=L,t=t,k=k,W=W,D=D,lam=lam,lam_bits=round(log2(lam),3) if lam>1 else 0,hits=hits,n_best=nb,u=round(u,4),
                after=int(L>Ls),period=per,repetition=int(per<t),
                lam_primes=";".join(f"{p}^{e}" if e>1 else str(p) for p,e in sorted(Fl.items())),
                lam_max_prime=max(Fl) if Fl else 1,
                lam_primes_first_layer=";".join(str(seen.get(p,L)) for p in sorted(Fl)),
                lam_primes_divide_b=";".join(str(int(b%p==0)) for p in sorted(Fl)),
                word=" ".join(map(str,s))))
            done+=1
    with open(f'defect/defect_{a}n{b}.csv','w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0].keys())); w.writeheader(); w.writerows(rows)
    print(name,"pairs done",done,"skipped (too many words or D too big)",skipped,f"{time.time()-t0:.0f}s",flush=True)

# ── A separate Python from here: the variables above aren't in it ──
__variables__(keep=0, names="C Cs D F L L0 Ls M None Q S T W a after b bad best c d e f factor g i inh is_prime j k l lag lam letters m n name out p pairs per pr ps q r rand_dist res rho rows s summary t tail top u us uval vp w words x", back=0)

# ── cell 46 · run_4hn491ec6a985hh1hcc5917hbh · succeeded ────────────────────────────────────────────

import pandas as pd, numpy as np, json
S={"3n+17":("defect/defect_3n17.csv",49),"3n+1":("defect/defect_3n1.csv",3),"7n+5":("defect/defect_7n5.csv",42),"511n+165":("defect/defect_511n165.csv",20)}
res={}
for name,(f,Ls) in S.items():
    d=pd.read_csv(f,dtype={'lam_primes':str,'lam_primes_first_layer':str,'lam_primes_divide_b':str})
    d['Lsplit']=np.where(d.L>Ls,'after','before')
    out={}
    for side,g in d.groupby('Lsplit'):
        g2=g[g.W>=20]   # pairs with enough words for the yardstick to mean something
        nohit=g2[g2.hits==0]
        inh=[];small=[];divb=[]
        for _,r in g.iterrows():
            if r.lam>1 and isinstance(r.lam_primes,str):
                ps=[int(x.split('^')[0]) for x in r.lam_primes.split(';')]
                fl=[int(x) for x in r.lam_primes_first_layer.split(';')]
                db=[int(x) for x in r.lam_primes_divide_b.split(';')]
                for p,l,bb in zip(ps,fl,db):
                    inh.append(l<r.L); small.append(p<100); divb.append(bb)
        out[side]=dict(pairs=len(g),layers=f"{g.L.min()}-{g.L.max()}",pairs_W20=len(g2),
            u_mean=round(nohit.u.mean(),3),u_lt_005=round((nohit.u<0.05).mean(),3),u_lt_05=round((nohit.u<0.5).mean(),3),n_u=len(nohit),
            hits_pairs=int((g.hits>0).sum()),best_is_repetition=round(g.repetition.mean(),3),
            lam_primes=len(inh),share_inherited=round(np.mean(inh),3) if inh else None,share_small=round(np.mean(small),3) if small else None,share_div_b=round(np.mean(divb),3) if divb else None)
    res[name]=out
    print(name,json.dumps(out,indent=0))
# per-layer best (min lam) after L*
for name,(f,Ls) in S.items():
    d=pd.read_csv(f,dtype={'lam_primes':str})
    a=d[d.L>Ls]
    best=a.loc[a.groupby('L').lam.idxmin()][['L','t','k','W','lam','lam_primes','repetition','period','u']]
    print(name,"best per layer after L*:\n",best.head(14).to_string(index=False))
json.dump(res,open('defect/summary.json','w'),indent=1)

# ── cell 47 · run_r4rvjea57wmnk67czwjxjfyb28 · succeeded ────────────────────────────────────────────

import pandas as pd, numpy as np
S={"3n+17":("defect/defect_3n17.csv",49),"3n+1":("defect/defect_3n1.csv",3),"7n+5":("defect/defect_7n5.csv",42),"511n+165":("defect/defect_511n165.csv",20)}
rows=[]
for name,(f,Ls) in S.items():
    d=pd.read_csv(f)
    for side,g in [('before',d[d.L<=Ls]),('after',d[d.L>Ls])]:
        g=g[(g.W>=20)&(g.hits==0)&(g.repetition==0)]
        if len(g)==0: continue
        rows.append(dict(system=name,side=side,pairs=len(g),u_mean=round(g.u.mean(),3),u_lt_005=round((g.u<0.05).mean(),3),u_lt_05=round((g.u<0.5).mean(),3)))
    a=d[d.L>Ls]; b=a.loc[a.groupby('L').lam.idxmin()]
    rows[-1]['layers_after']=len(b); rows[-1]['best_of_layer_is_repetition']=int(b.repetition.sum())
print(pd.DataFrame(rows).to_string(index=False))
# check the proved repetition law on data: for repetition best words, lam equals lam of the primitive word
import subprocess
from math import gcd
def lam_of(a,b,s,k):
    t=len(s); C=sum(a**(t-1-i)*2**si for i,si in enumerate(s)); D=2**k-a**t; return D//gcd(D,b*C)
bad=0;n=0
for name,(f,Ls) in S.items():
    a_,b_=map(int,name.split('n+')); d=pd.read_csv(f)
    for _,r in d[d.repetition==1].iterrows():
        s=list(map(int,str(r.word).split())); t=r.t; per=int(r.period); m=t//per; kk=r.k//m
        n+=1; bad+= lam_of(a_,b_,s[:per],kk)!=r.lam
print("repetition law lambda(w^m)=lambda(w):",n,"cases",bad,"failures")
pd.DataFrame(rows).to_csv('defect/yardstick_no_repetitions.csv',index=False)

# ── cell 48 · run_fxfh1h9tsxsh9p6d4eqs2gb55d · succeeded ────────────────────────────────────────────

import pandas as pd, numpy as np, math, random
from math import gcd, log1p, exp
random.seed(1)
exec(open('defect/_helpers.py').read()) if False else None
def is_prime(n):
    if n<2: return False
    for p in [2,3,5,7,11,13,17,19,23,29,31,37]:
        if n%p==0: return n==p
    d=n-1;s=0
    while d%2==0: d//=2;s+=1
    for a in [2,3,5,7,11,13,17,19,23,29,31,37]:
        x=pow(a,d,n)
        if x in(1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
def rho(n):
    if n%2==0: return 2
    while True:
        c=random.randrange(1,n); f=lambda x:(x*x+c)%n; x=y=random.randrange(2,n); d=1
        while d==1: x=f(x); y=f(f(y)); d=gcd(abs(x-y),n)
        if d!=n: return d
def factor(n):
    out={}
    for p in range(2,1000):
        while n%p==0: out[p]=out.get(p,0)+1; n//=p
    def rec(n):
        if n==1: return
        if is_prime(n): out[n]=out.get(n,0)+1; return
        d=rho(n); rec(d); rec(n//d)
    rec(n); return out
def vp(x,p):
    c=0
    while x%p==0 and x>0: x//=p;c+=1
    return c
def rand_dist(D,b,F):
    dist={1:1.0}
    for p,e in F.items():
        vb=vp(b,p); comp={}
        for j in range(0,e+1):
            pr = p**(-j)*(1-1/p) if j<e else p**(-e)
            ex=min(e,vb+j); comp[p**ex]=comp.get(p**ex,0)+pr
        dist={g1*g2:dist.get(g1*g2,0) for g1 in dist for g2 in comp} | {}
        nd={}
        for g1,q1 in list(dist.items()): pass
    return None
def rand_dist(D,b,F):
    dist={1:1.0}
    for p,e in F.items():
        vb=vp(b,p); comp={}
        for j in range(0,e+1):
            pr = p**(-j)*(1-1/p) if j<e else p**(-e)
            ex=min(e,vb+j); comp[p**ex]=comp.get(p**ex,0)+pr
        nd={}
        for g1,q1 in dist.items():
            for g2,q2 in comp.items(): nd[g1*g2]=nd.get(g1*g2,0)+q1*q2
        dist=nd
    return dist
def uval(dist,best,W):
    ge=sum(q for g,q in dist.items() if g>=best); gt=sum(q for g,q in dist.items() if g>best)
    f=lambda q: 0.0 if q>=1 else exp(W*log1p(-q))
    return 0.5*(f(ge)+f(gt))
S={"3n+17":("defect/defect_3n17.csv",49,17),"3n+1":("defect/defect_3n1.csv",3,1),"7n+5":("defect/defect_7n5.csv",42,5),"511n+165":("defect/defect_511n165.csv",20,165)}
rows=[]
for name,(f,Ls,b) in S.items():
    d=pd.read_csv(f)
    d['Weff']=d.W/d.t
    us=[]
    for _,r in d.iterrows():
        D=int(r.D); best=D//int(r.lam)
        us.append(uval(rand_dist(D,b,factor(D)),best,r.Weff))
    d['u_classes']=us
    d.to_csv(f,index=False)
    for side,g in [('before',d[d.L<=Ls]),('after',d[d.L>Ls])]:
        g=g[(g.Weff>=20)&(g.hits==0)]
        if len(g)==0: continue
        rows.append(dict(system=name,side=side,pairs=len(g),u_mean=round(g.u_classes.mean(),3),u_lt_005=round((g.u_classes<0.05).mean(),3),u_lt_05=round((g.u_classes<0.5).mean(),3),u_gt_095=round((g.u_classes>0.95).mean(),3)))
T=pd.DataFrame(rows); print(T.to_string(index=False)); T.to_csv('defect/yardstick_classes.csv',index=False)

# ── cell 49 · run_fntc2prp5sp9jgnfc8kn7amftf · succeeded ────────────────────────────────────────────

import json
from math import log2
rows=json.load(open('pursuit/lag_3n17.json'))
def tail(L0): return sum(2**-r['lag']/r['t'] for r in rows if r['L']>L0)
r119=[r for r in rows if r['L']==119][0]; r49=[r for r in rows if r['L']==49][0]
print("L=119 lag words",round(r119['lag'],2),"by classes",round(r119['lag']+log2(r119['t']),2))
print("L=49 lag words",round(r49['lag'],2),"by classes",round(r49['lag']+log2(r49['t']),2))
print("sum over top pairs 50..4000 of (W/t)/M:",round(tail(49),4)," 121..4000:",round(tail(120),5))
print("layers with class-lag<=0:",[r['L'] for r in rows if r['lag']+log2(r['t'])<=0])

# ── cell 50 · run_tsx0s64276pedj55jac6ay3280 · succeeded ────────────────────────────────────────────

from fractions import Fraction as Fr
from itertools import combinations
from math import comb
def words(t,k):
    for c in combinations(range(1,k),t-1):
        d=(0,)+c; q=[d[i+1]-d[i] for i in range(t-1)]+[k-d[-1]]; yield d,q
def CD(a,d,q):
    t=len(q); w=[a**(t-1-i)*2**d[i] for i in range(t)]
    return w,sum(w),sum(w[i]*(2**q[i]-a) for i in range(t))
# 1. identity and Qbar law on all words of all pairs with W<=20000, L<=30
checked=0;bad=0
for a,b in [(3,17),(511,165)]:
    for L in range(2,31):
        for t in range(1,L):
            k=L-t
            if comb(k-1,t-1)>20000: continue
            for d,q in words(t,k):
                w,C,D=CD(a,d,q); checked+=1
                if D!=2**k-a**t: bad+=1
                Cs=sum(a**(t-1-i)*2**d[i] for i in range(t))
                if Cs!=C: bad+=1
                if D>0:
                    Q=Fr(sum(w[i]*2**q[i] for i in range(t)),C)
                    if Fr(b*C,D)!=Fr(b)/(Q-a): bad+=1
                # prefix walk: R_m = n D_m - b C_m = 2^{d_m}(n - n_m) for n = bC/D (rational)
                if D>0:
                    n=Fr(b*C,D); nm=n; Cm=0; Dm=0
                    for m in range(t):
                        Cm=a*Cm+2**d[m]; Dm=a*Dm+2**d[m]*(2**q[m]-a)
                        nm=(a*nm+b)/2**q[m]; dm=d[m]+q[m]
                        if Dm!=2**dm-a**(m+1) or n*Dm-b*Cm!=2**dm*(n-nm): bad+=1
print("words checked",checked,"failures",bad)
# 2. letter tables for known cycles
def orbit_letters(a,b,n):
    q=[];m=n
    while True:
        x=a*m+b; v=(x&-x).bit_length()-1; q.append(v); m=x>>v
        if m==n: return q
for a,b,n in [(3,17,1),(3,17,23),(511,165,85),(511,165,165),(7,5,27)]:
    q=orbit_letters(a,b,n); t=len(q); d=[sum(q[:i]) for i in range(t)]
    w,C,D=CD(a,d,q); Q=Fr(sum(w[i]*2**q[i] for i in range(t)),C)
    pulls={}
    for i in range(t): pulls.setdefault(q[i],[0,0]); pulls[q[i]][0]+=1; pulls[q[i]][1]+=w[i]*(2**q[i]-a)
    print(f"{a}n+{b} n={n}: letters {q}; C={C} D={D} n=bC/D={Fr(b*C,D)}; Qbar={float(Q):.6f}, a+b/n={a+b/n:.6f}")
    print("   per letter value q: [count, total pull w_i(2^q-a)] ->",pulls)
    if t<=3: print("   weights w_i:",w,"  2^q-a:",[2**x-a for x in q])

