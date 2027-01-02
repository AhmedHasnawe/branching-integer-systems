"""Exact window, period cap H_d and minimum bound Z_d for deficit d in 511n+165."""
import sys
a,b,r=511,165,9
DMAX=int(sys.argv[1]) if len(sys.argv)>1 else 10
lifts=[(b<<j)%a for j in range(r)]; lifts=[v if v%2 else v+a for v in lifts]
states=sorted({u+2*a*h for u in lifts for h in range(1000)}-{b})
# integer prefix products: P_t = num_t/den_t
num=[1];den=[1]
for u in states[:4000]:
    num.append(num[-1]*(a*u+b)); den.append(den[-1]*(a+1)*u)
rows=[]
for d in range(1,DMAX+1):
    tmin=1
    while not a**tmin < 2**(r*tmin-d): tmin+=1          # sign: need 2^k>a^t with k=rt-d
    Hd=1
    while (num[Hd+1]<<d) >= den[Hd+1]: Hd+=1           # P_t >= 2^-d  iff t<=Hd (P decreasing after 2 states)
    assert Hd>=3
    # integer Z with 2^k Z^t >= (aZ+1)^t for every t in window  => m <= Z b
    def ok(Z): return all((Z**t<<(r*t-d)) >= (a*Z+1)**t for t in range(tmin,Hd+1))
    lo,hi=1,1
    while not ok(hi): hi*=2
    while lo<hi:
        mid=(lo+hi)//2
        if ok(mid): hi=mid
        else: lo=mid+1
    rows.append((d,tmin,Hd,lo)); print(d,tmin,Hd,lo,flush=True)
with open('windows.csv','w') as f:
    f.write('d,t_min,H_d,Z\n')
    for row in rows: f.write(','.join(map(str,row))+'\n')
