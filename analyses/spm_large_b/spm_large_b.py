#!/usr/bin/env python3
# Claude Science — the python cells of one conversation, exported 2027-01-02 06:37 UTC
# assembled by Claude Science from its record of each cell (the cell's code as read back after it ran) — the code that RAN, nothing re-derived but for ACCOUNT-ID-REMOVED, which stands for an account's folder in a path, and for a cell marked kept, which stands indented inside try/except and ends with the statement that failed; run it top to bottom in one interpreter

# ── cell 1 · run_yqsxx7n9hbkkwtqta4175gefs9 · failed — left out: it did not succeed, so a re-run skips it ──

# ── cell 2 · run_5e0cv8q36y9jy8sb3ndsjvzj09 · succeeded ─────────────────────────────────────────────

import itertools, math, sympy as sp
from math import gcd
X=sp.symbols('X')
CYC={}
def cyc(d):
    if d not in CYC: CYC[d]=[int(c) for c in sp.Poly(sp.cyclotomic_poly(d,X),X).all_coeffs()[::-1]]
    return CYC[d]
def prem(f,P):  # f,P coeff lists low->high, P monic
    f=f[:]; n=len(P)-1
    for i in range(len(f)-1,n-1,-1):
        c=f[i]
        if c:
            for j in range(n+1): f[i-n+j]-=c*P[j]
    return (f+[0]*n)[:n]
def mulmod(f,g,P):
    h=[0]*(len(f)+len(g)-1)
    for i,a_ in enumerate(f):
        for j,b_ in enumerate(g): h[i+j]+=a_*b_
    return prem(h,P)
def norm(f,P):  # det of multiplication-by-f on Z[X]/P
    n=len(P)-1; fr=prem(f,P)
    cols=[mulmod(fr,[0]*i+[1],P) for i in range(n)]
    return int(sp.Matrix(n,n,lambda i,j: cols[j][i]).det())
def blocks(t,x):
    y=x-1; out={}
    for d in sp.divisors(t):
        if d==1: continue
        cs=cyc(d); ph=len(cs)-1
        out[d]=sum(c*x**j*y**(ph-j) for j,c in enumerate(cs))
    return out
def necklaces(t,k):
    seen=set()
    for w in itertools.product(range(1,k),repeat=t-1):
        s=sum(w)
        if s>=k: continue
        w=w+(k-s,)
        c=min(w[i:]+w[:i] for i in range(t))
        if c in seen: continue
        seen.add(c); yield c
def analyse(r,t):
    x=2**r; a=x-1; k=r*t; D=x**t-a**t
    B=blocks(t,x); assert math.prod(B.values())==D
    rows=[]
    for w in necklaces(t,k):
        s=[sum(w[:i]) for i in range(t)]
        C=sum(a**(t-1-i)*2**s[i] for i in range(t))
        e=[s[i]-r*i for i in range(t)]; M=-min(e)
        F=[2**(ei+M) for ei in e]
        per=min(p for p in range(1,t+1) if t%p==0 and w==w[p:]+w[:p])
        rec={'w':w,'e':e,'g':gcd(C,D),'per':per,'C':C}
        for d,Dd in B.items():
            gd=gcd(C,Dd); N=norm(F,cyc(d))
            rec[d]=(gd,Dd,N,gcd(Dd,abs(N)) if N else Dd,N==0)
        rows.append(rec)
    return rows,D,B
RES={}
summary=[]
for t,rs in [(2,range(3,13)),(3,range(3,11)),(4,range(3,9)),(5,range(3,6)),(6,range(3,5))]:
    for r in rs:
        rows,D,B=analyse(r,t); RES[(t,r)]=(rows,D,B)
        bad_div=bad_poly=eq=nonm=univ=univ_aper=0
        for R in rows:
            prod=1
            for d in B:
                gd,Dd,N,G,pdv=R[d]
                if N!=0 and G%gd: bad_div+=1
                if pdv and gd!=Dd: bad_poly+=1
                if G==gd: eq+=1
                if pdv: univ+=1
                if pdv and R['per']==t: univ_aper+=1
                prod*=gd
            if prod!=R['g']: nonm+=1
        summary.append((t,r,len(rows),bad_div,bad_poly,eq,len(rows)*len(B),nonm,univ,univ_aper))
