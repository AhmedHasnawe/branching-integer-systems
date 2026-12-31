import os
# compare hybrid native cycles (a=3,5,7; b<=599; L<=300/250/200; both signs) with cutoff_layer/cutoff_layers_all.csv
import csv,ast,collections,subprocess
got=collections.defaultdict(list); cpu=0
for a,L in ((3,300),(5,250),(7,200)):
    for s in (1,-1):
        r=subprocess.run([os.environ.get('HYB_BIN','./hyb'),str(a),'1','599',str(s),str(L),'native'],capture_output=True,text=True)
        cpu+=float(r.stderr.split('sec=')[1])
        for line in r.stdout.splitlines():
            p=line.split(); got[(a,int(p[2]),s)].append(int(p[4])+int(p[5]))
bad=0;n=0;tot=0
for r in csv.DictReader(open('../cutoff_layer/cutoff_layers_all.csv')):
    key=(int(r['a']),int(r['b']),int(r['s'])); Ls=sorted(ast.literal_eval(r['Ls'])); n+=1; tot+=int(r['n'])
    g=got.get(key,[])
    if sorted(set(g))!=Ls or len(g)!=int(r['n']): bad+=1; print('DIFF',key,Ls,sorted(g))
print('systems',n,'native cycles in table',tot,'hybrid',sum(len(v) for v in got.values()),'mismatch',bad,'cpu %.1f s'%cpu)
