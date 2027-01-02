/* hyb.c -- hybrid cycle explorer for accelerated maps T(x) = (a x + b) / 2^v  (a, b odd)
 *
 * Combines the minimum-bound search (cutoff_layer/cyc.c) with the word tree (necklace_explorer).
 * Every cycle is found once, at its minimum m (smallest |x|), together with its word read from m.
 *
 * Normalised variable z = x / b (a 2-adic unit and a positive rational).  Then
 *   v2(a x + s b) = v2(a z + s),   s = +1 (positive cycles) or -1 (negative cycles, x = |n|),
 * so the letters of x in an+b are the letters of z under the root map (a z + s)/2^v.  The word tree,
 * the drop bounds and the minimum bounds are therefore the same for every b (multi-b mode).
 *
 * Tree node = prefix q_0..q_{i-1}, d = q_0+...+q_{i-1}:
 *   z_i = (a^i z0 + s c_i) / 2^d,  c_0 = 0,  c_{i+1} = a c_i + 2^{d_i}
 *   the prefix holds  <=>  z0 lies in ONE residue class r mod 2^{d+1}   (PROVED, see README)
 *   minimum reading: z_i >= z0, i.e.
 *     s=+1: if 2^d > a^i then z0 <= c_i/(2^d - a^i)        (upper bound)
 *     s=-1: need a^i > 2^d (else prune), then z0 >= c_i/(a^i - 2^d)   (lower bound)
 *   minimum bound per cycle length t: z0 <= Z_t = 1/(2^{k/t}-a)  (s=+1, smallest k with 2^k>a^t, t+k<=Lmax)
 *                                     z0 <= Z_t = 1/(a-2^{k/t})  (s=-1, largest k>=t with 2^k<a^t)
 *   a node with i letters needs some t >= i+1, so z0 <= max_{t>i} Z_t.
 * When 2^e > Bmax * zhi (e = d+1 bits known) each b has at most one candidate x = r*b mod 2^e:
 * the tree stops and that number is walked directly (exact: 128-bit, then multi-limb integers),
 * until it returns to x0 (cycle), drops below x0, passes Lmax, or passes Tmax(z0) letters.
 *
 * Usage:  hyb a b_lo b_hi sign Lmax [native]   (all odd b in [b_lo,b_hi] coprime to a; b_lo=b_hi for one system;
 *         "native" keeps only starts with gcd(x,b)=1, i.e. Native cycles, as cyc.c does)
 * Output: "W a b sign t k q_0 .. q_{t-1}" per cycle (format of neck.c, feed to post.py), stats on stderr.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
typedef unsigned __int128 u128; typedef unsigned long long u64;

static long long A; static int SG, LMAX, MR; static long double LA, DEL; static unsigned __int128 LIMW;
static long double *ZT, *SZ; static int *TMT; static long double *TMZ; static int NTM;
static long long *BL; static int NB; static long long BMAX; static int COPRIME_A, NATIVE_ONLY;
static int *WORD, *PATH;   /* sized LMAX+2 in main */
static int NOTREE, NOTMAX, NORESUME;
static u64 NODES, LEAVES, CANDS, STEPS, CYC, BIGW, OVER;
#define EPS 1e-12L
static int NL; static u64 *BIGBUF;   /* limbs for big walks: sized in main from a and Lmax, so a walk never overflows */

static int ctz128(u128 y){ u64 lo=(u64)y; return lo? __builtin_ctzll(lo) : 64+__builtin_ctzll((u64)(y>>64)); }
static long long gcdl(long long x,long long y){ while(y){long long r=x%y;x=y;y=r;} return x<0?-x:x; }

static void mul128(u128 x,u128 y,u128*hi,u128*lo){       /* full 256-bit product */
  u128 x0=(u64)x,x1=x>>64,y0=(u64)y,y1=y>>64;
  u128 p00=x0*y0,p01=x0*y1,p10=x1*y0,p11=x1*y1;
  u128 mid=(p00>>64)+(u64)p01+(u64)p10;
  *lo=(mid<<64)|(u64)p00; *hi=p11+(p01>>64)+(p10>>64)+(mid>>64); }
static int cmpfrac(u128 c1,u128 d1,u128 c2,u128 d2){      /* sign of c1/d1 - c2/d2 */
  u128 h1,l1,h2,l2; mul128(c1,d2,&h1,&l1); mul128(c2,d1,&h2,&l2);
  if(h1!=h2){ return h1<h2?-1:1; } if(l1!=l2){ return l1<l2?-1:1; } return 0; }
