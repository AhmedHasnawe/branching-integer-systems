/* inv.c -- divisor-first native cycle finder (independent of hyb.c).
 * For every pair (t,k), t+k<=Lmax, k>=t, of the requested sign:
 *   window (PROVED): s=+1: a^t < 2^k <= (a+b)^t ; s=-1: 2^k < a^t and (b>=a or 2^k >= (a-b)^t)
 *   lattice: b | D=2^k-a^t.
 *   Keep the pair only if some target b in [blo,bhi] (odd, coprime to a) passes both.
 * Then enumerate every word of the pair, C mod |D| by Horner, beta=|D|/gcd(|D|,C);
 * print the word if beta is one of the targets of the pair (native cycle of a n + beta).
 * Usage: inv a blo bhi sign Lmax.  Output: W a b sign t k q0..q_{t-1} (every rotation is printed; dedup later)
 * stderr: pairs total, pairs kept, words enumerated.  Needs a^t < 2^121 (checked). */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned __int128 u128;
static long A,BLO,BHI; static int SG,LMAX,T,K; static u128 DD; static u128 P2[200];
static int TGT[2000],NT; static int Q[200]; static unsigned long long WORDS;
static u128 g128(u128 x,u128 y){while(y){u128 r=x%y;x=y;y=r;}return x;}
static long gl(long x,long y){while(y){long r=x%y;x=y;y=r;}return x;}
static void rec(int i,int d,u128 x){ /* i letters placed, d = their sum, x = Horner value mod DD */
  if(i==T){ if(d!=K) return; WORDS++;
    u128 g=g128(DD,x); u128 be=DD/g;
    for(int j=0;j<NT;j++) if((u128)TGT[j]==be){
      /* primitive check */
      int prim=1; for(int p=1;p<T;p++) if(T%p==0){int same=1; for(int u=0;u<T;u++) if(Q[u]!=Q[(u+p)%T]){same=0;break;} if(same){prim=0;break;}}
      if(prim){ printf("W %ld %d %d %d %d",A,TGT[j],SG,T,K); for(int u=0;u<T;u++) printf(" %d",Q[u]); printf("\n"); }
      break; }
    return; }
  int rem=T-i; /* letters left incl. this one */
  for(int q=1; d+q+(rem-1)<=K; q++){
    if(i==T-1 && d+q!=K) continue;
    Q[i]=q;
    u128 nx = (i==T-1)? x : ( (x*(u128)A + P2[d+q]) % DD );
    rec(i+1,d+q,nx);
  } }
int main(int c,char**v){
  A=atol(v[1]);BLO=atol(v[2]);BHI=atol(v[3]);SG=atoi(v[4]);LMAX=atoi(v[5]);
  long double la=log2l((long double)A); unsigned long long pt=0,pk=0;
  for(T=1;T<LMAX;T++) for(K=T;T+K<=LMAX;K++){
    long double lk=(long double)K, lt=T*la;
    if(SG>0 && !(lk>lt)) continue; if(SG<0 && !(lk<lt)) continue;
    if(lt>120.0L){ fprintf(stderr,"a^t too large t=%d\n",T); return 2; }
    pt++;
    u128 at=1; for(int i=0;i<T;i++) at*=(u128)A; u128 tk=((u128)1)<<K;
    DD = SG>0 ? tk-at : at-tk;
    NT=0;
    for(long b=BLO;b<=BHI;b++){ if(!(b&1)||gl(b,A)!=1) continue;
      if(DD%(u128)b) continue;
      long double lab = SG>0 ? T*log2l((long double)(A+b)) : (b<A? T*log2l((long double)(A-b)) : -1.0L);
      if(SG>0 && lk>lab+1e-12L) continue; if(SG<0 && lab>=0 && lk<lab-1e-12L) continue;
      TGT[NT++]=(int)b; }
    if(!NT) continue; pk++;
    P2[0]=1%DD; for(int i=1;i<=K;i++) P2[i]=(P2[i-1]*2)%DD;
    rec(0,0,1%DD);
  }
  fprintf(stderr,"pairs %llu kept %llu words %llu\n",pt,pk,WORDS); return 0; }
