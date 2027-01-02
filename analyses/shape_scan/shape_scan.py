# # Same-shape scan over many pure systems (Section 10.13)

# *52 of the 57 cells that ran are not in this notebook (5 failed).*

# Claude wrote this code. Read it before you run it.
# 
# - Made with `Python 3.13.18`, `numpy 2.5.3`, `pandas 3.0.5`, `scipy 1.18.1`

# Step 1: cycles of all systems (and a first near-miss pass without the n>=1 restriction).


import subprocess, json, csv, os, time
from math import gcd, comb, log2
from fractions import Fraction as Fr
os.makedirs('shape_scan',exist_ok=True)
def sys_list():
    S=[]
    for a in [3,5,7,15,31,63,127,255,511]:
        for b in range(1,32,2):
            if gcd(a,b)==1:
                S.append((a,b)); S.append((a,-b))
    return S
def step(a,b,n):
    x=a*n+b; v=(x&-x).bit_length()-1; return x>>v, v
def find_cycles(a,b,N=2001,steps=300,cap=1<<60):
    found={}
    for n0 in range(1,N,2):
        n=n0; seen=set()
        for _ in range(steps):
            if n in seen:
                cyc=[];m=n;q=[]
                while True:
                    cyc.append(m); m,v=step(a,b,m); q.append(v)
                    if m==n: break
                i=cyc.index(min(cyc)); q=q[i:]+q[:i]
                found[min(cyc)]=q; break
            seen.add(n); n,_=step(a,b,n)
            if n>cap or n<=0: break
    return found
def metrics(a,b,q):
    t=len(q); best=None
    for r in range(t):
        qq=q[r:]+q[:r]; d=[sum(qq[:i]) for i in range(t)]
        w=[a**(t-1-i)*2**d[i] for i in range(t)]
        C=sum(w); terms=[w[i]*(2**qq[i]-a) for i in range(t)]; D=sum(terms)
        Q=Fr(sum(w[i]*2**qq[i] for i in range(t)),C)
        key=-Fr(b*C,D)
        if best is None or key>best[0]: best=(key,Q,C,D,terms,qq)
    _,Q,C,D,terms,qq=best
    kappa=sum(abs(x) for x in terms)/abs(D)
    return dict(t=t,k=sum(q),L=t+sum(q),Qbar=float(Q),n=float(Fr(b*C,D)),log2_kappa=log2(kappa),
                share_pull=sum(1 for x in qq if 2**x<a)/t,share_push=sum(1 for x in qq if 2**x>a)/t,
                share_ray=sum(1 for x in qq if 2**x==a+1)/t)
