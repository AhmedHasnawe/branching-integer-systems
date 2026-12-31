// a n + b, every odd start m<=B with a not dividing m: trace until (i) x==m: m is a cycle minimum,
// (ii) x<m: m is not a cycle minimum, (iii) x is the minimum of an already known cycle (m is on a tail),
// (iv) after MAXS odd steps: find the cycle reached (Brent); if its minimum is not m, m is on a tail.
// Values above 2^125 are flagged (unresolved). No layer limit.
#include <stdio.h>
#include <stdlib.h>
typedef unsigned __int128 u128;
long a,b; u128 known[1000]; int nk=0;
static inline u128 T(u128 x,long*k){ x=a*x+b; while((x&1)==0){x>>=1;(*k)++;} return x; }
int main(int argc,char**argv){
  a=atol(argv[1]); b=atol(argv[2]); long long B=atoll(argv[3]); long MAXS=atol(argv[4]);
  u128 LIM=((u128)1)<<125; long long ndrop=0,ntail=0,nflag=0;
  for(long long m=1;m<=B;m+=2){
    if(m%a==0) continue;
    u128 x=m; long t=0,k=0;
    for(;;){
      x=T(x,&k); t++;
      if(x==(u128)m){ printf("CYCLE min=%lld t=%ld k=%ld L=%ld\n",m,t,k,t+k); fflush(stdout); known[nk++]=x; break; }
      if(x<(u128)m){ ndrop++; break; }
      int hit=0; for(int i=0;i<nk;i++) if(x==known[i]){hit=1;break;}
      if(hit){ ntail++; break; }
      if(x>LIM){ printf("FLAG big m=%lld\n",m); nflag++; break; }
      if(t>MAXS){ // Brent
        u128 p=x,q=x; long kk=0; long lam=1,pw=1; q=T(x,&kk);
        while(p!=q){ if(pw==lam){p=q;pw*=2;lam=0;} q=T(q,&kk); lam++; if(q>LIM) break; }
        if(p!=q){ printf("FLAG big m=%lld\n",m); nflag++; break; }
        u128 mn=p,y=p; for(long i=0;i<lam;i++){ y=T(y,&kk); if(y<mn) mn=y; }
        if(mn==(u128)m){ printf("CYCLE(m on own cycle) m=%lld\n",m); }
        else { ntail++; known[nk++]=mn; printf("TAIL m=%lld reaches cycle with min %llu\n",m,(unsigned long long)mn); }
        break; }
    }
  }
  printf("DONE B=%lld dropped=%lld tails=%lld flagged=%lld\n",B,ndrop,ntail,nflag);
}
