# local-extremal words (1^(t-1), k-t+1) and filtered layer channels for 7n+45 (and divisors)
import sys
from math import log2,gcd
a=7;L_MAX=int(sys.argv[1])
la=log2(a)
for b in (1,3,5,9,15,45):
    hits=[]
    for t in range(1,L_MAX):
        k0=int(t*la)+1
        for k in range(k0,min(L_MAX-t,k0+int(log2(10*b))+2)+1):   # positive: D <= b*Cmin forces 2^k < 7^t (1 + 5b) roughly
            D=2**k-a**t
            if D<=0: continue
            Cmin=(a**t-2**t)//(a-2)
            if (b*Cmin)%D==0: hits.append((t,k,t+k,b*Cmin//D))
    print(f'7n+{b}: positive local-extremal closures for L<={L_MAX}:',hits)
