import os
import csv,subprocess,time,sys
rows=list(csv.DictReader(open('../random100/random100_cycles_seed20261224.csv')))
sysl=list(csv.DictReader(open('../random100/random100_seed20261224.csv')))
want=set((int(r['a']),int(r['b']),int(r['min']),int(r['t']),int(r['k'])) for r in rows if int(r['L'])<=30)
got=[]; T=0
for s in sysl:
    a,b=int(s['a']),int(s['b'])
    for sg in (1,-1):
        out=subprocess.run([os.environ.get('HYB_BIN','./hyb'),str(a),str(b),str(b),str(sg),'30'],capture_output=True,text=True)
        T+=float(out.stderr.split('sec=')[1])
        if out.stdout.strip():
            pp=subprocess.run(['python3','post.py'],input=out.stdout,capture_output=True,text=True).stdout.splitlines()[1:]
            for l in pp:
                f=l.split(','); got.append((int(f[0]),int(f[1]),int(f[3]),int(f[4]),int(f[5])))
g=set(got)
print('table',len(want),'hybrid',len(got),'distinct',len(g),'common',len(want&g),'missing',sorted(want-g)[:5],'extra',sorted(g-want)[:5],'cpu %.3f s'%T)
