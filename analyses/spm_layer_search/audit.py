"""Independent checks of support, words, archived data and signed search results."""
from math import gcd,prod
from itertools import combinations
from pathlib import Path
import csv,sys
from ray import allowed,step

if not __debug__: raise RuntimeError("Run without -O")
def write(name,fields,rows):
    with open(name+'.csv','w',newline='') as f:
        w=csv.writer(f); w.writerow(fields.split(',')); w.writerows(rows)

def read(name):
    with open(name+'.csv') as f:
        return [tuple(map(int,row)) for row in list(csv.reader(f))[1:]]

def coeff(a,q):
    c=d=0
    for j in q:
        c=a*c+2**d;d+=j
    return c,2**d-a**len(q)

def verify(a,b,q):
    c,d=coeff(a,q)
    assert d and b*c%d==0
    x=b*c//d
    assert x%2 and x>0
    states=[]
    for u in q:
        states.append(x)
        x,j=step(x,a,b)
        assert j==u
    assert x==states[0] and len(set(states))==len(states)
    return min(states)

def short(r):
    a=2**r-1
    B=allowed(a)
    hits=set()
    for t in range(1,5):
        best=None; count=0
        for k in range((a**t).bit_length(),((a+max(B))**t).bit_length()):
            for p in combinations(range(1,k),t-1):
                q=tuple(y-x for x,y in zip((0,)+p,p+(k,)))
                if any(q>=q[i:]+q[:i] for i in range(1,t)): continue
                c,d=coeff(a,q)
                beta=d//gcd(d,c)
                if k==r*t:
                    count+=1
                    if not best or beta<best[0]: best=(beta,q)
                if beta<=255:
                    for b in B:
                        if b%beta==0:
                            m=verify(a,b,q)
                            hits.add((r,1,b,m,t,k))
        assert best
        minima.append((r,t,count,best[0],' '.join(map(str,best[1]))))
    return hits

minima=[];data=[];layers=[];shortlist=set()
for r in range(2,14):
    a=2**r-1
    if r<=7:
        seen=set()
        for line in Path('census/c_%d_1.txt'%a).read_text().splitlines():
            A,b,s,t,k,*q=map(int,line.split()[1:])
            assert A==a and b in allowed(a) and s==1 and t==len(q) and k==sum(q)
            assert t+k<=(300 if r==2 else 1000)
            row=(r,s,b,verify(a,b,q),t,k)
            assert row not in seen
            seen.add(row)
        data.extend(sorted(seen))
        print('Archived',r,len(seen),sum(k==r*t for _,_,b,m,t,k in seen))
    if r>=5:
        out=short(r)
        if r<=7:assert out=={row for row in seen if row[4]<=4}
        else:shortlist.update(out)
    if r>=8:
        t=1
        while a**t>1<<(r*t-1):t+=1
        print('First admissible e<0:',r,t,t*(r+1)-1)
        assert out=={(r,1,b,b,1,r) for b in allowed(a)} | {
            (R,1,b,m,2,u+v) for R,b,m,n,u,v in read('ray_cycles') if r==R}

write('support_minima','r,t,primitive_necklaces,beta,witness',minima)
write('archive_positive','r,sign,b,minimum_abs,t,k',data)
if '--structural' in sys.argv:sys.exit()
fresh=read('cycles')
assert len(fresh)==len(set(fresh))
assert {x for x in fresh if x[1]==1}=={x for x in shortlist if x[0]<=12}
assert {x for x in fresh if x[1]==-1}=={(8,-1,255-2**q,1,1,q) for q in range(1,8)}|{(9,-1,255,1,1,8)}
coverage=read('coverage')
assert len(coverage)==10 and {(x[0],x[1]) for x in coverage}=={(r,s) for r in range(8,13) for s in (1,-1)}
for r,s,L,Z,T,N,steps,drops,height,limit,hits in coverage:
    assert L==[10000,10000,10000,20000,40000][r-8]
    assert N==drops+height+limit+hits
    assert hits==sum(row[:2]==(r,s) for row in fresh)
    a=2**r-1
    # Alternative count: enumerate residue representatives via inverses.
    total=0
    for b in allowed(a):
        for j in range(1,r+1):
            v=s*b*pow(2,-j,a)%a
            if not v%2:v+=a
            total+=max(0,1+(Z*b-v)//(2*a))
    assert total==N
    for R,S,b,m,t,k in fresh:
        if (R,S)!=(r,s): continue
        assert m<=Z*b and t<=T and t+k<=L
        x=m; q=[]
        for i in range(t):
            x,j=step(x,a,s*b); q.append(j)
            if i<t-1:assert x>m
        assert x==m and sum(q)==k and verify(a,s*b,q)==m
print('Starts, steps, returns',*[sum(row[i] for row in coverage) for i in (5,6,10)])
for r in range(2,13):
    rows=[z for z in data+fresh if z[0:2]==(r,1)]
    for L in sorted({t+k for _,_,b,m,t,k in rows}):
        group=[(t,k) for _,_,b,m,t,k in rows if t+k==L]
        layers.append((r,L,len(group),sum(k==r*t for t,k in group),sum(k!=r*t for t,k in group)))
    print(r,len(rows),len([x for x in layers if x[0]==r]))
write('layers','r,L,cycles,on_ray,off_ray',layers)
