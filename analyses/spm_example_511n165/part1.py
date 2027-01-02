from math import gcd, log2
from fractions import Fraction as Fr
a,b,r=511,165,9
def v2(x): return (x&-x).bit_length()-1
def T(x):
    y=a*x+b;q=v2(y);return y>>q,q
res=[(b<<j)%a for j in range(r)]
lifts=[v if v%2 else v+a for v in res]
print('residues',res); print('lifts',lifts)
assert a*b+b==b<<r
states=sorted({u+2*a*h for u in lifts for h in range(400)}-{b})
print('first states',states[:8])
P=Fr(1);Ps=[]
for i,u in enumerate(states[:6]):
    P*=Fr(a*u+b,(a+1)*u);Ps.append(P);print(i+1,u,P,float(P))
# H and U
P=Fr(1);U=Fr(1);H=None
for j,u in enumerate(states,1):
    P*=Fr(a*u+b,(a+1)*u)
    if u<b: U=P
    if P<1: H=j-1;break
print('U',U,float(U),'H',H)
for m in [85,149]:
    x=m;k=0;path=[m]
    for t in range(1,H+1):
        x,q=T(x);k+=q;path.append((q,x))
        if x<=m: break
    print(m,path[:12],'t',t,'k',k)
# words (2,18)
D=2**18-a*a;print('D',D)
for q in range(1,10):
    C=a+2**q;g=gcd(C,D);G=gcd(b*C,D)
    print(q,18-q,C,g,G,D//G,Fr(b*C,D), 2**gcd(10,q+1)-1)
print('native b=33:', Fr(33*(a+16),D))
# first layer below ray
t=1
while not a**t<2**(r*t-1): t+=1
print('t0',t,'L0',(r+1)*t-1, a**(t-1)>2**(r*(t-1)-1))
