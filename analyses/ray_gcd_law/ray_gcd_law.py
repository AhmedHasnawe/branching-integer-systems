#!/usr/bin/env python3
# Claude Science — the python cells of one conversation, exported 2027-01-01 21:27 UTC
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

