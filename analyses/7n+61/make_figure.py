import os, sys
os.chdir(os.path.dirname(os.path.abspath(__file__)))
def panel_letter(ax,s,dx=-0.12): ax.text(dx,1.05,s,transform=ax.transAxes,fontweight='bold',fontsize=10)
import json, matplotlib; matplotlib.use("Agg"); import matplotlib.pyplot as plt, numpy as np
plt.rcParams.update({'font.size':8,'axes.titlesize':8.5,'axes.labelsize':8,'xtick.labelsize':7,'ytick.labelsize':7})
S=json.load(open('survey_E.json'))
bs=[61,67,71,73,79,83,89,97]
found={61:1,67:0,71:0,73:0,79:3,83:0,89:1,97:0}
E={b:sum(x[3] for x in S[f"{b},1"])+sum(x[3] for x in S[f"{b},-1"]) for b in bs}
fig,(ax1,ax2)=plt.subplots(1,2,figsize=(7.0,3.0),layout="constrained",gridspec_kw=dict(width_ratios=[1,1.3]))
y=np.arange(len(bs))
ax1.scatter([E[b] for b in bs],y,marker='o',facecolor='none',edgecolor='#1F5FA8',s=34,label='expected (counting law)')
ax1.scatter([found[b] for b in bs],y,marker='o',color='#1F5FA8',s=14,label='found, L ≤ 3000')
ax1.set_yticks(y,[f'7n+{b}' for b in bs]); ax1.invert_yaxis(); ax1.set_xscale('symlog',linthresh=0.1)
ax1.set_xlim(-0.02,5); ax1.set_xticks([0,0.1,0.3,1,3]); ax1.set_xticklabels(['0','0.1','0.3','1','3'])
ax1.set_xlabel('native cycles (both signs)'); ax1.set_title('Eight prime b: count vs census')
ax1.legend(loc='upper center',bbox_to_anchor=(0.5,-0.22),fontsize=7)
panel_letter(ax1,'a')
c=S["61,1"]; cn=S["61,-1"]
Ls=[x[0] for x in c if x[0]<=200 and x[3]>=1e-4]; es=[x[3] for x in c if x[0]<=200 and x[3]>=1e-4]
Ln=[x[0] for x in cn if x[0]<=200 and x[3]>=1e-4]; en=[x[3] for x in cn if x[0]<=200 and x[3]>=1e-4]
ax2.vlines(Ls,7e-5,es,color='#1F5FA8',lw=1); ax2.scatter(Ls,es,s=10,color='#1F5FA8',label='positive lattice pairs')
ax2.scatter(Ln,en,s=12,marker='s',facecolor='none',edgecolor='#B5651D',label='negative lattice pairs')
ax2.set_yscale('log'); ax2.set_ylim(7e-5,0.5)
ax2.annotate('the one birth:\n(t,k) = (13,37), L = 50',xy=(50,0.142),xytext=(85,0.12),fontsize=7,arrowprops=dict(arrowstyle='-',lw=0.6,color='k'),va='center')
ax2.set_xlabel('layer L = t + k (pairs with expectation ≥ 10⁻⁴)'); ax2.set_ylabel('expected native cycles at the pair')
ax2.set_title('7n+61: where the count puts its weight')
ax2.legend(loc='upper center',bbox_to_anchor=(0.5,-0.22),ncols=2,fontsize=7)
panel_letter(ax2,'b',dx=-0.24)
fig.savefig('7n61_fig.png',dpi=300)