static u128 gcd128(u128 x,u128 y){ while(y){u128 r=x%y;x=y;y=r;} return x; }

static int tmax(long double z){           /* largest t with Z_t >= z */
  int lo=0,hi=NTM-1,ans=-1;               /* TMZ sorted descending, TMT prefix max */
  while(lo<=hi){ int m=(lo+hi)/2; if(TMZ[m]*(1+1e-9L) >= z){ans=m;lo=m+1;} else hi=m-1; }
  return ans<0?0:TMT[ans]; }

static u64 NODECYC;
static void emit(long long b,int t,int k){ CYC++; printf("W %lld %lld %d %d %d",A,b,SG,t,k);
  for(int j=0;j<t;j++){ printf(" %d",WORD[j]); } printf("\n"); }

/* the prefix PATH[0..t-1] (k divisions) is a full cycle word for z* = C/D; emit it for every b with x* = b z* integral */
static void close_here(u128 C,u128 D,int t,int k){
  if(t+k>LMAX) return;
  u128 g=gcd128(D,C); u128 beta=D/g;
  if(beta>(u128)BMAX) return;
  for(int j=0;j<NB;j++){ long long b=BL[j]; if(b%(long long)beta) continue;
    if(NATIVE_ONLY && (u128)b!=beta) continue;
    for(int l=0;l<t;l++) WORD[l]=PATH[l];
    NODECYC++; emit(b,t,k); }
}

/* big-number walk continuation: x in limbs, i letters, d divisions so far */
static void walk_big(u64 *x,int n,u64 x0,long long b,int i,int d,int Tm){
  BIGW++;
  for(;;){
    /* y = a x + s b */
    u128 car=0; for(int l=0;l<n;l++){ u128 v=(u128)x[l]*A+car; x[l]=(u64)v; car=v>>64; }
    if(car){ if(n==NL){ OVER++; fprintf(stderr,"OVER b=%lld x0=%llu\n",b,x0); return; } x[n++]=(u64)car; }
    if(SG>0){ u128 v=(u128)x[0]+b; x[0]=(u64)v; int l=1; u64 c=(u64)(v>>64); while(c&&l<n){ v=(u128)x[l]+c; x[l]=(u64)v; c=(u64)(v>>64); l++; } if(c) x[n++]=c; }
    else { u64 bo = x[0] < (u64)b; x[0]-= (u64)b; int l=1; while(bo&&l<n){ bo = x[l]==0; x[l]--; l++; } while(n>1&&!x[n-1]) n--; }
    int w=0; while(!x[w]) w++; int q=64*w+__builtin_ctzll(x[w]);
    int sh=q/64, sb=q%64;
    for(int l=0;l+sh<n;l++){ u64 v=x[l+sh]>>sb; if(sb&&l+sh+1<n) v|=x[l+sh+1]<<(64-sb); x[l]=v; }
    n-=sh; while(n>1&&!x[n-1]) n--;
    WORD[i++]=q; d+=q; STEPS++;
    if(i+d>LMAX) return;
    if(n==1){ if(x[0]==x0){ emit(b,i,d); return; } if(x[0]<x0) return; }
    if(i>=Tm) return;
    if(n<=1 && x[0] < ((u64)1<<56)){ /* back to small: continue with u128 (rare) */ }
  }
}

/* walk x0 in system b; resume from the tree node (i0 letters, d0 divisions, exact a^i0 = ai, c_i0 = ci) when possible */
typedef struct { int j; int amb; long double z; u128 D, C; } HB;   /* tightest drop bound so far */
static void walk(u64 x0,long long b,int i0,int d0,int ex,u128 ai,u128 ci,const HB*h,int iex){
  long double z0=(long double)x0/b; int Tm = NOTMAX ? LMAX : tmax(z0); if(!Tm) return;
  CANDS++;
  u128 x=x0; int i=0,d=0; const u128 LIM=LIMW;
  if(i0>0 && ex && !NORESUME && h && !h->amb && ai < (((u128)1)<<62) && ci < (((u128)1)<<62) && i0<Tm){
    /* a return to x0 inside the prefix can only happen at the step that set the tightest bound (PROVED, README) */
    if(h->j>0 && cmpfrac((u128)x0,(u128)b,h->C,h->D)==0) return;   /* closed at step h->j: emitted at that node */
    u128 num = ai*(u128)x0;                       /* < 2^122 */
    u128 bc = ci*(u128)b;                         /* < 2^93 */
    if(SG>0) num += bc; else { if(num<=bc) return; num -= bc; }
    x = num>>d0; i=i0; d=d0; for(int j=0;j<i0;j++) WORD[j]=PATH[j];
    if(x<x0) return;                              /* cannot happen: node bounds */
  }
  for(;;){
    u128 y;
    if(x>LIM){ u64 *L=BIGBUF; L[0]=(u64)x; L[1]=(u64)(x>>64); walk_big(L,L[1]?2:1,x0,b,i,d,Tm); return; }
    if(SG>0) y=x*A+b; else { u128 ax=x*A; if(ax<=(u128)b) return; y=ax-b; }
    int q=ctz128(y); x=y>>q; WORD[i++]=q; d+=q; STEPS++;
    if(i+d>LMAX) return;
    if(x==x0){ if(i>iex) emit(b,i,d); return; }
    if(x<x0) return;
    if(i>=Tm) return;
  }
}

