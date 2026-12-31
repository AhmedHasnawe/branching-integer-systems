import random, subprocess, math
def run(exe,a,b,L,nat,m='111'):
    o=subprocess.run([exe,str(a),str(b),str(L),'0',str(nat),m],capture_output=True,text=True,timeout=900).stdout
    return {l.split()[0][4:] for l in o.splitlines() if l.startswith('min=')},[l.split()[3] for l in o.splitlines() if l.startswith('min=')],o
tot=0;bad=0
for a,b in [(5,27),(3,5),(3,23),(7,45),(17,251),(11,7),(5,13),(7,5)]:
    cn,byn,_=run('./cli',a,b,40,0); co,_,_=run('old/cli',a,b,40,0)
    ok= cn==co and all(x=='by=111' for x in byn); tot+=len(cn); bad+=not ok; print(a,b,len(cn),ok)
random.seed(7); n=0
while n<60:
    a=random.choice([3,5,7,9,11,13,15]); b=random.randrange(1,400,2)
    if math.gcd(a,b)!=1: continue
    n+=1; cn,byn,_=run('./cli',a,b,36,0); co,_,_=run('old/cli',a,b,36,0)
    ok= cn==co and all(x=='by=111' for x in byn); tot+=len(cn); bad+=not ok
    if not ok: print('MISMATCH',a,b,cn^co)
print('total cycles',tot,'bad',bad)
# reduction: new(a0,b0) == scaled old(reduced)
for a0,b0,a,b,f in [(15,45,15,1,45),(3,15,3,5,3),(6,10,3,5,1),(10,54,5,27,1),(21,63,21,1,63),(12,20,3,5,1),(9,15,9,5,3)]:
    cn,byn,_=run('./cli',a0,b0,36,0); co,_,_=run('old/cli',a,b,36,0)
    print('reduce',a0,b0,'->',a,b,'x',f, cn=={str(int(x)*f) for x in co}, len(cn))
