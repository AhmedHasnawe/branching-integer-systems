/* maxtrace.c -- exact list of all positive cycles of T(n)=(a n+b)/2^v with MAXIMUM <= B, every length.
 * Mersenne lemma: T(n)<=n needs v>=r, i.e. n == b (mod 2^r), a=2^r-1. So a cycle maximum M satisfies M==b mod 2^r.
 * (Lemma used only to skip starts; set NOLEMMA=1 to test every odd M.)
 * For M ascending: walk from M while n<=M. Return to M -> cycle with max M. n>M -> M is no cycle max.
 * n hits an element of an already found cycle -> stop (that cycle has max < M). Bounded walk => terminates.
 * usage: maxtrace a b B   (prints: C b min max t k word-from-min)  */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned __int128 u128; typedef unsigned long long u64;
#define HS (1<<22)
static u64 H[HS];
static void hput(u64 x){ u64 h=(x*0x9E3779B97F4A7C15ULL)>>42; while(H[h]&&H[h]!=x) h=(h+1)&(HS-1); H[h]=x; }
static int hhas(u64 x){ u64 h=(x*0x9E3779B97F4A7C15ULL)>>42; while(H[h]){ if(H[h]==x) return 1; h=(h+1)&(HS-1);} return 0; }
int main(int c,char**v){
  u64 a=atoll(v[1]), b=atoll(v[2]), B=atoll(v[3]); int nol=getenv("NOLEMMA")!=0;
  int r=0; while((1ULL<<r)-1<a) r++; if((1ULL<<r)-1!=a && !nol){fprintf(stderr,"a not Mersenne\n");return 1;}
  u64 mod=1ULL<<r, start=b%mod, step=mod; if(nol){start=1;step=2;}
  u64 steps=0, ncyc=0;
  for(u64 M=start; M<=B; M+=step){
    if(!(M&1) || M%a==0) continue;
    u64 n=M; int ok=0;
    for(;;){
      u128 x=(u128)a*n+b; while(!(x&1)) x>>=1; steps++;
      if(x>M) break; n=(u64)x;
      if(n==M){ ok=1; break; }
      if(hhas(n)) break;
    }
    if(!ok) continue;
    /* collect cycle, find min, word from min */
    u64 mn=M, y=M; do{ u128 x=(u128)a*y+b; while(!(x&1)) x>>=1; y=(u64)x; if(y<mn) mn=y; hput(y);}while(y!=M);
    int t=0,k=0; static int w[1<<20]; y=mn;
    do{ u128 x=(u128)a*y+b; int q=0; while(!(x&1)){x>>=1;q++;} w[t++]=q; k+=q; y=(u64)x; }while(y!=mn);
    printf("C %llu %llu %llu %d %d",b,mn,M,t,k); for(int i=0;i<t;i++) printf(" %d",w[i]); printf("\n"); ncyc++;
  }
  fprintf(stderr,"a=%llu b=%llu B=%llu cycles=%llu steps=%llu\n",a,b,B,ncyc,steps);
}