static void leaf(u64 r,int e,long double zlo,long double zhi,int i0,int d0,int ex,u128 ai,u128 ci,const HB*h,int iex){
  LEAVES++;
  u64 mask = e>=64 ? ~0ULL : (((u64)1)<<e)-1;
  for(int j=0;j<NB;j++){ long long b=BL[j];
    u64 x=(r*(u64)b)&mask;
    long double xl=(long double)x;
    if(xl > b*zhi*(1+EPS) + 1e-6L) continue;
    if(xl < b*zlo*(1-EPS) - 1e-6L) continue;
    if(x==0) continue;
    if(COPRIME_A && x%A==0) continue;
    if(NATIVE_ONLY && gcdl((long long)(x%(u64)b),b)!=1) continue;
    walk(x,b,i0,d0,ex,ai,ci,h,iex); }
}

/* node: z0 = r mod 2^e, e=d+1; i letters done; am = a^i mod 2^64, aim = a^{-i} mod 2^64, cm = c_i mod 2^64;
   ex: ai, ci exact (u128) valid;  ald, cld long double approximations */
/* progress: share of the odd residue classes mod 2^e already finished (a class mod 2^E weighs 2^-(E-1); root = 1) */
void (*HYB_PROGRESS)(double)=0; static long double DONEW=0;
#define COVER(E) (DONEW+=ldexpl(1.0L,-((E)-1)))
static void node(u64 r,int e,int i,int d,u64 am,u64 aim,u64 cm,int ex,u128 ai,u128 ci,
                 long double ald,long double cld,long double zlo,long double zhi,HB h,int iex){
  NODES++; if(HYB_PROGRESS && !(NODES&1023)) HYB_PROGRESS((double)DONEW);
  /* length prunes only while exact: a candidate that already closed inside the prefix was emitted at that node */
  if(ex){ if(i+1<LMAX && SZ[i+1]*(1+1e-9L) < zhi) zhi=SZ[i+1]*(1+1e-9L);
          if(i+1>=LMAX || zhi<zlo){ COVER(e); return; } }
  long double cap=(long double)BMAX*zhi;
  if(ldexpl(1.0L,e) > cap){ COVER(e); leaf(r,e,zlo,zhi,i,d,ex,ai,ci,&h,iex); return; }
  if(NOTREE){ COVER(e); /* ablation: plain minimum search, every odd x <= b*zhi */
    for(int j=0;j<NB;j++){ long long b=BL[j]; u64 xm=(u64)(b*zhi*(1+EPS))+1; for(u64 x=1;x<=xm;x+=2){
      if(x%A==0) continue;
      if(NATIVE_ONLY && gcdl((long long)(x%(u64)b),b)!=1) continue;
      walk(x,b,0,0,0,0,0,0,0); } } return; }
  u64 A1=am*(u64)A, Ai1, c1=(u64)A*cm + (((u64)1)<<d);
  { /* inverse of a mod 2^64 */ static u64 ainv=0; if(!ainv){ u64 v=A; for(int k=0;k<7;k++) v*=2-(u64)A*v; ainv=v; } Ai1=aim*ainv; }
  u64 N = A1*r + (SG>0? c1 : (u64)0-c1);
  u64 n0 = N>>e;                      /* valid mod 2^(64-e) */
  int q0=1; while(ldexpl(1.0L,e+q0-1) <= cap) q0++;   /* tail class: v2 >= q0, <=1 candidate per b */
  if(e+q0-1>63){ fprintf(stderr,"precision limit e=%d\n",e+q0-1); exit(2); }
  u64 t0 = (u64)0 - n0*Ai1;           /* u with v2(n0 + A1 u) >= anything: u = -n0/A1 */
  int i1=i+1;
  u128 ai1=0, ci1=0; int ex1=0;
  if(ex){ u128 lim=((u128)1)<<100; if(ai < lim/(u128)A && ci < lim/(u128)A){ ai1=ai*(u128)A; ci1=ci*(u128)A+(((u128)1)<<d); ex1=1; } }
  long double ald1=ald*A, cld1=cld*A+ldexpl(1.0L,d);
  for(int q=1;q<q0;q++){
    int d1=d+q; if(ex && i1+d1>LMAX){ for(int qq=q;qq<q0;qq++) COVER(e+qq); break; }
    u64 u = (t0 + (((u64)1)<<(q-1))) & ((((u64)1)<<q)-1);
    u64 r1 = r + (u<<e);
    long double lo=zlo, hi=zhi; HB h1=h; int closes=0;
    if(SG>0){
      int above = ex1 ? ((((u128)1)<<d1) > ai1) : (ldexpl(1.0L,d1) > ald1*(1+1e-15L));
      if(above){ long double v;
        if(ex1){ u128 Dn=(((u128)1)<<d1)-ai1; v=(long double)ci1/(long double)Dn;
                 if(!h1.j || cmpfrac(ci1,Dn,h1.C,h1.D)<0){ h1.j=i1; h1.C=ci1; h1.D=Dn; closes=1; } }
        else { v=cld1/(ldexpl(1.0L,d1)-ald1); h1.amb=1; }
        v*=(1+EPS); if(v<hi) hi=v; }
    } else {
      int above = ex1 ? (ai1 > (((u128)1)<<d1)) : (ald1 > ldexpl(1.0L,d1)*(1+1e-15L));
      if(!above){ COVER(e+q); continue; }
      long double v;
      if(ex1){ u128 Dn=ai1-(((u128)1)<<d1); v=(long double)ci1/(long double)Dn;
               if(!h1.j || cmpfrac(ci1,Dn,h1.C,h1.D)>0){ h1.j=i1; h1.C=ci1; h1.D=Dn; closes=1; } }
      else { v=cld1/(ald1-ldexpl(1.0L,d1)); h1.amb=1; }
      v*=(1-EPS); if(v>lo) lo=v;
    }
    if(hi<lo){ COVER(e+q); continue; }
    PATH[i]=q;
    if(closes) close_here(h1.C,h1.D,i1,d1);     /* this prefix is itself a cycle word (z0 = C/D) */
    node(r1,e+q,i1,d1,A1,Ai1,c1 /* c_{i+1} mod 2^64 */,ex1,ai1,ci1,ald1,cld1,lo,hi,h1, ex1? i1 : iex);
  }
  /* tail: all q >= q0, one class mod 2^(e+q0-1) */
  u64 u = t0 & ((((u64)1)<<(q0-1))-1);
  COVER(e+q0-1);
  leaf(r + (u<<e), e+q0-1, zlo, zhi, i, d, ex, ai, ci, &h, iex);
}

