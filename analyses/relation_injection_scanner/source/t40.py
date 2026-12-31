import random, subprocess, math, sys
random.seed(20261229)
def cyc(exe,a,b,L,nat,m):
    o=subprocess.run([exe,str(a),str(b),str(L),'0',str(nat),m],capture_output=True,text=True,timeout=600).stdout
    runs=[l for l in o.splitlines() if 'complete=' in l]
    cs={l.split()[0][4:]+':'+l.split()[3].split('=')[1] for l in o.splitlines() if l.startswith('min=')}
    by=[l.split()[3] for l in o.splitlines() if l.startswith('min=')]
    return cs,by,runs
n=0;bad=0;tot=0;inc=0
while n<40:
    a=random.randrange(3,100,2); b=random.randrange(1,1000,2)
    if math.gcd(a,b)!=1: continue
    nat=random.randint(0,1); n+=1
    cn,byn,rn=cyc('./cli',a,b,36,nat,'111'); co,byo,ro=cyc('old/cli',a,b,36,nat,'111')
    ok = cn==co and all(x=='by=111' for x in byn)
    inc += sum('complete=0' in r for r in rn)
    tot+=len(cn); bad+= not ok
    if not ok: print('MISMATCH',a,b,nat,cn^co,byn)
print('systems',n,'cycles',tot,'mismatch systems',bad,'incomplete runs',inc)
