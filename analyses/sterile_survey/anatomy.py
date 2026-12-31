# Denominator anatomy of every pair (t,k) of a layer for the root a n + b (h=2, positive side D>0).
# For each pair: D=2^k-a^t, D'=D/gcd(D,b); prime powers q of D' up to QMAX: exact count N_q of words with q|C
# (DP over positions); joint count N_S for S = product of the smallest prime powers with S<=QMAX; rest R=D'/S.
import sys, math, json, time, numpy as np
from sympy import factorint, isprime, n_order
a=int(sys.argv[1]); b=int(sys.argv[2]); L0=int(sys.argv[3]); L1=int(sys.argv[4]); out=sys.argv[5]
QMAX=int(sys.argv[6]) if len(sys.argv)>6 else 100000
def count_div(t,k,q):
    if q==1: return float(math.comb(k-1,t-1))
    dp=[np.zeros(q) for _ in range(t+1)]
    dp[1][pow(a,t-1,q)]=1.0
    for p in range(1,k):
        tp=pow(2,p,q)
        for i in range(min(t-1,p),0,-1):
            c=(pow(a,t-1-i,q)*tp)%q
            dp[i+1]+=np.roll(dp[i],c)
    return dp[t][0]
rows=[]; T0=time.time()
for L in range(L0,L1+1):
    for t in range(1,L):
        k=L-t; D=2**k-a**t
        if D<=0: continue
        N=math.comb(k-1,t-1)
        g=math.gcd(D,b); Dp=D//g
        f=factorint(Dp,limit=10**6)
        small={p:e for p,e in f.items() if p<=10**6 and isprime(p)}
        R=Dp
        for p,e in small.items(): R//=p**e
        pp=sorted([(p**e,p,e) for p,e in small.items()])
        per=[]; S=1; Sl=[]
        for q,p,e in pp:
            rec={'p':p,'e':e,'ord2':int(n_order(2,p)) if p>2 else None}
            if q<=QMAX:
                Nq=float(count_div(t,k,q)); rec['Nq']=Nq; rec['ratio']=Nq*q/N
                if e>=2:
                    Np=float(count_div(t,k,p)); rec['Np']=Np
                if S*q<=QMAX: S*=q; Sl.append(q)
            per.append(rec)
        NS=float(count_div(t,k,S)) if S>1 else float(N)
        Rest=Dp//S
        rows.append(dict(L=L,t=t,k=k,logD=math.log10(D),g=g,logDp=math.log10(Dp),logN=math.log10(N),
            primes=per,S=S,NS=NS,logRest=math.log10(Rest) if Rest>1 else 0.0,
            R_large=str(R) if R>1 else '1', R_isprime=bool(R>1 and isprime(R)),
            E=NS/Rest, single=bool(any(r.get("Nq",1)==0 for r in per)), joint=bool(NS==0), NS_=float(NS)))
    print(L, len(rows), round(time.time()-T0,1), flush=True)
    json.dump(rows,open(out,'w'))