print("t r words bad_div bad_poly G==g blocks prod!=g univ univ_aper")
for s in summary: print(s)

# ── cell 3 · run_zmb22mwejwcrj33x6k0401rcp8 · succeeded ─────────────────────────────────────────────

def is_mers(g): return (g+1)&g==0
out=[]
for (t,r),(rows,D,B) in sorted(RES.items()):
    if t not in (3,5): continue
    x=2**r; a=x-1; y=a; rho=x*pow(y,-1,D)%D
    nm=0; lcm_ok=0; explicit_ok=0; ng=0
    betas=[]
    for R in rows:
        g=R['g']; e=R['e']; ng+=g>1
        nm+= is_mers(g)
        # conjugate-family law: G == lcm_j gcd(D, sum 2^e_i rho^{ij})
        M=-min(e); L=1
        for j in range(1,t):
            v=sum(pow(2,ei+M)*pow(rho,i*j,D) for i,ei in enumerate(e))%D
            L=math.lcm(L,gcd(D,v))
        G=R[t][3]; lcm_ok+= (L==G)
        if t==3:
            u,v_=e[1],e[2]; m=-min(0,u,v_)
            U,V,O=2**(u+m),2**(v_+m),2**m
            N3=(U*U+V*V+O*O-U*V-U*O-V*O)
            explicit_ok+= (N3==abs(R[3][2]))
        betas.append(D//g)
    out.append((t,r,len(rows),ng,nm,lcm_ok,explicit_ok,min(b for b in betas if b>1)))
print("t r words g>1 g_is_2^m-1 conjugateLaw_ok N3formula_ok min_beta(aperiodic)")
for o in out: print(o)
# examples where g != G for t=3
for r in (4,5,7,10):
    rows,D,B=RES[(3,r)]
    for R in rows:
        gd,Dd,N,G,_=R[3]
        if G!=gd: print(r,R['w'],'e=',R['e'],'g=',gd,'G=',G,'N=',N)

# ── cell 4 · run_d8f4j4q0xsfxvfh0rh3xkzdmk7 · succeeded ─────────────────────────────────────────────

viol=0; births=[]
for r in range(3,11):
    rows,D,B=RES[(3,r)]; a=2**r-1
    for R in rows:
        e=R['e']; E=max(e)-min(e); beta=D//R['g']
        m=-min(e); U,V,O=2**(e[1]+m),2**(e[2]+m),2**m
        N3=U*U+V*V+O*O-U*V-U*O-V*O
        if N3 and N3>=2*4**E: viol+=1        # N3 < 2*4^E
        if R['per']==3 and N3 and not (beta>=D//N3): viol+=1
        if R['per']==3 and beta<=255 and gcd(beta,2*a)==1:
            births.append((r,R['w'],R['e'],E,beta))
            if E<r-3: viol+=1
print("violations",viol)
for b in births: print(b)
# Mersenne-form among g>1
for r in range(3,11):
    rows,D,B=RES[(3,r)]
    gs=[R['g'] for R in rows if R['g']>1]
    print(r, 'D3 =',sp.factorint(D), 'g>1:',len(gs),'non-Mersenne:',sorted(set(g for g in gs if not is_mers(g))))

# ── cell 5 · run_r0pg0pt1w4gc3rg9krzwq53j7w · succeeded ─────────────────────────────────────────────

from sympy.ntheory import n_order
for r in range(3,11):
    D=RES[(3,r)][1]
    print(r,{p:n_order(2,p) for p in sp.factorint(D)})

# ── cell 6 · run_djqr1bbmmmnzs1vc4j67h70232 · succeeded ─────────────────────────────────────────────

import itertools, math, sympy as sp
from math import gcd
X=sp.symbols('X')
CYC={}
def cyc(d):
    if d not in CYC: CYC[d]=[int(c) for c in sp.Poly(sp.cyclotomic_poly(d,X),X).all_coeffs()[::-1]]
    return CYC[d]
def prem(f,P):
    f=f[:]; n=len(P)-1
    for i in range(len(f)-1,n-1,-1):
        c=f[i]
        if c:
            for j in range(n+1): f[i-n+j]-=c*P[j]
    return (f+[0]*n)[:n]
def mulmod(f,g,P):
    h=[0]*(len(f)+len(g)-1)
    for i,a_ in enumerate(f):
        for j,b_ in enumerate(g): h[i+j]+=a_*b_
    return prem(h,P)
def norm(f,P):
    n=len(P)-1; fr=prem(f,P)
    cols=[mulmod(fr,[0]*i+[1],P) for i in range(n)]
    return int(sp.Matrix(n,n,lambda i,j: cols[j][i]).det())
def blocks(t,x):
    y=x-1; out={}
    for d in sp.divisors(t):
        if d==1: continue
        cs=cyc(d); ph=len(cs)-1
        out[d]=sum(c*x**j*y**(ph-j) for j,c in enumerate(cs))
    return out
def necklaces(t,k):
    seen=set()
    for w in itertools.product(range(1,k),repeat=t-1):
        s=sum(w)
        if s>=k: continue
        w=w+(k-s,)
        c=min(w[i:]+w[:i] for i in range(t))
        if c in seen: continue
        seen.add(c); yield c
def vp(n,p):
    if n==0: return 10**9
    v=0
    while n%p==0: n//=p; v+=1
    return v
stats=[]
for t,rs in [(3,range(3,11)),(4,range(3,9)),(5,range(3,6)),(6,range(3,5)),(7,[3]),(8,[3])]:
    for r in rs:
        x=2**r; a=x-1; D=x**t-a**t; B=blocks(t,x)
        fac={d:sp.factorint(Dd) for d,Dd in B.items()}
        nw=0; thm_fail=0; lcm_eq=0; nblk=0; bound_fail=0; sinb_fail=0; twoconj=0
        for w in necklaces(t,r*t):
            nw+=1
            s=[sum(w[:i]) for i in range(t)]
            C=sum(a**(t-1-i)*2**s[i] for i in range(t)); g=gcd(C,D); beta=D//g
            e=[s[i]-r*i for i in range(t)]; m=-min(e); F=[2**(ei+m) for ei in e]; S=sum(F)
            best=1
            for d,Dd in B.items():
                N=norm(F,cyc(d)); nblk+=1
                # refined conjugate law, primes p not dividing t
                for p,k in fac[d].items():
                    if t%p==0: continue
                    rho=x*pow(a,-1,p**k)%p**k
                    vs=[]
                    for j in range(1,d):
                        if math.gcd(j,d)!=1: continue
                        val=sum(Fi*pow(rho,i*j,p**k) for i,Fi in enumerate(F))%p**k
                        vs.append(min(k,vp(val,p)))
                    vG=min(k,vp(abs(N),p)) if N else k
                    # exact formula: v_p(gcd(D_d,N)) = min(k, sum_j v_j) with v_j=min(k,v_p F(zeta^j)) 
                    if vG!=min(k,sum(vs)): thm_fail+=1
                    if not (max(vs)<=vG<=sum(vs) or vG==k): thm_fail+=1
                    if sum(1 for v in vs if v>0)>=2: twoconj+=1
                    # own word: v_p(gcd(C,D_d)) equals v for j=1
                    if min(k,vp(C,p))!=vs[0]: thm_fail+=1
                if N:
                    lb=-(-Dd//abs(N))
                    if beta<lb: bound_fail+=1
                    best=max(best,lb)
                    ph=len(cyc(d))-1
                    lb2=((2*a*math.sin(math.pi/d)-1)/S)**ph
                    if beta<lb2*(1-1e-12): sinb_fail+=1
                    if abs(N)>S**ph: bound_fail+=1
        stats.append((t,r,nw,thm_fail,twoconj,bound_fail,sinb_fail))
print("t r words conj_law_fail primes_with_2conjugates bound_fail sin_bound_fail")
for s in stats: print(s)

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
__variables__(keep=0, names="S a b e j m r s t v w", back=0)

# ── cell 7 · run_p3q98667zcc2bq66t7qwgtad7h · succeeded ─────────────────────────────────────────────

import math, time
from fractions import Fraction
from math import gcd
def lnB(a,b):
    return sum(math.log((a*n+b)/((a+1)*n)) for n in range(1,b,2))
def Jbound(a,b,LB):
    s=0.0; j=0; n=b+2
    while True:
        s+=math.log1p((n-b)/(a*n+b))
        if s>LB+1e-9: return j
        j+=1; n+=2
res={}; found=[]; t0=time.time()
for r in (10,11,12):
    a=2**r-1; tot=0; maxJ=0; steps_max=0
    for b in range(1,256,2):
        if gcd(a,b)!=1: continue
        LB=lnB(a,b); J=Jbound(a,b,LB); tmax=J+(b-1)//2; maxJ=max(maxJ,tmax)
        for m in range(1,b,2):
            n=m; S=0.0; steps=0
            while True:
                v=a*n+b; q=(v&-v).bit_length()-1; n=v>>q; steps+=1
                if n==m: found.append((r,b,m,steps)); break
                if n<m or n==b or steps>tmax: break
                if n>b:
                    S+=math.log1p((n-b)/(a*n+b))
                    if S>LB+1e-9: break
            steps_max=max(steps_max,steps); tot+=1
    res[r]=(tot,maxJ,steps_max)
    print(r,'orbits',tot,'max t bound',maxJ,'longest trace',steps_max, round(time.time()-t0,1),'s')
from collections import Counter
print(Counter((r,st) for r,b,m,st in found))

# ── cell 8 · run_1mkbmaq2066cxw4ttav6w2j65y · succeeded ─────────────────────────────────────────────

import os
for r in (13,14,15,16):
    a=2**r-1; tot=0; maxJ=0; steps_max=0
    for b in range(1,256,2):
        if gcd(a,b)!=1: continue
        LB=lnB(a,b); J=Jbound(a,b,LB); tmax=J+(b-1)//2; maxJ=max(maxJ,tmax)
        for m in range(1,b,2):
            n=m; S=0.0; steps=0
            while True:
                v=a*n+b; q=(v&-v).bit_length()-1; n=v>>q; steps+=1
                if n==m: found.append((r,b,m,steps)); break
                if n<m or n==b or steps>tmax: break
                if n>b:
                    S+=math.log1p((n-b)/(a*n+b))
                    if S>LB+1e-9: break
            steps_max=max(steps_max,steps); tot+=1
    res[r]=(tot,maxJ,steps_max)
    print(r,'orbits',tot,'max t bound',maxJ,'longest trace',steps_max, round(time.time()-t0,1),'s')
os.makedirs('ray_proof',exist_ok=True)
with open('ray_proof/ray_min_trace_census.txt','w') as fh:
    fh.write('r orbits t_bound longest_trace\n')
    for r,v in sorted(res.items()): fh.write(f'{r} {v[0]} {v[1]} {v[2]}\n')
    fh.write('cycles found (r,b,min,t):\n')
    for f in found: fh.write(str(f)+'\n')
print(found)

# ── A separate Python from here: the variables above aren't in it ──
__variables__(keep=0, names="C D L N X _ a b beta d e f found g k lb n o out q r t viol x", back=0)

# ── cell 9 · run_3cf38nq2q2nh31a1mad8zd3f47 · failed — kept as far as the statement that failed in the chat, since later cells may use what it set before that; a re-run prints its error and goes on ──
try:

    import mpmath as mp
    mp.mp.dps=600
    out=[]
    for r in range(10,17):
        a=2**r-1
        lam=mp.log(1+mp.mpf(1)/a)/mp.log(2)
        tmin=int(mp.floor(1/lam))+1          # e<=-1 needs t>1/lambda
        lna=float(mp.log(a))
        # Laurent 2008 Cor.2: log|L| >= -25.2*max(log b'+0.38,10)^2*logA1*logA2, logA1=log a, logA2=1, b'=t+k/log a, k<=t*log2(a)+1
        def lower(t):
            bp=t*(1+1/math.log(2))+1/lna
            X=max(math.log(bp)+0.38,10.0)
            return -25.2*X*X*lna
        def upper(t): # log of epsilon_t = 2*255*2^-t
            return math.log(510)-t*math.log(2)
        T0=tmin
        while upper(T0)>=lower(T0): T0+=1
        # check no larger t fails (monotone): sample
        assert all(upper(t)<lower(t) for t in range(T0,T0*50,T0//7+1))
        # continued fraction of lambda
        x=lam; q_prev,q=0,1; qs=[]; 
        for _ in range(200):
            ai=int(mp.floor(x)); q_prev,q=q,ai*q+q_prev; qs.append(q)
            if q>T0: break
            x=1/(x-ai)
        qn1=q  # first denominator > T0
        minnorm_lb=mp.mpf(1)/(2*qn1)   # ||t*lam|| >= 1/(2 q_{n+1}) for t < q_{n+1}
        eps=510*mp.mpf(2)**(-tmin)
        ok = minnorm_lb>eps
        out.append((r,tmin,T0,qn1,float(mp.log10(minnorm_lb)),float(mp.log10(eps)),ok))
except Exception:
    __import__("builtins").print("cell 9 failed; going on:", __import__("builtins").ascii(__import__("sys").exc_info()[1]))

# ── cell 10 · run_wafdqe9ybv0png3dpb9v372sgj · succeeded ────────────────────────────────────────────

import math, mpmath as mp
mp.mp.dps=600
out=[]
for r in range(10,17):
    a=2**r-1
    lam=mp.log(1+mp.mpf(1)/a)/mp.log(2)
    tmin=int(mp.floor(1/lam))+1
    lna=math.log(a)
    def lower(t):
        bp=t*(1+1/math.log(2))+1/lna
        X=max(math.log(bp)+0.38,10.0)
        return -25.2*X*X*lna
    def upper(t): return math.log(510)-t*math.log(2)
    T0=tmin
    while upper(T0)>=lower(T0): T0+=1
    assert all(upper(t)<lower(t) for t in range(T0,T0*50,T0//7+1))
    x=lam; q_prev,q=0,1
    for _ in range(300):
        ai=int(mp.floor(x)); q_prev,q=q,ai*q+q_prev
        if q>T0: break
        x=1/(x-ai)
    minnorm_lb=mp.mpf(1)/(2*q)
    eps=510*mp.mpf(2)**(-tmin)
    out.append((r,tmin,T0,q,round(float(mp.log10(minnorm_lb)),1),round(float(mp.log10(eps)),1),bool(minnorm_lb>eps)))
print("r  t_min(=floor(1/lam)+1)  T0(Laurent)  q_{n+1}>T0  log10 min||t lam||  log10 eps  ok")
for o in out: print(o)

# ── cell 11 · run_43fv192pvngf1hrefe3pvb2z6a · succeeded ────────────────────────────────────────────

from math import gcd
found=[]; viol=0
for r in range(3,13):
    a=2**r-1
    for t in range(2,61):
        for c in range(1,2*r+2):
            for L in range(1,t*r+r+2):
                if L==c: continue
                k=c*(t-1)+L; D=2**k-a**t
                if D<=0: continue
                C=sum(a**(t-1-i)*2**(c*i) for i in range(t))
                g=gcd(C,D); beta=D//g
                if beta>255 or gcd(beta,2*a)!=1: continue
                for b in range(beta,256,2*beta):
                    if gcd(a,b)!=1: continue
                    n0=b*C//D; found.append((r,t,c,L,k-r*t,b,n0))
                    # lemma: n0 >= least positive residue => Lambda bound
                    N=c*(t-1)+1; d=a-2**c
                    lb=(2**N-b)/d if d>0 else (2**N+b)/(-d)
                    if 2**N>b and n0<lb-1e-9: viol+=1
print("violations of 2-adic lower bound:",viol)
from collections import Counter
print(Counter((r,t) for r,t,*_ in found))
print([f for f in found if f[1]>=3][:12])

# ── A separate Python from here: the variables above aren't in it ──
__variables__(keep=0, names="B C D X a b beta betas c d e f j k p r s summary t tmax w", back=0)

# ── cell 12 · run_51h5jb9v05t1n4dxqc418wp0sw · succeeded ────────────────────────────────────────────

import itertools, math
from math import gcd
from collections import defaultdict, Counter
def spectrum(r,X,tmax):
    a=2**r-1
    mu=math.log2(1+(X-1)/2**r)
    W=[]  # (t,k,e,word,beta)
    for t in range(1,tmax+1):
        kmin=math.floor(t*math.log2(a))+1
        kmax=math.floor(t*math.log2(a+X))
        seen=set()
        for k in range(kmin,kmax+1):
            D=2**k-a**t
            if D<=0: continue
            for w in itertools.product(range(1,k),repeat=t-1):
                s=sum(w)
                if s>=k: continue
                w=w+(k-s,)
                c=min(w[i:]+w[:i] for i in range(t))
                if c in seen: continue
                seen.add(c)
                if any(c==c[p:]+c[:p] for p in range(1,t) if t%p==0): continue  # primitive only
                ss=[sum(c[:i]) for i in range(t)]
                C=sum(a**(t-1-i)*2**ss[i] for i in range(t))
                beta=D//gcd(C,D)
                if beta<=X: W.append((t,k,k-r*t,c,beta))
    return W
r=10; X=65536
W=spectrum(r,X,4)
a=2**r-1
print(len(W),'primitive words with beta<=',X)
for t in range(1,5):
    Wt=sorted([w for w in W if w[0]==t],key=lambda z:z[4])
    print('t=',t,'count',len(Wt),'smallest betas:',[(w[4],w[3],'e=%d'%w[2]) for w in Wt[:6]])

# ── cell 13 · run_skgq6dwep24qpqg89tctehs4n7 · succeeded ────────────────────────────────────────────

a=2**10-1; X=65536
for t in range(1,5):
    kmin=math.floor(t*math.log2(a))+1; kmax=math.floor(t*math.log2(a+X))
    print(t,kmin,kmax, sum(math.comb(k-1,t-1) for k in range(kmin,kmax+1)))

# ── cell 14 · run_4sypp467v6dpajeja80rcer807 · succeeded ────────────────────────────────────────────

for w in sorted(W,key=lambda z:(z[0],z[4])): print(w)
def summary(r,X,tmax,W):
    a=2**r-1
    print(f'--- r={r}, b<={X}, t<={tmax}: {len(W)} primitive words')
    for t in range(1,tmax+1):
        Wt=sorted([w for w in W if w[0]==t],key=lambda z:z[4])
        es=Counter(w[2] for w in Wt)
        print(' t=%d words=%d first beta=%s e-dist=%s'%(t,len(Wt),Wt[0][4] if Wt else None,dict(sorted(es.items()))))
    # systems with cycles
    pure=[b for b in range(1,X+1,2) if gcd(a,b)==1]
    for B in [2**j for j in range(4,20) if 2**j<=X]:
        ps=[b for b in pure if b<=B]
        withc=sum(1 for b in ps if any(b%w[4]==0 and w[4]>1 for w in W))
        ncyc=sum(sum(1 for w in W if b%w[4]==0) for b in ps)
        t3=sum(1 for b in ps if any(b%w[4]==0 for w in W if w[0]>=3))
        print('  B=%6d pure b=%5d  with a non-fixed cycle=%5d  with t>=3 cycle=%5d  mean cycles/system=%.3f'%(B,len(ps),withc,t3,ncyc/len(ps)))
W4=spectrum(4,4096,5); summary(4,4096,5,W4)
W6=spectrum(6,16384,4); summary(6,16384,4,W6)
summary(10,65536,4,W)

