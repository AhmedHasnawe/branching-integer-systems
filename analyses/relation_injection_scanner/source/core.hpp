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
inline const wchar_t* methodName(int m){ return m==M_HYB?L"الهجين":m==M_CYC?L"أصغر عنصر":L"القاسم أولًا (التقاء)"; }
inline const char* methodTag(int m){ return m==M_HYB?"hybrid":m==M_CYC?"minimum":"divisor-first"; }

struct Params { int a=5, b=27, L=200, sign=0; bool native=false; bool use[NMETH]={true,true,true};
  long a0=5, b0=27;      // the system as typed
  long f0=1;             // Cycles(a0,b0) = f0 * Cycles(a,b)
  int halvings=0;        // times a and b were both halved (h = 2, even-even branch)
  std::string bad; };
// Step 0 of relation injection (proved): (1) a, b both even: odd n -> (a n + b)/2^v equals (a/2 n + b/2)/2^(v-1), same cycles;
// (2) p | a and p | b: every cycle element is a multiple of p and Cycles(a,b) = p * Cycles(a, b/p).
inline void reduce(Params& p){ long a=p.a0, b=p.b0; p.f0=1; p.halvings=0; p.bad.clear();
  if(a<=0||b<=0){ p.bad="input"; return; }
  while(a%2==0 && b%2==0){ a/=2; b/=2; p.halvings++; }
  if((a+b)%2){ p.bad="parity"; p.a=(int)std::min<long>(a,1<<30); p.b=(int)std::min<long>(b,1<<30); return; }
  for(;;){ long g=gcdL(a,b); if(g==1) break; b/=g; p.f0*=g; }
  p.a=(int)std::min<long>(a,1<<30); p.b=(int)std::min<long>(b,1<<30); }
inline const wchar_t* problem(const Params& p){
  if(p.a0<1||p.b0<1||p.a0>9999999||p.b0>99999999) return L"اكتب a وb عددين موجبين.";
  if(p.bad=="parity") return L"بعد الاختزال صار أحد العددين a وb زوجيًا والآخر فرديًا: هذا نظام يسمح بضربين متتاليين (MM) وليس من صنف no-MM.";
  if(p.a<3||p.a>99) return L"بعد الاختزال يجب أن يكون a فرديًا من 3 إلى 99.";
  if(p.b<1||p.b>99999) return L"بعد الاختزال يجب ألا يزيد b على 99999. للنظام an−b اختر الدورات السالبة.";
  if(p.L<2||p.L>10000) return L"اكتب أقصى L من 2 إلى 10000.";
  if(!p.use[0]&&!p.use[1]&&!p.use[2]) return L"اختر طريقة واحدة على الأقل.";
  return nullptr; }

// one run of one method on one sign
struct Run { int m=0, sg=1; double sec=0; bool done=false, stopped=false; std::string err;
  u64 u1=0,u2=0,u3=0;          // HYB: tree nodes, walked starts, steps | CYC: starts, steps, overflowed walks | DIV: pairs total, pairs kept, words read
  long double est=0;           // DIV: words to read (computed before); CYC: starts to walk
  std::vector<std::vector<int>> words; };

// ---------- divisor-first with relation injection (meet in the middle) ----------
// Injection: a word w closes a cycle of an+b  iff  beta(w) | b  iff  Cbar(w) = 0 mod N,  N = |D| / gcd(|D|, b).
// Cbar(PQ) = a^{t_Q} Cbar(P) + 2^{k_P} Cbar(Q): store the left halves P by residue, look up each right half Q.
// beta is the same for every rotation, so only words whose first letter is their largest letter are read.
inline u64 powmod(u64 x,u64 e,u64 m){ u128 r=1%m, y=x%m; while(e){ if(e&1) r=r*y%m; y=y*y%m; e>>=1; } return (u64)r; }
inline std::vector<long> divisorsOf(long b){ std::vector<long> v; for(long d=1;d<=b;d++) if(b%d==0) v.push_back(d); return v; }
inline long double binomL(int n,int r){ if(r<0||n<r) return 0; long double w=1; for(int i=1;i<=r;i++) w=w*(n-r+i)/i; return w; }
struct DivPlan { struct P{ int t,k; std::vector<int> tg; long double words, halves; }; std::vector<P> pairs; u64 total=0; long double words=0, halves=0; bool tooBig=false; };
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
    long double w=binomL(k-1,t-1);
    int t1=(t+1)/2, t2=t-t1; long double hv=0;                    // half-words read, upper bound
    for(int kp=t1;kp<=k-t2;kp++) hv+=binomL(kp-1,t1-1)+(t2? binomL(k-kp-1,t2-1):1);
    if(lt>120.0L || k>=120) pl.tooBig=true;
    pl.pairs.push_back({t,k,tg,w,hv}); pl.words+=w; pl.halves+=hv; }
  return pl; }
