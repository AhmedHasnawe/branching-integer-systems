#include "core.hpp"
#include <cstdio>
int main(int c,char**v){ Compare C; C.p.a0=atol(v[1]); C.p.b0=atol(v[2]); reduce(C.p); C.p.L=atoi(v[3]); C.p.sign=atoi(v[4]); C.p.native=atoi(v[5]);
  if(c>6){ for(int m=0;m<3;m++) C.p.use[m]=v[6][m]=='1'; }
  if(auto e=problem(C.p)){ (void)e; printf("PROBLEM\n"); return 2; }
  C.start(); C.join();
  for(auto& r:C.runs) printf("%-14s s=%+d %9.4fs u=%llu/%llu/%llu est=%.3Lg cycles=%d complete=%d %s\n",methodTag(r.m),r.sg,r.sec,r.u1,r.u2,r.u3,r.est,C.cyclesOf(r),C.complete(r),r.err.c_str());
  for(auto& kv:C.cyc){ auto& F=kv.second; printf("min=%s L=%d %s by=%d%d%d word=%s\n",F.min.str().c_str(),F.c.t+F.c.k,F.f==1?"N":"I",F.by[0],F.by[1],F.by[2],wordStr(F.c.q).c_str()); }
  if(C.err.size()) printf("ERR %s\n",C.err.c_str()); }
