import sys; sys.argv=['x']
exec(open('expectation_counts.py').read().split("tot=[0,0]")[0])
import json
res={}
for b in (61,67,71,73,79,83,89,97):
  for s in (1,-1):
    e=0;cum=[]
    for t in range(1,400):
        for k in range(t,400-t+1):
            D=2**k-a**t
            if D*s<=0 or abs(D)%b: continue
            n=P(t,k)
            if n==0: continue
            ee=(n*b/abs(D) if abs(D)>b else n)*(1-1/b)
            e+=ee; cum.append((t+k,t,k,ee))
    res[(b,s)]=(e,sorted(cum))
    top=sorted(cum,key=lambda x:-x[3])[:3]
    print(b,s,'E_nat %.3f'%e,'top pairs',[(L,t,k,round(x,3)) for L,t,k,x in top],'E beyond L=50 %.4f'%sum(x[3] for x in cum if x[0]>50))
json.dump({f"{b},{s}":v[1] for (b,s),v in res.items()},open('survey_E.json','w'))
