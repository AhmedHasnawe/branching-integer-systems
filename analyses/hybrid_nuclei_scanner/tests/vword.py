import sys,csv,subprocess,random; sys.path.insert(0,sys.argv[1] if len(sys.argv)>1 else '.'); import load
from math import gcd
m=load.load()
random.seed(7); lines=[]; cases=[]
while len(cases)<3000:
    a=random.choice([3,5]); b=random.randrange(1,200,2)
    if gcd(a,b)!=1: continue
    t=random.randint(1,6); Q=tuple(random.randint(1,3) for _ in range(t))
    cases.append((a,b,Q)); lines.append(f"Q {a} {b} "+" ".join(map(str,Q)))
out=subprocess.run("./nrep",input="\n".join(lines)+"\n",shell=True,capture_output=True,text=True).stdout
rows=list(csv.DictReader(out.splitlines()))
F=dict(D='D',Cbar='Cbar',C='C',C_mod_a='C_mod_a',C_mod_2a='C_mod_2a',C_family_residue_mod_a='C_family_residue_mod_a',general_residue_gQ='general_residue',rho_Q='rho',m_Q='m_Q',family_step='family_step',E_Q='E',E_status='E_status',m_star='m_star',u='u',effective_seed='effective_seed',status='status')
bad=0; from collections import Counter; st=Counter()
for (a,b,Q),r in zip(cases,rows):
    d=m.record_to_dict(m.certify_structural_word_h2(m.SystemSpec(a=a,b=b,h=2),Q,m.general_family_table_h2(a,b),audit=True))
    st[d['status']]+=1
    for k,v in F.items():
        ref='' if d[v] is None else str(d[v])
        if r[k]!=ref: bad+=1; bad<20 and print('MM',a,b,Q,k,r[k],ref)
    if d['N'] is not None and r['N']!=str(d['N']): bad+=1; print('N',a,b,Q,r['N'],d['N'])
    if d['D']>0 and r['denominator_pass']!=str(int(d['denominator_pass'])): bad+=1; print('DP',a,b,Q)
print(len(rows),'words, mismatches',bad,dict(st))
