// hengine.hpp -- the hybrid search of hyb.c (same code) wrapped as a class for threads. See ../../README.md.
#pragma once
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <atomic>
#include <functional>
#include <string>
#include <vector>
typedef unsigned __int128 u128; typedef unsigned long long u64;
struct Engine {
long A; int SG, LMAX; long double LA; u64 ainv=0;
std::vector<long double> ZT,SZ,TMZ; std::vector<int> TMT; int NTM=0;
std::vector<long> BL; int NB=0; long BMAX=0; int COPRIME_A=1, NATIVE_ONLY=0;
std::vector<int> WORD=std::vector<int>(1<<16), PATH=std::vector<int>(4096);
int NOTREE=0, NOTMAX=0, NORESUME=0;
u64 NODES=0, LEAVES=0, CANDS=0, STEPS=0, CYC=0, BIGW=0, OVER=0; std::atomic<bool>* STOP=nullptr; std::atomic<double> PROG{0}; /* share of the 2-adic start classes finished, 0..1 */
  void done(int e){ PROG.store(PROG.load(std::memory_order_relaxed)+ldexp(1.0,-(e-1)),std::memory_order_relaxed); } std::string ERR; std::function<void(long,const int*,int)> EMITCB;
#define EPS 1e-12L
#define NL 160   /* limbs: 10240 bits */

int ctz128(u128 y){ u64 lo=(u64)y; return lo? __builtin_ctzll(lo) : 64+__builtin_ctzll((u64)(y>>64)); }
long gcdl(long x,long y){ while(y){long r=x%y;x=y;y=r;} return x<0?-x:x; }

void mul128(u128 x,u128 y,u128*hi,u128*lo){       /* full 256-bit product */
  u128 x0=(u64)x,x1=x>>64,y0=(u64)y,y1=y>>64;
  u128 p00=x0*y0,p01=x0*y1,p10=x1*y0,p11=x1*y1;
  u128 mid=(p00>>64)+(u64)p01+(u64)p10;
  *lo=(mid<<64)|(u64)p00; *hi=p11+(p01>>64)+(p10>>64)+(mid>>64); }
int cmpfrac(u128 c1,u128 d1,u128 c2,u128 d2){      /* sign of c1/d1 - c2/d2 */
  u128 h1,l1,h2,l2; mul128(c1,d2,&h1,&l1); mul128(c2,d1,&h2,&l2);
  if(h1!=h2){ return h1<h2?-1:1; } if(l1!=l2){ return l1<l2?-1:1; } return 0; }
u128 gcd128(u128 x,u128 y){ while(y){u128 r=x%y;x=y;y=r;} return x; }

int tmax(long double z){           /* largest t with Z_t >= z */
  int lo=0,hi=NTM-1,ans=-1;               /* TMZ sorted descending, TMT prefix max */
  while(lo<=hi){ int m=(lo+hi)/2; if(TMZ[m]*(1+1e-9L) >= z){ans=m;lo=m+1;} else hi=m-1; }
  return ans<0?0:TMT[ans]; }

u64 NODECYC=0;
void emit(long b,int t,int k){ (void)k; CYC++; EMITCB(b,WORD.data(),t); }

/* the prefix PATH[0..t-1] (k divisions) is a full cycle word for z* = C/D; emit it for every b with x* = b z* integral */
void close_here(u128 C,u128 D,int t,int k){
  if(t+k>LMAX) return;
  u128 g=gcd128(D,C); u128 beta=D/g;
  if(beta>(u128)BMAX) return;
  for(int j=0;j<NB;j++){ long b=BL[j]; if(b%(long)beta) continue;
    if(NATIVE_ONLY && (u128)b!=beta) continue;
    for(int l=0;l<t;l++) WORD[l]=PATH[l];
    NODECYC++; emit(b,t,k); }
}

/* big-number walk continuation: x in limbs, i letters, d divisions so far */
void walk_big(u64 *x,int n,u64 x0,long b,int i,int d,int Tm){
  BIGW++;
  for(;;){
    if(STOP->load(std::memory_order_relaxed)) return;
    /* y = a x + s b */
    u128 car=0; for(int l=0;l<n;l++){ u128 v=(u128)x[l]*A+car; x[l]=(u64)v; car=v>>64; }
    if(car){ if(n==NL){ OVER++; ERR="number too large (over 10240 bits)"; return; } x[n++]=(u64)car; }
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
struct HB { int j; int amb; long double z; u128 D, C; };   /* tightest drop bound so far */
void walk(u64 x0,long b,int i0,int d0,int ex,u128 ai,u128 ci,const HB*h,int iex){
  long double z0=(long double)x0/b; int Tm = NOTMAX ? LMAX : tmax(z0); if(!Tm) return;
  CANDS++;
  u128 x=x0; int i=0,d=0; const u128 LIM=((u128)1)<<120;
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
    if(STOP->load(std::memory_order_relaxed)) return;
    u128 y;
    if(x>LIM){ std::vector<u64> LV(NL); u64* L=LV.data(); memset(L,0,NL*sizeof(u64)); L[0]=(u64)x; L[1]=(u64)(x>>64); walk_big(L,L[1]?2:1,x0,b,i,d,Tm); return; }
    if(SG>0) y=x*A+b; else { u128 ax=x*A; if(ax<=(u128)b) return; y=ax-b; }
    int q=ctz128(y); x=y>>q; WORD[i++]=q; d+=q; STEPS++;
    if(i+d>LMAX) return;
    if(x==x0){ if(i>iex) emit(b,i,d); return; }
    if(x<x0) return;
    if(i>=Tm) return;
  }
}

void leaf(u64 r,int e,long double zlo,long double zhi,int i0,int d0,int ex,u128 ai,u128 ci,const HB*h,int iex){
  LEAVES++;
  u64 mask = e>=64 ? ~0ULL : (((u64)1)<<e)-1;
  for(int j=0;j<NB;j++){ long b=BL[j];
    u64 x=(r*(u64)b)&mask;
    long double xl=(long double)x;
    if(xl > b*zhi*(1+EPS) + 1e-6L) continue;
    if(xl < b*zlo*(1-EPS) - 1e-6L) continue;
    if(x==0) continue;
    if(COPRIME_A && gcdl((long)(x%(u64)A),A)!=1) continue;
    if(NATIVE_ONLY && gcdl((long)(x%(u64)b),b)!=1) continue;
    walk(x,b,i0,d0,ex,ai,ci,h,iex); }
}

/* node: z0 = r mod 2^e, e=d+1; i letters done; am = a^i mod 2^64, aim = a^{-i} mod 2^64, cm = c_i mod 2^64;
   ex: ai, ci exact (u128) valid;  ald, cld long double approximations */
void node(u64 r,int e,int i,int d,u64 am,u64 aim,u64 cm,int ex,u128 ai,u128 ci,
                 long double ald,long double cld,long double zlo,long double zhi,HB h,int iex){
  NODES++; if(STOP->load(std::memory_order_relaxed)) return;
  /* length prunes only while exact: a candidate that already closed inside the prefix was emitted at that node */
  if(ex){ if(i+1<LMAX && SZ[i+1]*(1+1e-9L) < zhi) zhi=SZ[i+1]*(1+1e-9L);
          if(i+1>=LMAX || zhi<zlo){ done(e); return; } }
  long double cap=(long double)BMAX*zhi;
  if(ldexpl(1.0L,e) > cap){ leaf(r,e,zlo,zhi,i,d,ex,ai,ci,&h,iex); done(e); return; }
  if(NOTREE){ /* ablation: plain minimum search, every odd x <= b*zhi */
    for(int j=0;j<NB;j++){ long b=BL[j]; u64 xm=(u64)(b*zhi*(1+EPS))+1; for(u64 x=1;x<=xm;x+=2){
      if(gcdl((long)(x%(u64)A),A)!=1) continue;
      if(NATIVE_ONLY && gcdl((long)(x%(u64)b),b)!=1) continue;
      walk(x,b,0,0,0,0,0,0,0); } } done(e); return; }
  u64 A1=am*(u64)A, Ai1, c1=(u64)A*cm + (((u64)1)<<d);
  { /* inverse of a mod 2^64 */ if(!ainv){ u64 v=A; for(int k=0;k<7;k++) v*=2-(u64)A*v; ainv=v; } Ai1=aim*ainv; }
  u64 N = A1*r + (SG>0? c1 : (u64)0-c1);
  u64 n0 = N>>e;                      /* valid mod 2^(64-e) */
  int q0=1; while(ldexpl(1.0L,e+q0-1) <= cap) q0++;   /* tail class: v2 >= q0, <=1 candidate per b */
  if(e+q0-1>63){ ERR="64-bit residue limit"; STOP->store(true); return; }
  u64 t0 = (u64)0 - n0*Ai1;           /* u with v2(n0 + A1 u) >= anything: u = -n0/A1 */
  int i1=i+1;
  u128 ai1=0, ci1=0; int ex1=0;
  if(ex){ u128 lim=((u128)1)<<100; if(ai < lim/(u128)A && ci < lim/(u128)A){ ai1=ai*(u128)A; ci1=ci*(u128)A+(((u128)1)<<d); ex1=1; } }
  long double ald1=ald*A, cld1=cld*A+ldexpl(1.0L,d);
  for(int q=1;q<q0;q++){
    int d1=d+q; if(ex && i1+d1>LMAX){ for(int qq=q;qq<q0;qq++) done(e+qq); break; }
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
      if(!above){ done(e+q); continue; }
      long double v;
      if(ex1){ u128 Dn=ai1-(((u128)1)<<d1); v=(long double)ci1/(long double)Dn;
               if(!h1.j || cmpfrac(ci1,Dn,h1.C,h1.D)>0){ h1.j=i1; h1.C=ci1; h1.D=Dn; closes=1; } }
      else { v=cld1/(ald1-ldexpl(1.0L,d1)); h1.amb=1; }
      v*=(1-EPS); if(v>lo) lo=v;
    }
    if(hi<lo){ done(e+q); continue; }
    PATH[i]=q;
    if(closes) close_here(h1.C,h1.D,i1,d1);     /* this prefix is itself a cycle word (z0 = C/D) */
    node(r1,e+q,i1,d1,A1,Ai1,c1 /* c_{i+1} mod 2^64 */,ex1,ai1,ci1,ald1,cld1,lo,hi,h1, ex1? i1 : iex);
  }
  /* tail: all q >= q0, one class mod 2^(e+q0-1) */
  u64 u = t0 & ((((u64)1)<<(q0-1))-1);
  leaf(r + (u<<e), e+q0-1, zlo, zhi, i, d, ex, ai, ci, &h, iex); done(e+q0-1);
}


