# Figure mersenne_fertile_layers_vs_r.png (2027-01-01). Reads census/c_{a}_1.txt (r=2..7) and r8_12/cycles_r2_12.json (r=8..12).
import json, collections, numpy as np, matplotlib.pyplot as plt
from pathlib import Path
from matplotlib.ticker import FixedLocator, NullLocator, FuncFormatter
P=Path(__file__).resolve().parent.parent
types=collections.defaultdict(lambda: collections.defaultdict(set))
typ=lambda t,e: 'fixed' if (t==1 and e==0) else ('ray' if e==0 else 'off')
for r in range(2,8):
    for l in open(P/f'census/c_{2**r-1}_1.txt'):
        f=l.split(); t=int(f[4]); k=int(f[5]); types[r][t+k].add(typ(t,k-r*t))
new=json.load(open(P/'r8_12/cycles_r2_12.json'))
for r in range(8,13):
    for x in new[f'{r}_1']: types[r][x['L']].add(typ(x['t'],x['e']))
R=list(range(2,13)); plt.rcParams.update({'font.size':11,'axes.spines.top':False,'axes.spines.right':False,'savefig.dpi':400,'savefig.bbox':'tight'})
sty={'fixed':('#444444','s','fixed point n = b (t = 1, e = 0)',-0.18),'ray':('#1f6fb4','o','ray birth, t ≥ 2 odd steps, e = 0',0),'off':('#d9731a','^','off-ray birth, e ≠ 0',0.18)}
cnt={'total':[],'off':[],'rayonly':[],'fixed':[]}
for r in R:
    d=types[r]; cnt['total'].append(len(d)); cnt['fixed'].append(sum(s=={'fixed'} for s in d.values()))
    cnt['off'].append(sum('off' in s for s in d.values())); cnt['rayonly'].append(sum('ray' in s and 'off' not in s for s in d.values()))
fig,(ax1,ax2)=plt.subplots(2,1,figsize=(7,7.6),gridspec_kw=dict(height_ratios=[1.6,1]),layout='constrained')
rr=np.linspace(1.6,12.5,50)
for t in (1,2,3):
    ax1.plot(rr,t*(rr+1),ls='--',lw=0.8,color='#9a9a9a',zorder=0)
    ax1.text(12.55,t*13.5,'L = r+1' if t==1 else f'L = {t}(r+1)',color='#6B6B6B',fontsize=9,va='center')
for k,(c,m,lab,dx) in sty.items():
    pts=[(r+dx,L) for r in R for L,ts in types[r].items() if k in ts]
    ax1.scatter(*zip(*pts),marker=m,s=26,facecolor=c,edgecolor='white',lw=0.4,label=lab,zorder=3)
ax1.set_yscale('log'); ax1.set_ylim(1.7,330); ax1.yaxis.set_major_locator(FixedLocator([2,5,10,20,50,100,200])); ax1.yaxis.set_minor_locator(NullLocator())
ax1.yaxis.set_major_formatter(FuncFormatter(lambda v,p:f'{int(v)}')); ax1.set_xticks(R); ax1.set_xlim(1.5,13.9)
ax1.set_xlabel('r   (a = 2^r − 1)'); ax1.set_ylabel('fertile layer L = t + k'); ax1.set_title('Births collapse onto the ray layers L = t(r+1) as r grows',loc='left')
ax1.grid(axis='y',color='#e6e6e6',lw=0.6,zorder=-1); ax1.legend(loc='upper right',frameon=False,fontsize=10)
for k,(lab,c,m,ls) in {'total':('all fertile layers','#222222','o','-'),'off':('layers with off-ray births','#d9731a','^','-'),'rayonly':('layers with ray births t ≥ 2 only','#1f6fb4','o','--'),'fixed':('fixed-point layer r+1','#777777','s',':')}.items():
    ax2.plot(R,cnt[k],marker=m,color=c,ls=ls,lw=1.3,ms=5,label=lab)
ax2.set_yscale('symlog',linthresh=1); ax2.set_ylim(-0.2,130); ax2.yaxis.set_major_locator(FixedLocator([0,1,2,5,10,20,50,100])); ax2.yaxis.set_minor_locator(NullLocator())
ax2.yaxis.set_major_formatter(FuncFormatter(lambda v,p:f'{int(v)}')); ax2.set_xticks(R); ax2.set_xlim(1.5,13.9)
ax2.set_xlabel('r   (a = 2^r − 1)'); ax2.set_ylabel('number of layers'); ax2.set_title('Fertile layers per r (union over pure b ≤ 255)',loc='left')
ax2.grid(axis='y',color='#e6e6e6',lw=0.6,zorder=-1); ax2.legend(loc='upper right',frameon=False,fontsize=10)
fig.savefig(P/'r8_12/mersenne_fertile_layers_vs_r.png')
