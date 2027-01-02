"""Rebuild the report figure from audited CSVs, using matplotlib."""
import csv
import matplotlib as mpl
mpl.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import NullLocator
mpl.rcParams.update({"font.size":9,"pdf.fonttype":42,"font.family":"DejaVu Sans",
                     "text.color":"#172f49","axes.labelcolor":"#172f49","axes.edgecolor":"#bcccd4",
                     "xtick.color":"#425c70","ytick.color":"#425c70"})
def read(name):
    with open(name+'.csv') as f:return [list(map(int,x)) for x in list(csv.reader(f))[1:]]
layers=read('layers')
rows=read('archive_positive')+read('cycles')
teal="#006860"; orange="#c04f1e"; navy="#172f49"
fig,(a,b)=plt.subplots(1,2,figsize=(8.2,4.4))
fig.subplots_adjust(left=.08,bottom=.245,top=.88,right=.98,wspace=.22)
R=range(2,13)
for ax,tit,Y in [(a,'A    Occupied layer L',[3,5,10,20,50,100,250]),(b,'B    Number of distinct layers',[1,2,3,5,10,20,50,85])]:
    ax.set_title(tit,loc="left",weight="bold",size=10,pad=11)
    ax.spines[['top','right']].set_visible(False)
    ax.set_yscale('log')
    ax.set_xticks(list(R));ax.set_xlim(1.5,12.5)
    ax.set_yticks(Y,labels=[str(i) for i in Y]);ax.set_ylim(.86*Y[0],Y[-1]*1.2)
    ax.set_xlabel('Exponent r');ax.tick_params(length=0,pad=4)
    ax.yaxis.set_minor_locator(NullLocator())
    ax.grid(axis="y",color="#dae5eb",lw=.65)
    ax.axvline(7.5,ls='--',lw=.8,color="#96abb6")
for on,off,col,fs,label in [(True,False,teal,'full','Ray only'),(False,True,orange,'full','Off ray only'),(True,True,teal,'left','Both')]:
    pairs=[(r,L) for r,L,c,x,y in layers if bool(x)==on and bool(y)==off]
    a.plot(*zip(*pairs),linestyle='none',marker='o',ms=4.3 if fs=='left' else 3.3,mec='none',color=col,
           fillstyle=fs,markerfacecoloralt=orange,label=label)
allcounts=[sum(r==i for r,L,c,x,y in layers) for i in R]
nn=[len({t+k for r,s,_,_,t,k in rows if s==1 and r==i and k>=r*t}) for i in R]
assert nn==[54,17,11,7,5,3,2,2,1,2,1]
b.plot(list(R),allcounts,color=navy,marker='o',ms=6,linewidth=1.5,label='All recorded')
b.plot(list(R),nn,color=teal,marker='o',mfc='white',mec=teal,ms=3,linestyle='--',linewidth=1.25,label='Excess ≥ 0')
for i,(r,num) in enumerate(zip(R,allcounts)):
    b.annotate(str(num),(r,num),xytext=(4,3) if i==0 else (0,7),textcoords='offset points',ha='center',size=8)
for ax,n in [(a,3),(b,2)]:
    ax.legend(loc="upper center",bbox_to_anchor=(.5,-.19),frameon=False,ncol=n,fontsize=8,handletextpad=.4,columnspacing=.85)
fig.savefig('../SPM_layers.pdf')
