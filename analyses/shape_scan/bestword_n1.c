// As defect/bestword.c, but only words whose candidate n = |b| C / |D| is at least 1 (|b| C >= |D|) are considered.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static u64 D,A,B,best,nbest,hits,W,Wok; static long double AB,DD,Af; static int T,K; static u64 pw[128]; static int cur[128],bw[128];
static u64 g(u64 x,u64 y){while(y){u64 r=x%y;x=y;y=r;}return x;}
static void rec(int m,int last,u64 c,long double cf){
  if(m==T){W++; if(cf*AB<DD*(1-1e-12L)) return; Wok++; u64 v=(u64)(((u128)c*B)%D); u64 d=v?g(D,v):D; if(d==D)hits++;
    if(d>best){best=d;nbest=1;for(int i=0;i<T;i++)bw[i]=cur[i];} else if(d==best)nbest++; return;}
  for(int j=last+1;j<=K-1-(T-1-m);j++){cur[m]=j; u64 c2=(u64)(((u128)c*A+pw[j])%D); rec(m+1,j,c2,cf*Af+ldexpl(1.0L,j));} }
int main(int argc,char**argv){u64 a=strtoull(argv[1],0,10);B=strtoull(argv[2],0,10);T=atoi(argv[3]);K=atoi(argv[4]);D=strtoull(argv[5],0,10);AB=strtold(argv[6],0);
  Af=(long double)a; A=a%D;B%=D; DD=(long double)D; pw[0]=1%D; for(int i=1;i<K;i++)pw[i]=(u64)(((u128)pw[i-1]*2)%D); cur[0]=0;
  rec(1,0,1%D,1.0L); printf("%llu %llu %llu %llu %llu",W,Wok,hits,best,nbest); for(int i=0;i<T;i++)printf(" %d",bw[i]); printf("\n"); return 0;}