int main(int argc,char**argv){
  if(argc<6){ fprintf(stderr,"usage: hyb a b_lo b_hi sign Lmax\n"); return 1; }
  A=atoll(argv[1]); long long blo=atoll(argv[2]), bhi=atoll(argv[3]); SG=atoi(argv[4]); LMAX=atoi(argv[5]); NATIVE_ONLY = argc>6 && !strcmp(argv[6],"native");
  NOTREE = getenv("HYB_NOTREE")!=0; NOTMAX = getenv("HYB_NOTMAX")!=0; NORESUME = getenv("HYB_NORESUME")!=0;
  LA=log2l((long double)A);
  if(A<3 || !(A&1)){ fprintf(stderr,"a must be odd, a >= 3\n"); return 2; }
  MR=0; for(int r=2;r<=63;r++) if((u64)A==((1ULL<<r)-1)) MR=r;
  if(MR) DEL=log1pl(-ldexpl(1.0L,-MR))/0.693147180559945309417232121458176568L;
  { int bits=64-__builtin_clzll((u64)A); int sh=126-bits; if(sh>120) sh=120; LIMW=((u128)1)<<sh; }   /* x LIMW a + b < 2^128 */
  /* a walk has i+d <= LMAX with d >= i, and each letter adds at most log2(a) bits: bits <= 128 + log2(a) LMAX */
  NL=(int)((128.0L+(LA+1.0L)*LMAX)/64.0L)+8; BIGBUF=malloc(sizeof(u64)*NL);
  WORD=malloc(sizeof(int)*(LMAX+2)); PATH=malloc(sizeof(int)*(LMAX+2));
  if(!BIGBUF||!WORD||!PATH){ fprintf(stderr,"out of memory\n"); return 2; }
  BL=malloc(sizeof(long long)*(bhi/2+2)); NB=0; COPRIME_A=1;
  for(long long b=blo;b<=bhi;b++) if(b&1){ if(gcdl(A,b)!=1) continue; BL[NB++]=b; if(b>BMAX) BMAX=b; }
  ZT=calloc(LMAX+2,sizeof(long double)); SZ=calloc(LMAX+3,sizeof(long double));
  for(int t=1;t<LMAX;t++){
    int kf;   /* floor(t log2 a) */
    if(MR){   /* a = 2^r - 1: t log2 a = r t + t log2(1 - 2^-r), the small part computed with full relative precision */
      long double dt=t*DEL, fl=floorl(dt), fr=dt-fl; kf=MR*t+(int)fl;
      long double nr=roundl(dt);   /* dt < 0 is certain; only closeness to a nonzero integer is in doubt */
      (void)fr; if(nr!=0 && fabsl(dt-nr) < 1e-15L*(-dt)){ fprintf(stderr,"precision: t=%d\n",t); return 2; } }
    else { long double tl=t*LA; long double fr=tl-floorl(tl);
      if(fr<1e-9L||fr>1-1e-9L){ fprintf(stderr,"precision: t=%d\n",t); return 2; } kf=(int)floorl(tl); }
    int k = SG>0 ? kf+1 : kf;   /* the k with the largest bound */
    if(SG<0 && t+k>LMAX) k=LMAX-t;                          /* negative: a smaller k still fits the range */
    if(k<t || t+k>LMAX) continue;
    if(MR){ /* 2^(k/t) - a = 2^r (2^((k - r t)/t) - 1) + 1, exact 1 when k = r t */
      long double pma = (k==MR*t) ? 1.0L : ldexpl(expm1l((long double)(k-MR*t)/t*0.693147180559945309417232121458176568L),MR)+1.0L;
      ZT[t] = SG>0 ? 1.0L/pma : 1.0L/(-pma); }
    else { long double p=powl(2.0L,(long double)k/t);
      ZT[t] = SG>0 ? 1.0L/(p-A) : 1.0L/(A-p); }
  }
  for(int t=LMAX;t>=1;t--) SZ[t] = (ZT[t]>SZ[t+1]?ZT[t]:SZ[t+1]);
  /* Tmax table */
  int *idx=malloc(sizeof(int)*LMAX); NTM=0; for(int t=1;t<LMAX;t++) if(ZT[t]>0) idx[NTM++]=t;
  for(int x=1;x<NTM;x++){ int v=idx[x],y=x-1; while(y>=0 && ZT[idx[y]]<ZT[v]){ idx[y+1]=idx[y]; y--; } idx[y+1]=v; }
  TMZ=malloc(sizeof(long double)*(NTM+1)); TMT=malloc(sizeof(int)*(NTM+1));
  for(int j=0;j<NTM;j++){ TMZ[j]=ZT[idx[j]]; TMT[j]= j? (TMT[j-1]>idx[j]?TMT[j-1]:idx[j]) : idx[j]; }
  long double Z=SZ[1];
  if((long double)BMAX*Z > ldexpl(1.0L,60)){ fprintf(stderr,"bound too large for 64-bit residues\n"); return 2; }
  fprintf(stderr,"INFO a=%lld b=%lld..%lld (%d systems) sign=%d Lmax=%d Zmax=%.6Lf Mmax=%.0Lf\n",A,blo,bhi,NB,SG,LMAX,Z,(long double)BMAX*Z);
  clock_t c0=clock();
  HB h0; h0.j=0; h0.amb=0; h0.D=0; h0.C=0; h0.z = SG>0 ? 1e4000L : -1.0L;
  if(NB) node(1,1,0,0,1,1,0,1,1,0,1.0L,0.0L,0.0L,Z*(1+1e-9L),h0,0);
  if(HYB_PROGRESS) HYB_PROGRESS((double)DONEW);
  double sec=(double)(clock()-c0)/CLOCKS_PER_SEC;
  fprintf(stderr,"COVER %.12Lf\nSTATS nodes=%llu leaves=%llu walked=%llu steps=%llu bigwalks=%llu cycles=%llu (at tree nodes %llu) over=%llu sec=%.3f\n",
          DONEW,NODES,LEAVES,CANDS,STEPS,BIGW,CYC,NODECYC,OVER,sec);
  return OVER?3:0;
}
