import csv,math
rows=[r for r in csv.DictReader(open('residue0_bias_by_prime.csv')) if r['t']!=r['k'] and float(r['expected'])>=5]
def sub(t,k,p):
    return any((pow(2,kk,p)-pow(7,tt,p))%p==0 for tt in range(1,t) for kk in range(tt,k) if (tt,kk)!=(t,k) and tt+kk<t+k)
g={True:[],False:[]}
for r in rows:
    t,k,p=int(r['t']),int(r['k']),int(r['p']); s=sub(t,k,p); g[s].append(float(r['ratio']))
for s,v in g.items():
    if v: print('sub-pair with p|D\' exists' if s else 'no sub-pair', 'rows',len(v),'mean ratio %.4f'%(sum(v)/len(v)),'median %.4f'%sorted(v)[len(v)//2],'share>1 %.2f'%(sum(x>1 for x in v)/len(v)),'max %.3f min %.3f'%(max(v),min(v)))
print('total rows (t<k, expected>=5):',len(rows))
