// core.hpp -- three cycle-search methods for ONE system an+b, run one after another for a fair speed comparison.
//   HYB : hybrid prefix tree + minimum bound (hengine.hpp = hyb.c, unchanged), exact big integers.
//   CYC : plain minimum-bound search (cutoff_layer/cyc.c): every odd start x <= M walked with 128-bit numbers;
//         walks that pass 2^120 are abandoned and counted (the run is then incomplete).
//   DIV : divisor-first (sterility/inverse/inv.c): keep a pair (t,k) only if a target support beta divides
//         D = 2^k - a^t and the window holds (s=+1: k <= t log2(a+beta); s=-1, beta<a: k >= t log2(a-beta)),
//         then read every word of the kept pair, C mod |D| by Horner, support = |D|/gcd(|D|,C).
//         Targets: beta = b (native cycles only) or every divisor of b (all cycles).
// Every method returns raw words; cycles are compared by their smallest element (signed) after the clock stops.
#pragma once
#include <boost/multiprecision/cpp_int.hpp>
#include <algorithm>
#include <chrono>
#include <map>
#include <mutex>
#include <numeric>
#include <thread>
#include "hengine.hpp"
typedef boost::multiprecision::cpp_int Big;

inline Big babs(const Big& x){ return x<0 ? Big(-x) : x; }
inline void wordDC(const std::vector<int>& q,int a,Big& D,Big& C){
  C=0; Big A=1; int d=0; for(int x:q){ C=C*a+(Big(1)<<d); d+=x; A*=a; } D=(Big(1)<<d)-A; }
struct Cycle { std::vector<int> q; std::vector<Big> els; Big D, C, beta; int t=0, k=0, sg=0; };   // els in a n + beta, from the minimum
inline Cycle makeCycle(const std::vector<int>& q,int a){
  Cycle c; Big D,C; wordDC(q,a,D,C); c.beta=babs(D)/gcd(babs(D),C); Big x=c.beta*C/D; std::vector<Big> e;
  for(int v:q){ e.push_back(x); x=(x*a+c.beta)/(Big(1)<<v); }
  if(x!=e[0]) throw std::runtime_error("orbit does not close");
  size_t m=0; for(size_t i=1;i<e.size();i++) if(babs(e[i])<babs(e[m])) m=i;
  c.q=q; std::rotate(c.q.begin(),c.q.begin()+m,c.q.end()); std::rotate(e.begin(),e.begin()+m,e.end());
  c.els=e; wordDC(c.q,a,c.D,c.C); c.t=(int)q.size(); c.k=std::accumulate(q.begin(),q.end(),0); c.sg=D>0?1:-1; return c; }
inline std::string wordStr(const std::vector<int>& q){ std::string s; for(int x:q){ if(s.size()) s+=' '; s+=std::to_string(x); } return s; }
inline long gcdL(long x,long y){ while(y){ long r=x%y; x=y; y=r; } return x<0?-x:x; }

enum { M_HYB=0, M_CYC=1, M_DIV=2, NMETH=3 };
inline const wchar_t* methodName(int m){ return m==M_HYB?L"الهجين":m==M_CYC?L"أصغر عنصر":L"القاسم أولًا"; }
inline const char* methodTag(int m){ return m==M_HYB?"hybrid":m==M_CYC?"minimum":"divisor-first"; }

struct Params { int a=5, b=27, L=200, sign=0; bool native=false; bool use[NMETH]={true,true,true}; };
inline const wchar_t* problem(const Params& p){
  if(p.a<3||p.a>99||p.a%2==0) return L"اكتب a عددًا فرديًا من 3 إلى 99.";
  if(p.b<1||p.b>99999||p.b%2==0) return L"اكتب b عددًا فرديًا موجبًا لا يزيد على 99999. للنظام an−b اختر الدورات السالبة.";
  if(gcdL(p.a,p.b)!=1) return L"يجب ألا يكون بين a وb عامل مشترك.";
  if(p.L<2||p.L>10000) return L"اكتب أقصى L من 2 إلى 10000.";
  if(!p.use[0]&&!p.use[1]&&!p.use[2]) return L"اختر طريقة واحدة على الأقل.";
  return nullptr; }

// one run of one method on one sign
struct Run { int m=0, sg=1; double sec=0; bool done=false, stopped=false; std::string err;
  u64 u1=0,u2=0,u3=0;          // HYB: tree nodes, walked starts, steps | CYC: starts, steps, overflowed walks | DIV: pairs total, pairs kept, words read
  long double est=0;           // DIV: words to read (computed before); CYC: starts to walk
  std::vector<std::vector<int>> words; };