  void run(long a,long blo,long bhi,int sign,int lmax,int nativeOnly,std::atomic<bool>* stop){
    A=a; SG=sign; LMAX=lmax; NATIVE_ONLY=nativeOnly; STOP=stop;
  LA=log2l((long double)A);
  NB=0; COPRIME_A=1;
  for(long b=blo;b<=bhi;b++) if(b&1){ if(gcdl(A,b)!=1) continue; BL.push_back(b); NB++; if(b>BMAX) BMAX=b; }
  ZT.assign(LMAX+2,0); SZ.assign(LMAX+3,0);
  for(int t=1;t<LMAX;t++){
    long double tl=t*LA; long double fr=tl-floorl(tl);
    if(fr<1e-9L||fr>1-1e-9L){ ERR="precision check failed"; return; }
    int k = SG>0 ? (int)floorl(tl)+1 : (int)floorl(tl);   /* the k with the largest bound */
    if(SG<0 && t+k>LMAX) k=LMAX-t;                          /* negative: a smaller k still fits the range */
    if(k<t || t+k>LMAX) continue;
    long double p=powl(2.0L,(long double)k/t);
    ZT[t] = SG>0 ? 1.0L/(p-A) : 1.0L/(A-p);
  }
  for(int t=LMAX;t>=1;t--) SZ[t] = (ZT[t]>SZ[t+1]?ZT[t]:SZ[t+1]);
  /* Tmax table */
  std::vector<int> idx(LMAX); NTM=0; for(int t=1;t<LMAX;t++) if(ZT[t]>0) idx[NTM++]=t;
  for(int x=1;x<NTM;x++){ int v=idx[x],y=x-1; while(y>=0 && ZT[idx[y]]<ZT[v]){ idx[y+1]=idx[y]; y--; } idx[y+1]=v; }
  TMZ.assign(NTM+1,0); TMT.assign(NTM+1,0);
  for(int j=0;j<NTM;j++){ TMZ[j]=ZT[idx[j]]; TMT[j]= j? (TMT[j-1]>idx[j]?TMT[j-1]:idx[j]) : idx[j]; }
  long double Z=SZ[1];
  if((long double)BMAX*Z > ldexpl(1.0L,60)){ ERR="bound too large"; return; }

    HB h0; h0.j=0; h0.amb=0; h0.D=0; h0.C=0; h0.z = SG>0 ? 1e4000L : -1.0L;
    if(NB) node(1,1,0,0,1,1,0,1,1,0,1.0L,0.0L,0.0L,Z*(1+1e-9L),h0,0);
  }
};
