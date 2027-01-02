// For one pair (t,k) of an+b: enumerate all words, M = D/gcd(D,b).
// args: a b t k p1 p2 ...  (the primes of M).  Prints: words, count of words with p|C for each p,
// words with M|C (cycle words), max gcd(C,M) and residual M/maxgcd and one best word.
#include <stdio.h>
#include <stdlib.h>
typedef unsigned __int128 u128;
static u128 g128(u128 a,u128 b){while(b){u128 r=a%b;a=b;b=r;}return a;}
static int t,k,np; static unsigned long long A,P[32],cnt[32],W,hits; static u128 M,apw[64],best; static int q[64],bq[64];
static void rec(int j,int s,u128 C){
  if(j==t){ W++; for(int i=0;i<np;i++) if(C%P[i]==0) cnt[i]++;
     u128 g=g128(C%M,M); if(g==0) g=M; if(g==M) hits++;
     if(g>best){best=g; for(int i=0;i<t;i++) bq[i]=q[i];} return; }
  u128 C2=C+apw[t-1-j]*((u128)1<<s); int rem=t-j-1;
  if(rem==0){ q[j]=k-s; rec(j+1,k,C2); return; }
  for(int x=1; s+x+rem<=k; x++){ q[j]=x; rec(j+1,s+x,C2);} }
int main(int c,char**v){ A=strtoull(v[1],0,10); unsigned long long b=strtoull(v[2],0,10); t=atoi(v[3]); k=atoi(v[4]);
  np=c-5; for(int i=0;i<np;i++) P[i]=strtoull(v[5+i],0,10);
  apw[0]=1; for(int i=1;i<=t;i++) apw[i]=apw[i-1]*A; u128 D=((u128)1<<k)-apw[t];
  u128 gb=g128(D,b); M=D/gb; best=0; rec(0,0,0);
  printf("W=%llu hits=%llu maxgcd=%llu residual=%llu counts=",W,hits,(unsigned long long)best,(unsigned long long)(M/best));
  for(int i=0;i<np;i++) printf("%llu:%llu;",P[i],cnt[i]); printf(" bestword="); for(int i=0;i<t;i++) printf("%d,",bq[i]); printf("\n"); }
