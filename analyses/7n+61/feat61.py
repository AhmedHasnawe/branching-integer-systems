import csv,sys
from math import log2,gcd
a=7;b=int(sys.argv[2]);k0=log2(7)
def v2(n):
    n=abs(n); c=0
    if n==0: return 10**9
    while n%2==0: n//=2;c+=1
    return c
def Cw(q):
    C=0;d=0
    for x in q: C=C*a+(1<<d); d+=x
    return C
def Cmax_layer(L):
    best=None
    for t in range(1,L):
        k=L-t
        if 2**k<=a**t: continue
        v=a**(t-1)+2**(k-t+1)*(a**(t-1)-2**(t-1))//(a-2)
        best=v if best is None else max(best,v)
    return best
rows=list(csv.DictReader(open(sys.argv[1])))
out=[]
for r in rows:
    q=list(map(int,r['word_from_min'].split())); t=len(q);k=sum(q);L=t+k;s=int(r['sign'])
    x=int(r['min']); el=[x]
    for v in q[:-1]:
        y=a*x+b; x=y>>v if y>0 else -((-y)>>v); el.append(x)
    m=sum(1 for v in q if v>=2)
    runs=[v2(5*e+b) for e in el]   # block law: v2(5x+45)=v2(x+9)
    mu=sum(runs)/t if max(runs)<10**9 else float("inf")
    D=2**k-a**t
    rots=[q[i:]+q[:i] for i in range(t)]
    Cs=[Cw(r_) for r_ in rots]
    locext = any(r_==[1]*(t-1)+[k-t+1] for r_ in rots)
    cmin=(a**t-2**t)//(a-2); cmax=a**(t-1)+2**(k-t+1)*(a**(t-1)-2**(t-1))//(a-2)
    chan='-'
    if D>0:
        CL=Cmax_layer(L)
        chan='lower' if min(Cs)==1 else ('upper' if max(Cs)==CL else 'intermediate')
        region='below' if b*cmax<D else ('all-above' if D<=b*cmin else 'mixed')
    else: region='D<0'
    eps=k-t*k0
    # block-law check: inside a run the valuations go r, r-1, ..., 1 and letters are 1 until the run ends
    ok=True
    for i in range(t):
        r_=runs[i]
        if r_>=2 and q[i]!=1: ok=False
    out.append(dict(min=r['min'],sign=s,t=t,k=k,L=L,beta=r['beta'],cls=r['cls'],scale=r['scale'],block=r['block'],
        grade=m,mu=round(mu,3),kappa=round(k/t,4),eps=round(eps,4),eps_over_t=round(eps/t,5),
        local_extremal=locext,channel=chan,region=region,blocklaw_ok=ok,D=D,word=' '.join(map(str,q)),elements=' '.join(map(str,el))))
w=csv.DictWriter(sys.stdout,fieldnames=list(out[0].keys())); w.writeheader(); [w.writerow(o) for o in out]
