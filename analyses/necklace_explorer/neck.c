/* neck.c -- cycle explorer for accelerated maps T(n) = (a n + b) / 2^v  (a, b odd),
 * using rotation compression: every cycle is one primitive necklace (Lyndon word) of
 * positive letters q_0..q_{t-1} with sum k, so only Lyndon words are generated.
 *
 * Word quantities (project definitions):  t letters, k divisions, L = t + k,
 *   D = 2^k - a^t,  d_j = q_0+...+q_{j-1},  C = sum_j a^{t-1-j} 2^{d_j},
 *   integer cycle in an+b  <=>  m = |D|/gcd(|D|,b) divides C,   n_0 = b C / D.
 * All t rotations give the same cycle (rotation law 2^{q_0} C(rot Q) = a C(Q) + D),
 * so one representative per necklace is enough.
 *
 * Generation: FKM (Fredricksen-Kessler-Maiorana) recursion over integer letters,
 * restricted to sum k, with C mod m carried by Horner (one multiply-add per node).
 *
 * Usage:
 *   neck sys    a b Lmin Lmax [sign]  -> lines "W a b sign t k q_0 ... q_{t-1}" for every
 *                                       primitive word that closes into an integer cycle
 *   neck census a Lmin Lmax Bmax      -> lines "B beta t k q..." : every primitive word whose
 *                                       support beta = |D|/gcd(|D|,C) <= Bmax (all b at once)
 *   neck brute  a b Lmin Lmax [sign]  -> same as sys but over ALL words (no compression);
 *                                       reports only the minimal rotation of each cycle
 * sign: +1 positive cycles (D>0), -1 negative (D<0), 0 both (default).
 * Stats go to stderr: words visited, recursion nodes, time.
 * Exact u128 arithmetic: needs k <= 120 and t*log2(a) <= 120 (census: C < 2^127 too).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
typedef unsigned __int128 u128;
typedef __int128 i128;

static int MODE, T, K, SIGN; static long A, B, BMAX;
static int Q[256];
static u128 M, P2[256];             /* modulus and 2^d mod M (sys) or 2^d exact (census) */
static unsigned long long NODES, LEAVES, HITS, LYN;
static u128 ABSD; static int DSG;

static u128 g128(u128 x, u128 y){ while(y){u128 r=x%y;x=y;y=r;} return x; }
static void put128(FILE*f,u128 x){ char s[50]; int i=49; s[i]=0; if(!x) s[--i]='0'; while(x){s[--i]='0'+(int)(x%10);x/=10;} fputs(s+i,f); }

static void emit(void){
  HITS++;
  printf("W %ld %ld %d %d %d",A,B,DSG,T,K);
  for(int i=0;i<T;i++) printf(" %d",Q[i]); printf("\n");
}

/* FKM over letters >=1, length T, sum K; pos is 0-based next slot, p = current period. */
static void gen(int pos,int p,int sum,u128 C){
  NODES++;
  if(pos==T){ LEAVES++;
    if(p!=T || sum!=K) return;
    LYN++;
    if(MODE==1){ if(C%M==0) emit(); }
    else { u128 g=g128(ABSD,C); u128 beta=ABSD/g; if(beta<=(u128)BMAX){
        HITS++; printf("B "); put128(stdout,beta); printf(" %d %d %d",DSG,T,K);
        for(int i=0;i<T;i++) printf(" %d",Q[i]); printf("\n"); } }
    return; }
  int r=T-pos;                        /* letters still to place, including this one */
  int lo = pos==0 ? 1 : Q[pos-p];
  int first = pos==0 ? 0 : Q[0];
  for(int j=lo;;j++){
    if(pos==0){ if((long)j*r>K-sum) break; }
    else if(sum+j+(long)(r-1)*first > K) break;
    if(r==1 && sum+j!=K) continue;    /* last letter is forced */
    Q[pos]=j;
    u128 nc = MODE==1 ? (C*(u128)A + P2[sum])%M : C*(u128)A + P2[sum];
    gen(pos+1, j==lo && pos>0 ? p : pos+1, sum+j, nc);
  }
}

/* brute force: all compositions, keep words that close; dedupe by minimal rotation */
static int is_min_rot(void){
  for(int s=1;s<T;s++){ int c=0;
    for(int i=0;i<T;i++){ int x=Q[(s+i)%T], y=Q[i]; if(x!=y){ c = x<y ? -1 : 1; break; } }
    if(c<0) return 0;
    if(c==0) return 0;                 /* periodic: not primitive */
  } return 1; }
static void brute(int pos,int sum,u128 C){
  NODES++;
  if(pos==T){ LEAVES++; if(sum==K && C%M==0 && is_min_rot()) emit(); return; }
  int r=T-pos;
  for(int j=1;sum+j+(r-1)<=K;j++){
    if(r==1 && sum+j!=K) continue;
    Q[pos]=j; brute(pos+1,sum+j,(C*(u128)A+P2[sum])%M); }
}

int main(int argc,char**argv){
  if(argc<5){ fprintf(stderr,"see header for usage\n"); return 1; }
  int Lmin,Lmax;
  if(!strcmp(argv[1],"census")){ MODE=2; A=atol(argv[2]); Lmin=atoi(argv[3]); Lmax=atoi(argv[4]); BMAX=atol(argv[5]); SIGN=0; }
  else { MODE = !strcmp(argv[1],"brute") ? 3 : 1; A=atol(argv[2]); B=atol(argv[3]); Lmin=atoi(argv[4]); Lmax=atoi(argv[5]);
         SIGN = argc>6 ? atoi(argv[6]) : 0; }
  double la=log2((double)A);
  clock_t c0=clock();
  for(int L=Lmin;L<=Lmax;L++) for(int t=1;t<L;t++){
    int k=L-t;
    if(k>120 || t*la>120){ fprintf(stderr,"skip (%d,%d): beyond u128\n",t,k); continue; }
    u128 pk=((u128)1)<<k, at=1; for(int i=0;i<t;i++) at*=(u128)A;
    if(pk==at) continue;
    DSG = pk>at ? 1 : -1; ABSD = pk>at ? pk-at : at-pk;
    if(SIGN && SIGN!=DSG) continue;
    if(MODE==2){ if(t*la+k+log2(t)+1>126){ fprintf(stderr,"skip (%d,%d): C beyond u128\n",t,k); continue; }
      for(int d=0;d<=k;d++) P2[d]=((u128)1)<<d; }
    else { u128 g=g128(ABSD,(u128)B); M=ABSD/g;
      P2[0]=1%M; for(int d=1;d<=k;d++) P2[d]=(P2[d-1]*2)%M; }
    T=t; K=k;
    if(MODE==3) brute(0,0,0); else gen(0,1,0,0);
  }
  double sec=(double)(clock()-c0)/CLOCKS_PER_SEC;
  fprintf(stderr,"STATS mode=%s a=%ld b=%ld L=%d..%d nodes=%llu leaves=%llu lyndon=%llu hits=%llu sec=%.3f\n",
    argv[1],A,B,Lmin,Lmax,NODES,LEAVES,LYN,HITS,sec);
  return 0;
}
