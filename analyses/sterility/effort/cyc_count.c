// native cycle search: ./cyc a b sign Lmax  -> lines "C min t k" ; "O start" overflow ; "M Mmax"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned __int128 u128;
static unsigned long gcdl(unsigned long x, unsigned long y){while(y){unsigned long r=x%y;x=y;y=r;}return x;}
int main(int argc,char**argv){
  long a=atol(argv[1]), b=atol(argv[2]); int sg=atoi(argv[3]); int Lmax=atoi(argv[4]);
  long double la=log2l((long double)a); long double Mmax=0;
  for(int t=1;t<Lmax;t++) for(int k=1;t+k<=Lmax;k++){
    long double r=powl(2.0L,(long double)k/t); long double M;
    if(sg>0){ if((long double)k<=t*la) continue; M=b/(r-a);} else { if((long double)k>=t*la) continue; M=b/(a-r);}
    if(M>Mmax) Mmax=M;}
  unsigned long Mx=(unsigned long)Mmax+1; printf("M %lu\n",Mx);
  u128 LIM=((u128)1)<<120; unsigned long long ST=0,NS=0;
  for(unsigned long x=1;x<=Mx;x+=2){
    if(x%a==0) continue; NS++;
    u128 v=x; int t=0,k=0; int ov=0;
    while(1){
      u128 w;
      if(sg>0) w=v*a+b; else { u128 av=v*a; if(av<=(u128)b) break; w=av-b; }
      t++; ST++; while(!(w&1)){w>>=1;k++;}
      if(t+k>Lmax) break;
      v=w;
      if(v==x){ printf("C %lu %d %d\n",x,t,k); break;}
      if(v<x) break;
      if(v>LIM){ov=1;break;}
    }
    if(ov) printf("O %lu\n",x);
  }
  fprintf(stderr,"starts %llu steps %llu\n",NS,ST); return 0;}
