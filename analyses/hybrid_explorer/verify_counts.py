import os
import csv,subprocess,sys
from math import gcd
bad=0;n=0;T=0;tn=tt=0
for f in sys.argv[1:]:
  for s in csv.DictReader(open(f)):
    a,b=int(s['a']),int(s['b']); nat=tot=0
    for sg in (1,-1):
        out=subprocess.run([os.environ.get('HYB_BIN','./hyb'),str(a),str(b),str(b),str(sg),'30'],capture_output=True,text=True)
        T+=float(out.stderr.split('sec=')[1])
        for l in out.stdout.splitlines():
            p=list(map(int,l.split()[1:])); t,k=p[3],p[4]; q=p[5:]
            D=2**k-a**t; C=0; d=0
            for x in q: C=C*a+2**d; d+=x
            beta=abs(D)//gcd(abs(D),C); tot+=1; nat+= beta==b
    n+=1; tn+=nat; tt+=tot
    if nat!=int(s['nat30']) or tot!=int(s['tot30']): bad+=1; print('DIFF',f[-30:],a,b,nat,s['nat30'],tot,s['tot30'])
print('systems',n,'native',tn,'all',tt,'mismatch',bad,'cpu %.3f s'%T)
