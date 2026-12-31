import sys; sys.argv=['x']
exec(open('expectation_counts.py').read().split("tot=[0,0]")[0])
phi={1:1,3:2/3,5:4/5,9:2/3,15:8/15,45:8/15}
actual={(1,1):1,(1,-1):0,(3,1):0,(3,-1):2,(5,1):2,(5,-1):1,(9,1):1,(9,-1):2,(15,1):1,(15,-1):0,(45,1):0,(45,-1):0}
G=[0,0,0,0]
for b in (1,3,5,9,15,45):
  for s in (1,-1):
    e1=e2=0
    for t in range(1,300):
        for k in range(t,300-t+1):
            D=2**k-a**t
            if D*s<=0 or abs(D)%b: continue
            n=P(t,k)
            if n==0: continue
            e=n*b/abs(D)*phi[b] if abs(D)>b else n*phi[b]
            if t==1: e1+=min(e,1)
            else: e2+=e
    G[0 if s>0 else 2]+=e1; G[1 if s>0 else 3]+=e2
    print(f'7n+{b} sign {s:+d}: E(t=1) {e1:.2f}  E(t>=2) {e2:.2f}  found native {actual[(b,s)]}')
print('totals pos t=1 %.2f t>=2 %.2f | neg t=1 %.2f t>=2 %.2f'%tuple(G))
