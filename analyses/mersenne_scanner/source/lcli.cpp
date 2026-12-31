#include "mcore.hpp"
#include <cstdio>
#include <cstdlib>
int main(int c,char**v){ long a=atol(v[1]),blo=atol(v[2]),bhi=atol(v[3]); int s=atoi(v[4]); u64 B=strtoull(v[5],0,10);
  for(long b0=blo;b0<=bhi;b0+=2){ Pure p=purify(a,b0); if(!p.ok) continue; if(p.scale!=1 && getenv("PUREONLY")) continue;
    PeakRun R; R.a=a; R.b=p.b; R.b0=b0; R.scale=p.scale; R.r=mersR(a); R.s=s; R.B=B; R.run();
    for(auto& x:R.out) printf("C %ld %llu %llu %d %d %s f=%llu\n",b0,x.min,x.max,x.t,x.k,wordStr(x.word).c_str(),x.f); } }
