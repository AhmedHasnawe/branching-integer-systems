// For 511n+165: every positive cycle with deficit d=9t-k has t in [t_min,H_d] and minimum m<=Z*b,
// m admissible (m == 165*2^j mod 511). Trace each such m for H_d steps; stop at a drop below m.
#include <gmpxx.h>
#include <cstdio>
#include <set>
int main(){
  const long a=511,b=165; const int r=9;
  long W[][4]={{1,355,365,781},{2,710,720,781},{3,1064,1075,2911},{4,1419,1430,1730},{5,1773,1785,6416},
               {6,2128,2140,2911},{7,2482,2495,13264},{8,2837,2849,4419},{9,3191,3204,32603},{10,3546,3559,6416}};
  std::set<long> lifts; long v=b;
  for(int j=0;j<r;j++){ lifts.insert(v%2?v:v+a); v=2*v%a; }
  printf("d,t_min,H_d,Z,starts,steps,drops,survivors,returns_in_window\n");
  for(auto&w:W){
    long d=w[0],tmin=w[1],H=w[2],Z=w[3],starts=0,steps=0,drops=0,surv=0,ret=0;
    for(long u:lifts) for(long m=u;m<=Z*b;m+=2*a){
      starts++; mpz_class n=m; long k=0; bool done=false;
      for(long t=1;t<=H;t++){
        steps++; n=n*a+b; long q=mpz_scan1(n.get_mpz_t(),0); n>>=q; k+=q;
        if(n<m){drops++;done=true;break;}
        if(n==m){ if(t>=tmin && r*t-k==d){ret++; printf("RETURN m=%ld t=%ld k=%ld\n",m,t,k);} done=true; break;}
      }
      if(!done) surv++;
    }
    printf("%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld\n",d,tmin,H,Z,starts,steps,drops,surv,ret); fflush(stdout);
  }
}