// ---------- divisor-first ----------
inline u64 powmod(u64 x,u64 e,u64 m){ u128 r=1%m, y=x%m; while(e){ if(e&1) r=r*y%m; y=y*y%m; e>>=1; } return (u64)r; }
inline std::vector<long> divisorsOf(long b){ std::vector<long> v; for(long d=1;d<=b;d++) if(b%d==0) v.push_back(d); return v; }
struct DivPlan { struct P{ int t,k; std::vector<int> tg; long double words; }; std::vector<P> pairs; u64 total=0; long double words=0; bool tooBig=false; };
inline DivPlan divPlan(const Params& p,int sg){
  DivPlan pl; long double la=log2l((long double)p.a); std::vector<long> T = p.native? std::vector<long>{p.b} : divisorsOf(p.b);
  for(int t=1;t<p.L;t++) for(int k=t;t+k<=p.L;k++){
    long double lk=k, lt=t*la; if(sg>0 && !(lk>lt)) continue; if(sg<0 && !(lk<lt)) continue;
    pl.total++; std::vector<int> tg;
    for(long be:T){ u64 Dm = sg>0 ? (powmod(2,k,be)+be-powmod(p.a,t,be))%be : (powmod(p.a,t,be)+be-powmod(2,k,be))%be;
      if(Dm) continue;
      if(sg>0){ if(lk > t*log2l((long double)(p.a+be))+1e-12L) continue; }
      else if(be<p.a){ if(lk < t*log2l((long double)(p.a-be))-1e-12L) continue; }
      tg.push_back((int)be); }
    if(tg.empty()) continue;
    long double w=1; for(int i=1;i<t;i++) w=w*(k-t+i)/i;     // C(k-1,t-1)
    if(lt>120.0L) pl.tooBig=true;
    pl.pairs.push_back({t,k,tg,w}); pl.words+=w; }
  return pl; }
template<class U> struct DivRunner { int A,T,K; U DD; std::vector<U> P2; std::vector<int> TG,Q; std::vector<U> G; Run* R; std::atomic<bool>* stop; std::atomic<double>* prog; long double tot; u64 tick=0;
  static U g(U x,U y){ while(y){ U r=x%y; x=y; y=r; } return x; }
  void rec(int i,int d,U x){
    if(i==T){ if(d!=K) return; R->u3++;
      if(((++tick)&0xFFFF)==0) prog->store((double)(R->u3/tot));
      bool any=false; for(U gg:G) if(x%gg==0){ any=true; break; }   // support = tg needs gcd(D,C) = D/tg, so D/tg | C first
      if(!any) return;
      U be=DD/g(DD,x);
      for(int tg:TG) if((U)tg==be){
        for(int p=1;p<T;p++) if(T%p==0){ bool same=true; for(int u=0;u<T;u++) if(Q[u]!=Q[(u+p)%T]){ same=false; break; } if(same) return; }
        bool canon=true; for(int r=1;r<T&&canon;r++) for(int u=0;u<T;u++){ int x1=Q[(u+r)%T],x0=Q[u]; if(x1!=x0){ if(x1<x0) canon=false; break; } }
        if(canon) R->words.push_back(Q);       // one rotation per cycle (the smallest in lexicographic order)
        return; }
      return; }
    if(stop->load(std::memory_order_relaxed)) return;
    for(int q=1; d+q+(T-i-1)<=K; q++){
      if(i==T-1 && d+q!=K) continue;
      Q[i]=q; U nx = (i==T-1)? x : (U)( (x*(U)A + P2[d+q]) % DD );
      rec(i+1,d+q,nx); } }
  void pair(int t,int k,u128 D,const std::vector<int>& tg){ T=t; K=k; DD=(U)D; TG=tg; G.clear(); for(int b:tg) G.push_back(DD/(U)b); Q.assign(t,0); P2.assign(k+1,0); P2[0]=1%DD; for(int i=1;i<=k;i++) P2[i]=(P2[i-1]*2)%DD; rec(0,0,1%DD); }
};
inline void runDiv(const Params& p,Run& R,std::atomic<bool>* stop,std::atomic<double>* prog){
  DivPlan pl=divPlan(p,R.sg); R.u1=pl.total; R.u2=pl.pairs.size(); R.est=pl.words;
  if(pl.tooBig){ R.err="a^t > 2^120 in a kept pair"; return; }
  DivRunner<u64> D64; DivRunner<u128> D128;    // 64-bit arithmetic while |D| < 2^56 (then x*a + 2^d < 2^64), else 128-bit
  D64.A=D128.A=p.a; D64.R=D128.R=&R; D64.stop=D128.stop=stop; D64.prog=D128.prog=prog; D64.tot=D128.tot=std::max<long double>(1,pl.words);
  for(auto& P:pl.pairs){ if(stop->load()) return;
    u128 at=1; for(int i=0;i<P.t;i++) at*=(u128)p.a; u128 tk=((u128)1)<<P.k; u128 DD = R.sg>0? tk-at : at-tk;
    if(DD < (((u128)1)<<56)) D64.pair(P.t,P.k,DD,P.tg); else D128.pair(P.t,P.k,DD,P.tg);
    prog->store((double)(R.u3/D64.tot)); }
}

