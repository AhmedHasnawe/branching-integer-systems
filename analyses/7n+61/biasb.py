# Saw-knot bias test at residue 0 for 7n+45: lattice pairs (45 | D), every prime p | D/45 with p <= PMAX.
# Counts ALL words (q_i>=1, sum k) by C mod p with exact dynamic programming.
import numpy as np, sys
from math import comb, log2
a=7;b=int(sys.argv[3]) if len(sys.argv)>3 else 45;PMAX=int(sys.argv[1]) if len(sys.argv)>1 else 40000; LMAX=int(sys.argv[2]) if len(sys.argv)>2 else 100
def factor(n):
    f=[];p=2
    while p*p<=n and p<10**6:
        while n%p==0: f.append(p); n//=p
        p+=1
    if n>1: f.append(n)
    return f
def dist(t,k,p):
    r=np.arange(p); cnt=np.zeros((k+1,p),dtype=object if comb(k-1,t-1)>2**62 else np.int64); cnt[0,0]=1
    for j in range(t):
        new=np.zeros_like(cnt)
        for d in range(k):
            v=cnt[d]
            if not v.any(): continue
            perm=(a*r+pow(2,d,p))%p; w=np.zeros_like(v); w[perm]=v
            if j<t-1: new[d+1:k]+=w
            else: new[k]+=w
        cnt=new
    return cnt[k]
print('t,k,L,sign,eps_over_t,p,words,hits0,expected,ratio,z_vs_other_residues,rank_of_0')
for L in range(4,LMAX+1):
    for t in range(2,L):
        k=L-t
        if k<t: continue
        D=2**k-a**t
        if D==0 or abs(D)%b: continue
        M=abs(D)//b
        for p in sorted(set(factor(M))):
            if p>PMAX or p<3: continue
            c=dist(t,k,p).astype(float); W=comb(k-1,t-1)
            mu=(W-c[0])/(p-1); sd=np.std(c[1:])
            rank=int((c[1:]<c[0]).sum())/(p-1)
            print(f"{t},{k},{L},{1 if D>0 else -1},{(k-t*log2(a))/t:.5f},{p},{W},{int(c[0])},{W/p:.2f},{c[0]/(W/p):.4f},{(c[0]-mu)/sd if sd>0 else 0:.3f},{rank:.4f}")
        sys.stdout.flush()
