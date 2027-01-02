// For an+b (h=2): in layer L=t+k, for every pair with D=2^k-a^t>0, enumerate all words
// (compositions of k into t positive letters), C=sum a^(t-1-j) 2^(s_j) exactly (128-bit),
// keep words with C>D (middle channel), record max gcd(C,D), beta_min=D/maxgcd,
// the set of betas <=255, and check the layer numerator law C'=aC+2^(s_{t-1}+x), gcd(C,C')=1.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned __int128 u128;
static u128 gcd128(u128 a,u128 b){while(b){u128 r=a%b;a=b;b=r;}return a;}
static int t,k; static unsigned long long A; static u128 D,apow[64];
static unsigned long long W,Wmid; static u128 gmax; static char betaok[256];
static void rec(int j,int s,u128 C){ // j letters placed, s=current partial sum, C=partial
  if(j==t){ if(s!=k) return; W++; if(C<=D) return; Wmid++;
     u128 g=gcd128(C%D,D); if(g==0) g=D; if(g>gmax) gmax=g;
     u128 beta=D/g; if(beta<=255) betaok[(int)beta]=1; return; }
  // place term for index j: a^(t-1-j) * 2^s
  u128 C2=C+apow[t-1-j]*((u128)1<<s);
  int rem=t-j-1; // letters still to place after this one
  if(j==t-1){ rec(j+1,k,C2); return; }
  for(int q=1; s+q+rem<=k; q++) rec(j+1,s+q,C2);
}
int main(int argc,char**argv){
  A=strtoull(argv[1],0,10); int L0=atoi(argv[2]),L1=atoi(argv[3]);
  printf("a,L,t,k,log2D,words,middle_words,log2_maxgcd,beta_min,betas_le255,b_served\n");
  for(int L=L0;L<=L1;L++) for(t=1;t<L;t++){ k=L-t;
    if(k>62) continue; long double lt=t*log2l((long double)A); if(lt>124) break;
    apow[0]=1; for(int i=1;i<=t;i++) apow[i]=apow[i-1]*A;
    u128 P=(u128)1<<k; if(P<=apow[t]) continue; D=P-apow[t];
    W=Wmid=0; gmax=0; for(int i=0;i<256;i++) betaok[i]=0;
    rec(0,0,0);
    int nb=0; char bl[600]="";
    for(int b=1;b<=255;b+=2){ if(b%3==0 && A%3==0){} int ok=0; // b served if some beta|b
       for(int be=1;be<=b;be+=2) if(betaok[be] && b%be==0){ok=1;break;}
       if(ok){ unsigned long long x=A,y=b; while(y){unsigned long long r=x%y;x=y;y=r;} if(x==1) nb++; } }
    int nbet=0; for(int be=1;be<256;be++) nbet+=betaok[be];
    double l2D=log2((double)D), l2g=gmax? log2((double)gmax):-1;
    double bmin=gmax? (double)(D/gmax):-1;
    printf("%llu,%d,%d,%d,%.4f,%llu,%llu,%.4f,%.6g,%d,%d,",A,L,t,k,l2D,W,Wmid,l2g,bmin,nbet,nb); for(int be=1;be<256;be++) if(betaok[be]) printf("%d;",be); printf("\n");
    fflush(stdout);
  }
}
