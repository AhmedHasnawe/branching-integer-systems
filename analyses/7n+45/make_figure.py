import os, sys
os.chdir(os.path.dirname(os.path.abspath(__file__)))
def panel_letter(ax,s,dx=-0.12): ax.text(dx,1.05,s,transform=ax.transAxes,fontweight='bold',fontsize=10)
import csv, matplotlib; matplotlib.use("Agg"); import matplotlib.pyplot as plt, numpy as np
plt.rcParams.update({'font.size':8,'axes.titlesize':8.5,'axes.labelsize':8,'xtick.labelsize':7,'ytick.labelsize':7})
rows=[r for r in csv.DictReader(open('residue0_bias_by_prime.csv')) if r['t']!=r['k'] and float(r['expected'])>=5]
def sub(t,k,p): return any((pow(2,kk,p)-pow(7,tt,p))%p==0 for tt in range(1,t) for kk in range(tt,k) if tt+kk<t+k)
fig,(ax1,ax2)=plt.subplots(1,2,figsize=(7.0,3.4),layout="constrained",gridspec_kw=dict(width_ratios=[1.25,1]))
for flag,mk,col,lab in ((True,'o','#8A8A8A','a shorter pair also has p | D'),(False,'D','#1F5FA8','no shorter pair has p | D')):
    xs=[int(r['p']) for r in rows if sub(int(r['t']),int(r['k']),int(r['p']))==flag]
    ys=[float(r['ratio']) for r in rows if sub(int(r['t']),int(r['k']),int(r['p']))==flag]
    n0=len(xs)
    z=[x for x,v in zip(xs,ys) if v==0]; xs2=[x for x,v in zip(xs,ys) if v>0]; ys=[v for v in ys if v>0]
    if z: ax1.scatter(z,[0.2]*len(z),marker='x',color=col,s=16,lw=0.8)
    xs,_=xs2,None
    ax1.scatter(xs,ys,s=14,marker=mk,facecolor='none' if flag else col,edgecolor=col,lw=0.8,label=f'{lab} (n = {n0})')
ax1.axhline(1,color='k',lw=0.7,ls='--',zorder=0)
ax1.set_xscale('log'); ax1.set_yscale('log')
ax1.set_xlabel('prime p dividing D/45'); ax1.set_ylabel('hits at residue 0 / expected')
ax1.set_title('Residue 0 is not avoided prime by prime')
ax1.legend(loc='upper center',bbox_to_anchor=(0.5,-0.25),fontsize=7,handletextpad=0.3)
ax1.text(1.02,0.2,'0 hits',transform=ax1.get_yaxis_transform(),fontsize=7,va='center',color='#6B6B6B')
ax1.margins(0.05)
from matplotlib.ticker import FuncFormatter
from matplotlib.ticker import FixedLocator,NullFormatter
ax1.yaxis.set_major_locator(FixedLocator([0.25,0.5,1,2,4])); ax1.yaxis.set_major_formatter(FuncFormatter(lambda v,_: f'{v:g}')); ax1.yaxis.set_minor_formatter(NullFormatter())
panel_letter(ax1,'a')
# panel b
labs=['7n+1','7n+3','7n+5','7n+9','7n+15','7n+45']
Ep=[0.57,0.57,0.87,0.24,1.44,0.25]; En=[0.91,1.15,0.30,2.49,0.11,0.10]
Fp=[0,0,2,0,1,0]; Fn=[0,1,0,2,0,0]   # t>=2 native cycles found
y=np.arange(len(labs))
ax2.scatter(Ep,y+0.13,marker='o',facecolor='none',edgecolor='#1F5FA8',s=26,label='expected, positive')
ax2.scatter(Fp,y+0.13,marker='o',color='#1F5FA8',s=14,label='found, positive')
ax2.scatter(En,y-0.13,marker='s',facecolor='none',edgecolor='#B5651D',s=26,label='expected, negative')
ax2.scatter(Fn,y-0.13,marker='s',color='#B5651D',s=14,label='found, negative')
ax2.set_yticks(y,labs); ax2.invert_yaxis(); ax2.set_xlabel('native cycles with t ≥ 2')
ax2.set_title('Counting law vs census (L ≤ 4000)')
ax2.set_xlim(-0.15,2.7); ax2.legend(loc='upper center',bbox_to_anchor=(0.5,-0.25),ncols=2,fontsize=7,handletextpad=0.2)
panel_letter(ax2,'b')
fig.savefig('7n45_fig.png',dpi=300)
