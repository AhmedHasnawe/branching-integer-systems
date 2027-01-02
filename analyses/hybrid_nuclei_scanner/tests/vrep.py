# compare nrep CSV (positive rows) with the original scanner's certify_structural_word_h2 on the same words
import sys,csv,subprocess,random; sys.path.insert(0,sys.argv[1] if len(sys.argv)>1 else '.'); import load
m=load.load()
F=dict(D='D',N='N',Cbar='Cbar',C='C',C_mod_a='C_mod_a',C_mod_2a='C_mod_2a',C_family_residue_mod_a='C_family_residue_mod_a',q_tail='q_tail',general_residue_gQ='general_residue',rho_Q='rho',m_Q='m_Q',family_step='family_step',E_Q='E',E_status='E_status',m_star='m_star',u='u',effective_seed='effective_seed',status='status')
chmap={'lower':'global_lower_channel','upper':'true_upper_channel','middle':'intermediate_channel'}
def run(a,b,L):
    out=subprocess.run(f"./hyb {a} {b} {b} 1 {L} 2>/dev/null | ./nrep",shell=True,capture_output=True,text=True).stdout
    rows=list(csv.DictReader(out.splitlines())); spec=m.SystemSpec(a=a,b=b,h=2); T=m.general_family_table_h2(a,b); bad=0
    for r in rows:
        Q=tuple(int(x) for x in r['word_from_min'].split(','))
        d=m.record_to_dict(m.certify_structural_word_h2(spec,Q,T,audit=True))
        for k,v in F.items():
            ref='' if d[v] is None else str(d[v])
            if r[k]!=ref: bad+=1; print('MISMATCH',a,b,Q,k,r[k],ref)
        if chmap[r['channel']]!=d['channel']: bad+=1; print('CH',a,b,Q,r['channel'],d['channel'])
        if r['denominator_pass']!=str(int(d['denominator_pass'])) or r['lock_pass']!=str(int(d['lock_pass'])): bad+=1; print('PASS',a,b,Q)
        if tuple(int(x) for x in r['effective_rotation'].split(','))!=tuple(d['effective_rotation']) or tuple(int(x) for x in r['cyclic_necklace'].split(','))!=tuple(d['cyclic_necklace']): bad+=1; print('ROT',a,b,Q)
    return len(rows),bad
from math import gcd
tot=0;tb=0
cases=[(3,1,300),(3,5,300),(3,23,300),(5,1,300),(5,27,300),(7,5,300),(7,45,300),(7,61,300),(15,7,200),(31,5,200),(127,7,200),(17,251,200),(11,7,200),(5,13,200)]
random.seed(20270102)
while len(cases)<74:
    a=random.randrange(3,64,2); b=random.randrange(1,400,2)
    if gcd(a,b)==1: cases.append((a,b,60))
for a,b,L in cases:
    n,bd=run(a,b,L); tot+=n; tb+=bd
print('systems',len(cases),'cycles',tot,'field mismatches',tb)