// ---------- minimum-bound search (cyc.c) ----------
inline long double minBoundZ(int a,int sg,int L){        // max over t of 1/(2^{k/t}-a) (s=+1) or 1/(a-2^{k/t}) (s=-1), the k with the largest bound, k>=t, t+k<=L
  long double la=log2l((long double)a), Z=0;
  for(int t=1;t<L;t++){ long double tl=t*la; int k = sg>0 ? (int)floorl(tl)+1 : (int)floorl(tl); if(sg<0 && t+k>L) k=L-t;
    if(k<t || t+k>L) continue; long double r=powl(2.0L,(long double)k/t); long double z= sg>0? 1.0L/(r-a) : 1.0L/(a-r); if(z>Z) Z=z; }
  return Z; }
inline void runCyc(const Params& p,Run& R,std::atomic<bool>* stop,std::atomic<double>* prog){
  long a=p.a,b=p.b; int sg=R.sg, L=p.L; u64 Mx=(u64)(b*minBoundZ(p.a,sg,L))+1; R.est=(long double)(Mx+1)/2;
  const u128 LIM=((u128)1)<<120; std::vector<int> w(L+2);
  for(u64 x=1;x<=Mx;x+=2){
    if((x&0x3FFF)==1){ if(stop->load(std::memory_order_relaxed)){ R.stopped=true; return; } prog->store((double)x/Mx); }
    if(x%a==0) continue; if(p.native && gcdL((long)(x%(u64)b),b)!=1) continue; R.u1++;
    u128 v=x; int t=0,k=0;
    for(;;){ u128 y; if(sg>0) y=v*a+b; else { u128 av=v*a; if(av<=(u128)b) break; y=av-b; }
      int q=0; while(!(y&1)){ y>>=1; q++; } R.u2++; w[t]=q; t++; k+=q;
      if(t+k>L) break; v=y;
      if(v==x){ R.words.push_back(std::vector<int>(w.begin(),w.begin()+t)); break; }
      if(v<x) break;
      if(v>LIM){ R.u3++; break; } } }
  prog->store(1); }

// ---------- hybrid ----------
inline void runHyb(const Params& p,Run& R,std::atomic<bool>* stop,std::atomic<double>* prog){
  Engine E; E.EMITCB=[&R](long,const int* q,int t){ R.words.push_back(std::vector<int>(q,q+t)); };
  std::atomic<bool> done{false};
  std::thread mon([&]{ while(!done){ prog->store(E.PROG.load()); std::this_thread::sleep_for(std::chrono::milliseconds(5)); } });
  auto t0=std::chrono::steady_clock::now(); E.run(p.a,p.b,p.b,R.sg,p.L,p.native?1:0,stop);
  R.sec=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count(); done=true; mon.join();
  R.u1=E.NODES; R.u2=E.CANDS; R.u3=E.STEPS; if(E.ERR.size()) R.err=E.ERR; prog->store(1); }

// ---------- comparison ----------
struct Found { Big min; Big f; Cycle c; bool by[NMETH]={false,false,false}; };   // f = b / beta (1 = native)
struct Compare {
  Params p; std::vector<Run> runs; std::atomic<bool> stop{false}; std::atomic<int> cur{-1}; std::atomic<double> prog{0}; std::atomic<bool> finished{false};
  std::mutex mx; std::thread th; std::map<Big,Found> cyc; std::string err;
  ~Compare(){ stop=true; if(th.joinable()) th.join(); }
  void plan(){ std::vector<int> sg; if(p.sign>=0) sg.push_back(1); if(p.sign<=0) sg.push_back(-1);
    for(int m=0;m<NMETH;m++) if(p.use[m]) for(int s:sg){ Run r; r.m=m; r.sg=s; runs.push_back(r); } }
  void collect(Run& r){ for(auto& q:r.words){ try{ Cycle c=makeCycle(q,p.a); Big f=Big(p.b)/c.beta; if(Big(p.b)%c.beta!=0) continue;
        if(p.native && f!=1) continue; Big mn=c.els[0]*f; auto it=cyc.find(mn);
        if(it==cyc.end()){ Found F; F.min=mn; F.f=f; F.c=c; F.by[r.m]=true; cyc[mn]=F; } else it->second.by[r.m]=true; }
      catch(std::exception& e){ err=e.what(); } } }
  void runAll(){ for(size_t i=0;i<runs.size();i++){ if(stop) break; cur=(int)i; prog=0; Run& r=runs[i];
      auto t0=std::chrono::steady_clock::now();
      if(r.m==M_HYB) runHyb(p,r,&stop,&prog); else if(r.m==M_CYC) runCyc(p,r,&stop,&prog); else runDiv(p,r,&stop,&prog);
      if(r.m!=M_HYB) r.sec=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count(); r.stopped = r.stopped || stop.load(); r.done=true;
      std::lock_guard<std::mutex> g(mx); collect(r); }
    finished=true; }
  void start(){ plan(); th=std::thread([this]{ runAll(); }); }
  void join(){ if(th.joinable()) th.join(); }
  int cyclesOf(const Run& r){ int n=0; for(auto& kv:cyc) if(kv.second.by[r.m] && kv.second.c.sg==r.sg) n++; return n; }
  bool complete(const Run& r){ return r.done && !r.stopped && r.err.empty() && !(r.m==M_CYC && r.u3>0); }
};