struct MitmRunner { int A,T,K,T1,M; u128 N; std::vector<std::vector<u128>> PW; std::vector<uint16_t> Q;
  struct E{ u128 v; uint32_t idx; }; std::vector<std::vector<E>> LB; std::vector<uint16_t> LW;   // left halves by k_P; their letters
  Run* R; std::atomic<bool>* stop; std::atomic<double>* prog; long double tot; u64 tick=0; bool over=false;
  static u128 addm(u128 x,u128 y,u128 n){ u128 s=x+y; return s>=n? s-n : s; }
  void left(int i,int d,u128 v){
    if(i==T1){ if(LW.size()/T1 >= 60000000ULL){ over=true; return; } uint32_t idx=(uint32_t)(LW.size()/T1);
      for(int u=0;u<T1;u++) LW.push_back(Q[u]); LB[d].push_back({v,idx}); R->u3++; return; }
    if(over) return;
    int lo=(i==0)?M:1, hi=(i==0)?M:M;
    for(int q=lo;q<=hi && d+q+(T-i-1)<=K;q++){ Q[i]=(uint16_t)q; u128 nv = (i+1<T)? addm(v,PW[i+1][d+q],N) : v;
      if(i==T-1 && d+q!=K) continue; left(i+1,d+q,nv); } }
  void right(int i,int d,u128 v,int kp){
    if(i==T){ if(d!=K) return; R->u3++; if(((++tick)&0xFFFF)==0){ if(stop->load(std::memory_order_relaxed)) return; prog->store((double)(R->u3/tot)); }
      u128 need = v==0? 0 : N-v; auto& B=LB[kp];
      auto it=std::lower_bound(B.begin(),B.end(),need,[](const E& e,u128 x){ return e.v<x; });
      for(;it!=B.end()&&it->v==need;++it){ std::vector<int> w(T); for(int u=0;u<T1;u++) w[u]=LW[(size_t)it->idx*T1+u]; for(int u=T1;u<T;u++) w[u]=Q[u];
        bool prim=true; for(int p=1;p<T&&prim;p++) if(T%p==0){ bool same=true; for(int u=0;u<T;u++) if(w[u]!=w[(u+p)%T]){ same=false; break; } if(same) prim=false; }
        if(prim) R->words.push_back(w); }
      return; }
    for(int q=1;q<=M && d+q+(T-i-1)<=K;q++){ if(i==T-1 && d+q!=K) continue; Q[i]=(uint16_t)q;
      u128 nv = (i+1<T)? addm(v,PW[i+1][d+q],N) : v; right(i+1,d+q,nv,kp); } }
  void pair(int t,int k,u128 D,long b){
    T=t; K=k; T1=(t+1)/2; u128 g=D, y=(u128)b; while(y){ u128 r=g%y; g=y; y=r; } N=D/g;
    PW.assign(t,std::vector<u128>(k+1,0));                       // PW[i][d] = a^{t-1-i} 2^d mod N
    for(int i=t-1;i>=0;i--){ u128 base = (i==t-1)? (1%N) : (PW[i+1][0]*(u128)A)%N; PW[i][0]=base; for(int d=1;d<=k;d++){ u128 x=PW[i][d-1]<<1; PW[i][d]= x>=N? x-N : x; } }
    Q.assign(t,0);
    for(M=1; M<=k-t+1 && !over; M++){ if(stop->load()) return;
      LB.assign(k+1,{}); LW.clear(); left(0,0,PW[0][0]);
      for(int kp=0;kp<=k;kp++){ auto& B=LB[kp]; if(B.empty()) continue; std::sort(B.begin(),B.end(),[](const E& x,const E& y){ return x.v<y.v; });
        if(T1==T){ if(kp==K){ u128 v0=0; (void)v0; for(auto& e:B) if(e.v==0){ std::vector<int> w(T); for(int u=0;u<T;u++) w[u]=LW[(size_t)e.idx*T1+u];
                bool prim=true; for(int p=1;p<T&&prim;p++) if(T%p==0){ bool same=true; for(int u=0;u<T;u++) if(w[u]!=w[(u+p)%T]){ same=false; break; } if(same) prim=false; }
                if(prim) R->words.push_back(w); } } continue; }
        right(T1,kp,0,kp); } }
    LB.clear(); LW.clear(); LW.shrink_to_fit(); }
};
inline void runDiv(const Params& p,Run& R,std::atomic<bool>* stop,std::atomic<double>* prog){
  DivPlan pl=divPlan(p,R.sg); R.u1=pl.total; R.u2=pl.pairs.size(); R.est=pl.halves;
  if(pl.tooBig){ R.err="a^t or 2^k > 2^120 in a kept pair"; return; }
  MitmRunner M; M.A=p.a; M.R=&R; M.stop=stop; M.prog=prog; M.tot=std::max<long double>(1,pl.halves);
  for(auto& P:pl.pairs){ if(stop->load()) return;
    u128 at=1; for(int i=0;i<P.t;i++) at*=(u128)p.a; u128 tk=((u128)1)<<P.k; u128 DD = R.sg>0? tk-at : at-tk;
    M.pair(P.t,P.k,DD,p.b); if(M.over){ R.err="more than 60 million left halves in one pair"; return; }
    prog->store((double)(R.u3/M.tot)); }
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
    if(gcdL((long)(x%(u64)a),a)!=1) continue; if(p.native && gcdL((long)(x%(u64)b),b)!=1) continue; R.u1++;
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
        if(p.native && f!=1) continue; Big mn=c.els[0]*f*Big(p.f0); auto it=cyc.find(mn);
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
