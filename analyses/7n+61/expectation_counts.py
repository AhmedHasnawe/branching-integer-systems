from math import comb,gcd,log2
def mob(n):
    r=1;p=2
    while p*p<=n:
        if n%p==0:
            n//=p
            if n%p==0: return 0
            r=-r
        p+=1
    return -r if n>1 else r
def P(t,k):
    g=gcd(t,k); return sum(mob(d)*comb(k//d-1,t//d-1) for d in range(1,g+1) if g%d==0)//t
a=7
bins=[(1,12),(13,42),(43,100),(101,300),(301,1000)]
def E(b,sign,nat,Lmax=400):
    out=[0.0]*len(bins); first=None
    for t in range(1,Lmax):
        for k in range(t,Lmax-t+1):
            D=2**k-a**t
            if D*sign<=0: continue
            if nat and abs(D)%b: continue
            n=P(t,k)
            if n==0: continue
            e=min(n*gcd(abs(D),b)/abs(D), n)
            if nat and first is None or (nat and t+k<first[0]): first=(t+k,t,k)
            for i,(lo,hi) in enumerate(bins):
                if lo<=t+k<=hi: out[i]+=e
    return [round(x,3) for x in out],round(sum(out),3),first
tot=[0,0]
for b in (1,3,5,9,15,45):
  for s in (1,-1):
    o,S,f=E(b,s,True); tot[s<0]+=S; print(f'7n+{b} {s:+d} E_native {o} sum {S} first possible native (L,t,k) {f}')
print('sum of native expectations over divisors (= expected all cycles of 7n+45): pos %.2f neg %.2f'%tuple(tot))
