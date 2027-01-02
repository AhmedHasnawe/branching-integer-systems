// Enumerate every word of pair (t,k): exponents 0=s0<s1<...<s_{t-1}<=k-1,
// C = sum a^(t-1-i) 2^(s_i) taken mod M. Print W, number of words with M|C,
// and the largest gcd(C mod M, M) over all words.
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static u64 M,A,best,hits,W; static int T,K; static u64 pw[200];
static u64 g(u64 x,u64 y){while(y){u64 r=x%y;x=y;y=r;}return x;}
static void rec(int m,int last,u64 c){
  if(m==T){W++; u64 d=g(c,M); if(c==0){d=M;hits++;} if(d>best)best=d; return;}
  for(int j=last+1;j<=K-1-(T-1-m);j++){ u64 c2=(u64)(((u128)c*A+pw[j])%M); rec(m+1,j,c2);} }
int main(int argc,char**argv){A=strtoull(argv[1],0,10);T=atoi(argv[2]);K=atoi(argv[3]);M=strtoull(argv[4],0,10);
  A%=M; pw[0]=1%M; for(int i=1;i<K;i++)pw[i]=(u64)(((u128)pw[i-1]*2)%M);
  rec(1,0,1%M); printf("%llu %llu %llu\n",W,hits,best); return 0;}