def primitive(q):
    t=len(q)
    for d in range(1,t+1):
        if t%d==0 and q==q[:d]*(t//d): return d==t
cyc_rows=[]; near_rows=[]
t0=time.time(); last=None
LMAX={3:26,5:24,7:24}
for a,b in sys_list():
    cy=find_cycles(a,b)
    fert=set()
    for m,q in cy.items():
        r=metrics(a,b,q); r.update(a=a,b=b,min_elem=m,kind='cycle'); cyc_rows.append(r); fert.add(r['L'])
    Lmax=LMAX.get(a,40)
    for L in range(2,Lmax+1):
        best=None
        for t in range(1,L):
            k=L-t; D=2**k-a**t
            if k<t and False: pass
            W=comb(k-1,t-1) if k>=t else 0
            if W==0 or D==0 or (D>0)!=(b>0): continue
            if W>200000 or abs(D)>=2**62: continue
            AD=abs(D)
            out=subprocess.run(['defect/bestword',str(a%AD),str(b%AD),str(t),str(k),str(AD)],capture_output=True,text=True).stdout.split()
            Wc,hits,g,nb=map(int,out[:4]); s=list(map(int,out[4:]))
            if hits>0 or g==0: continue
            lam=AD//g
            if best is None or lam<best[0]: best=(lam,t,k,s)
        if best is None: continue
        lam,t,k,s=best
        q=[s[i+1]-s[i] for i in range(t-1)]+[k-s[-1]]
        r=metrics(a,b,q); r.update(a=a,b=b,layer=L,lam=lam,log2_lam=log2(lam),fertile_layer=int(L in fert),primitive=int(primitive(q)),kind='near')
        near_rows.append(r)
    if a!=last: print(a,b,f"{time.time()-t0:.0f}s",len(cyc_rows),len(near_rows),flush=True); last=a
for name,R in [('cycles',cyc_rows),('near_misses',near_rows)]:
    keys=sorted({k for r in R for k in r})
    with open(f'shape_scan/{name}.csv','w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=keys); w.writeheader(); w.writerows(R)
print("done",len(cyc_rows),"cycles",len(near_rows),"near-miss layers",f"{time.time()-t0:.0f}s")


# Step 2: enumerator restricted to words with n = |b|C/|D| >= 1.


cat > shape_scan/bestword_n1.c <<'E'
// As defect/bestword.c, but only words whose candidate n = |b| C / |D| is at least 1 (|b| C >= |D|) are considered.
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static u64 D,A,B,best,nbest,hits,W,Wok; static long double AB,DD,Af; static int T,K; static u64 pw[128]; static int cur[128],bw[128];
static u64 g(u64 x,u64 y){while(y){u64 r=x%y;x=y;y=r;}return x;}
static void rec(int m,int last,u64 c,long double cf){
  if(m==T){W++; if(cf*AB<DD*(1-1e-12L)) return; Wok++; u64 v=(u64)(((u128)c*B)%D); u64 d=v?g(D,v):D; if(d==D)hits++;
    if(d>best){best=d;nbest=1;for(int i=0;i<T;i++)bw[i]=cur[i];} else if(d==best)nbest++; return;}
  for(int j=last+1;j<=K-1-(T-1-m);j++){cur[m]=j; u64 c2=(u64)(((u128)c*A+pw[j])%D); rec(m+1,j,c2,cf*Af+ldexpl(1.0L,j));} }
int main(int argc,char**argv){u64 a=strtoull(argv[1],0,10);B=strtoull(argv[2],0,10);T=atoi(argv[3]);K=atoi(argv[4]);D=strtoull(argv[5],0,10);AB=strtold(argv[6],0);
  Af=(long double)a; A=a%D;B%=D; DD=(long double)D; pw[0]=1%D; for(int i=1;i<K;i++)pw[i]=(u64)(((u128)pw[i-1]*2)%D); cur[0]=0;
  rec(1,0,1%D,1.0L); printf("%llu %llu %llu %llu %llu",W,Wok,hits,best,nbest); for(int i=0;i<T;i++)printf(" %d",bw[i]); printf("\n"); return 0;}
E
sed -i 's/#include <stdlib.h>/#include <stdlib.h>\n#include <math.h>/' shape_scan/bestword_n1.c
gcc -O2 -o shape_scan/bestword_n1 shape_scan/bestword_n1.c -lm && ./shape_scan/bestword_n1 3 17 7 13 6005 17 && ./shape_scan/bestword_n1 3 17 2 7 119 17


# Step 3: best near miss per layer with n >= 1.

# *A separate Python from here: the variables above aren't in it.*


import subprocess, math, pandas as pd, numpy as np, time
from math import comb, gcd, log2
BIN='shape_scan/bestword_n1'
def metrics(a,b,ex,k):
    t=len(ex); q=[(ex[i+1] if i+1<t else k)-ex[i] for i in range(t)]
    w=[a**(t-1-i)*2**ex[i] for i in range(t)]
    C=sum(w); D=2**k-a**t
    terms=[w[i]*(2**q[i]-a) for i in range(t)]
    assert sum(terms)==D
    Qbar=sum(w[i]*2**q[i] for i in range(t))/C
    return dict(Qbar=Qbar,n=b*C/D,log2_kappa=log2(sum(abs(x) for x in terms)/abs(D)),
        share_pull=np.mean([2**x<a for x in q]),share_push=np.mean([2**x>a for x in q]),share_ray=np.mean([2**x==a+1 for x in q]))
def primitive(ex,k):
    t=len(ex); s=[(ex[(i+1)%t]-ex[i])%k or k for i in range(t)]
    for p in range(1,t):
        if t%p==0 and s==s[p:]+s[:p]: return 0
    return 1
systems=[]
for a in (3,5,7,15,31,63,127,255,511):
    for bb in range(1,32,2):
        if gcd(a,bb)==1: systems+= [(a,bb),(a,-bb)]
Lmax={3:26,5:24,7:24}
rows=[]; t0=time.time(); ncalls=0
for a,b in systems:
    for L in range(2,Lmax.get(a,40)+1):
        best=None; fert=0
        for t in range(1,L):
            k=L-t; D=2**k-a**t
            if D==0 or (D>0)!=(b>0) or k<t: continue
            W=comb(k-1,t-1)
            if W>2e5 or abs(D)>=2**62: continue
            AD=abs(D)
            out=subprocess.run([BIN,str(a%AD),str(abs(b)%AD),str(t),str(k),str(AD),str(abs(b))],capture_output=True,text=True).stdout.split()
            ncalls+=1
            Wt,Wok,hits,g,nb=map(int,out[:5])
            if Wok==0 or g==0: continue
            if hits>0: fert=1; continue
            lam=AD//g
            if best is None or lam<best[0]: best=(lam,t,k,[int(x) for x in out[5:]])
        if best:
            lam,t,k,ex=best
            r=dict(a=a,b=b,L=L,t=t,k=k,lam=lam,log2_lam=log2(lam),fertile_layer=fert,primitive=primitive(ex,k),kind='near')
            r.update(metrics(a,b,ex,k)); rows.append(r)
nm=pd.DataFrame(rows); nm.to_csv('shape_scan/near_misses_n1.csv',index=False)
print(len(nm),'layers',ncalls,'pairs',round(time.time()-t0),'s; min n',round(nm.n.min(),3))


# Step 4: summaries.


import pandas as pd, numpy as np
cy=pd.read_csv('shape_scan/cycles.csv'); nm=pd.read_csv('shape_scan/near_misses_n1.csv')
def fam(a): return {3:'a=3',5:'a=5',7:'a=7 (SPM r=3)'}.get(a,'SPM r=4..9')
# birth layers: L of primitive cycles (cycles.csv lists primitive cycles, one rotation each)
births=cy.groupby(['a','b']).L.apply(set).to_dict()
def lay(r):
    s=births.get((r.a,r.b),set())
    if r.L in s: return 'birth'
    if any(r.L%l==0 for l in s) and r.fertile_layer: return 'repeat'
    return 'sterile' if not r.fertile_layer else 'other'
nm['layer_type']=nm.apply(lay,axis=1)
for d in (cy,nm):
    d['family']=d.a.map(fam); d['sign']=np.where(d.b>0,'b>0','b<0')
    d['log2_nb']=np.log2(d.n.abs()/d.b.abs()); d['log2_meanpull']=d.log2_kappa-d.log2_nb
print(nm.layer_type.value_counts().to_dict())
print("exact kappa law check (log2 mean|pull| >= 0): cycles min",round(cy.log2_meanpull.min(),6),"near",round(nm.log2_meanpull.min(),6))
agg=dict(N=('t','size'),med_log2_kappa=('log2_kappa','median'),q90_log2_kappa=('log2_kappa',lambda s:s.quantile(.9)),
         med_log2_nb=('log2_nb','median'),med_log2_meanpull=('log2_meanpull','median'),pull=('share_pull','mean'),push=('share_push','mean'),ray=('share_ray','mean'))
A=cy.groupby(['family','sign']).agg(**agg).round(2); A['kind']='cycles'
nms=nm[nm.primitive==1]
B=nms.groupby(['family','sign']).agg(**agg,med_log2_lam=('log2_lam','median')).round(2); B['kind']='near (primitive)'
print(A.to_string()); print(B.to_string())
C=nms.groupby(['family','layer_type']).agg(N=('t','size'),med_log2_kappa=('log2_kappa','median'),pull=('share_pull','mean'),push=('share_push','mean'),med_log2_lam=('log2_lam','median')).round(2)
print(C.to_string())
# does kappa predict lambda among near misses? Spearman
from scipy.stats import spearmanr
for f,g in nms.groupby('family'):
    print(f,'spearman(log2kappa, log2lam/ L)',round(spearmanr(g.log2_kappa,g.log2_lam/g.L).correlation,2),
          ' spearman(log2kappa,log2_nb)',round(spearmanr(g.log2_kappa,g.log2_nb).correlation,2))
# near misses: share with n > |b|, cycles share with n>|b|
print('cycles n>|b|:',round((cy.log2_nb>0).mean(),3),' near n>|b|:',round((nms.log2_nb>0).mean(),3))
print('repetition share among near misses:',round((nm.primitive==0).mean(),3))
A.to_csv('shape_scan/summary_cycles.csv'); B.to_csv('shape_scan/summary_near_n1.csv'); C.to_csv('shape_scan/summary_layer_type.csv')
nm.to_csv('shape_scan/near_misses_n1.csv',index=False)


# Step 5: figure.


apply_figure_style(sizes=(9,8,7))
fig,axs=plt.subplots(1,2,figsize=(7.08,3.3),layout='constrained')
ax=axs[0]
for f in fams:
    g=nms[nms.family==f]; ax.scatter(g.log2_nb,g.log2_kappa,s=5,marker=mk[f],facecolors='none',edgecolors=cols[f],alpha=.35,lw=.5)
for f in fams:
    g=cy[cy.family==f]; ax.scatter(g.log2_nb,g.log2_kappa,s=22,marker=mk[f],color=cols[f],edgecolors='k',lw=.4,label=f,zorder=3)
x=np.linspace(-12,13,10); ax.plot(x,np.maximum(x,0),color='k',lw=1,ls='--',zorder=2)
ax.text(8.5,4.2,r'$\kappa=n/|b|$',fontsize=7)
ax.set_xlabel(r'$\log_2(n/|b|)$'); ax.set_ylabel(r'$\log_2\kappa$  (cancellation depth of $D$)')
ax.set_xlim(-12.5,13); ax.set_ylim(-0.6,17)
panel_letter(axs[0],'a')
ax=axs[1]; ticks=[]; labs=[]
for i,f in enumerate(fams):
    for j,tp in enumerate(types):
        g=nms[(nms.family==f)&(nms.layer_type==tp)].log2_kappa; p=i*4+j
        if len(g)==0: continue
        if len(g)<30: ax.scatter(p+np.linspace(-.25,.25,len(g)),g,s=6,color=cols[f],alpha=.8)
        else: ax.boxplot([g],positions=[p],widths=.6,showfliers=False,patch_artist=True,boxprops=dict(facecolor=cols[f],alpha=.35),medianprops=dict(color='k'))
        ax.hlines(np.median(g),p-.3,p+.3,color='k',lw=1.5)
        ticks.append(p); labs.append(tp[0])
ax.set_xticks(ticks); ax.set_xticklabels(labs)
sec=ax.secondary_xaxis('bottom'); sec.set_xticks([1,5,9,12.5]); sec.set_xticklabels(['a=3','a=5','a=7','SPM r≥4'])
sec.tick_params(length=0,pad=14); sec.spines['bottom'].set_visible(False)
ax.set_ylim(-0.5,19); ax.set_xlim(-1,15); ax.set_ylabel(r'$\log_2\kappa$ of best near miss')
ax.text(0.02,0.98,'b birth layer, r repeat layer, s sterile layer',transform=ax.transAxes,ha='left',va='top',fontsize=7)
panel_letter(axs[1],'b')
h,l=axs[0].get_legend_handles_labels()
fig.legend(h,l,loc='outside lower center',ncols=4,title='filled markers: cycles; open markers: best near miss of a layer',title_fontsize=7,fontsize=7)
# Shows: Shape scan: (a) scatter of cancellation depth log2 kappa against log2(n/|b|) for 337 cycles and 3,689 primitive near misses, four families; all lie on or above kappa=n/|b|. (b) near-miss kappa by birth, repeat, sterile layer: no split between them.
# Methods:
# 1. Cycles: all cycles of a n+b (a=3,5,7,15,...,511; b=±1..31 odd, coprime to a) reached from odd starts below 2001 within 300 steps; one rotation (smallest element) each.
# 2. Near misses: per layer L (a=3 to 26, a=5,7 to 24, SPM r>=4 to 40) every pair (t,k) with sign of D equal to sign of b and at most 200,000 words was enumerated; only words with n=|b|C/|D| >= 1; the word with the smallest leftover lambda=|D|/gcd(D,bC) among pairs without a cycle is kept; repetitions dropped.
# 3. kappa = sum_i |w_i (2^q_i - a)| / |D| with w_i = a^(t-1-i) 2^(d_i); dashed line is the proved lower bound kappa >= max(1, n/|b|).
# 4. Layer types: birth = layer of a primitive cycle, repeat = multiple of one, sterile = no cycle word; boxes show quartiles and whiskers 1.5 IQR, bars medians; groups under 30 shown as points.
fig.savefig('shape_scan/shape_scan.pdf')
check_figure(fig,'shape_scan/shape_scan.pdf',final_width_in=7.2,min_pt=7)
plt.close(fig)

