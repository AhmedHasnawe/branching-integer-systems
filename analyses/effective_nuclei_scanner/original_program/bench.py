import sys,time,json; sys.path.insert(0,__import__('os').path.dirname(__file__) or '.'); import load
m=load.load()
a,b,L=map(int,sys.argv[1:4])
t=time.time(); s,recs=m.run_scan(a,b,h=2,Lmin=2,Lmax=L); el=time.time()-t
S=m.asdict(s)
births=sorted({(d['effective_seed'],d['t'],d['k']) for d in S['primitive_births']})
print(json.dumps({'time':el,'births':births}))
