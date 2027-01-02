// Every word of pair (t,k): exponents 0=s0<...<s_{t-1}<=k-1, C = sum a^(t-1-i) 2^(s_i).
// For each word: g = gcd(D, b*C mod D); leftover lambda = D/g (exact denominator of n=bC/D).
// Prints: W, hits (g==D), best g, number of words reaching best g, then the first best word's exponents.
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static u64 D,A,B,best,nbest,hits,W; static int T,K; static u64 pw[128]; static int cur[128],bw[128];
static u64 g(u64 x,u64 y){while(y){u64 r=x%y;x=y;y=r;}return x;}
static void rec(int m,int last,u64 c){
  if(m==T){W++; u64 v=(u64)(((u128)c*B)%D); u64 d=v?g(D,v):D; if(d==D)hits++;
    if(d>best){best=d;nbest=1;for(int i=0;i<T;i++)bw[i]=cur[i];} else if(d==best)nbest++; return;}
  for(int j=last+1;j<=K-1-(T-1-m);j++){cur[m]=j; u64 c2=(u64)(((u128)c*A+pw[j])%D); rec(m+1,j,c2);} }
int main(int argc,char**argv){A=strtoull(argv[1],0,10);B=strtoull(argv[2],0,10);T=atoi(argv[3]);K=atoi(argv[4]);D=strtoull(argv[5],0,10);
  A%=D;B%=D; pw[0]=1%D; for(int i=1;i<K;i++)pw[i]=(u64)(((u128)pw[i-1]*2)%D); cur[0]=0;
  rec(1,0,1%D); printf("%llu %llu %llu %llu",W,hits,best,nbest); for(int i=0;i<T;i++)printf(" %d",bw[i]); printf("\n"); return 0;}
