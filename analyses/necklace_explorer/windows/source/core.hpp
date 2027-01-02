// core.hpp -- necklace (rotation-compressed) cycle search for T(n) = (a n + b) / 2^v, multi-threaded.
// Same method as neck.c: only Lyndon words of t letters with sum k are generated (FKM recursion),
// C is carried modulo M. Arithmetic is exact: 64-bit, then 128-bit, then big integers as M grows.
#pragma once
#include <boost/multiprecision/cpp_int.hpp>
#include <atomic>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <functional>
#include <mutex>
#include <numeric>
#include <string>
#include <thread>
#include <vector>
typedef boost::multiprecision::cpp_int Big;
typedef unsigned long long u64;
typedef unsigned __int128 u128;

struct Params { int a=3, b1=5, b2=5, L=44, sign=0; bool census() const { return b2>b1; } };
struct Cycle { std::vector<int> q; std::vector<Big> els; Big D, C, beta; int t, k, sg; bool comp; }; // els in a n + beta
struct Row { const Cycle* c; int b; Big f, min; };

inline Big babs(const Big& x){ return x<0 ? Big(-x) : x; }
inline void wordDC(const std::vector<int>& q,int a,Big& D,Big& C){
  C=0; Big A=1; int d=0; for(int x:q){ C=C*a+(Big(1)<<d); d+=x; A*=a; } D=(Big(1)<<d)-A; }

// some rotation splits into >=2 contiguous blocks, each with smaller support
inline bool composite(const std::vector<int>& q,int a,const Big& B){
  int t=q.size(); if(t<2) return false; std::vector<std::vector<char>> sm(t,std::vector<char>(t,0));
  for(int i=0;i<t;i++){ Big C=0,A=1; int d=0;
    for(int n=1;n<t;n++){ int x=q[(i+n-1)%t]; C=C*a+(Big(1)<<d); d+=x; A*=a; Big D=babs((Big(1)<<d)-A); sm[i][n]= D/gcd(D,C)<B; } }
  for(int s=0;s<t;s++){ std::vector<char> ok(t+1,0); ok[0]=1;
    for(int j=1;j<=t;j++) for(int i=(j==t);i<j;i++) if(ok[i]&&sm[(s+i)%t][j-i]){ ok[j]=1; break; }
    if(ok[t]) return true; }
  return false; }

inline Cycle makeCycle(const std::vector<int>& q,int a){
  Cycle c; Big D,C; wordDC(q,a,D,C); c.beta=babs(D)/gcd(babs(D),C); Big x=c.beta*C/D; std::vector<Big> e;
  for(int v:q){ e.push_back(x); x=(x*a+c.beta)/(Big(1)<<v); }
  if(x!=e[0]) throw std::runtime_error("orbit does not close");
  size_t m=0; for(size_t i=1;i<e.size();i++) if(babs(e[i])<babs(e[m])) m=i;
  c.q=q; std::rotate(c.q.begin(),c.q.begin()+m,c.q.end()); std::rotate(e.begin(),e.begin()+m,e.end());
  c.els=e; wordDC(c.q,a,c.D,c.C); c.t=q.size(); c.k=std::accumulate(q.begin(),q.end(),0); c.sg=D>0?1:-1; c.comp=composite(c.q,a,c.beta); return c; }

// number of primitive necklaces with t letters and sum k
inline double neckCount(int t,int k){
  auto C=[](int n,int r){ double c=1; for(int i=1;i<=r;i++) c=c*(n-r+i)/i; return c; };
  auto mu=[](int n){ int m=1; for(int p=2;p*p<=n;p++) if(n%p==0){ n/=p; if(n%p==0) return 0; m=-m; } return n>1?-m:m; };
  double s=0; int g=std::gcd(t,k); for(int d=1;d<=g;d++) if(g%d==0) s+=mu(d)*C(k/d-1,t/d-1); return s/t; }

template<class T> struct Mod { T M; int a;                       // exact (C*a + p) mod M
  void set(const Big& m,int a_){ M=(T)m; a=a_; } T step(const T& C,const T& p) const { return (C*a+p)%M; } };
template<> struct Mod<u64> { u64 M; int a; double inv;           // quotient <= a, so a double estimate is off by at most 1
  void set(const Big& m,int a_){ M=(u64)m; a=a_; inv=1.0/(double)M; }
  u64 step(u64 C,u64 p) const { u64 x=C*a+p; long long r=(long long)(x-(u64)((double)x*inv)*M); if(r<0) r+=M; else if((u64)r>=M) r-=M; return r; } };

struct Search {
  Params p; std::vector<Cycle*> found; std::mutex mx; std::atomic<bool> stop{false}; std::atomic<int> alive{0};
  std::atomic<u64> work{0}; double total=0; std::string error;
  struct Task { int t,k,pos,per,sum; std::vector<int> pre; };
  std::vector<Task> tasks; std::vector<std::atomic<int>> left; std::atomic<size_t> next{0}; std::vector<std::thread> th;
  std::chrono::steady_clock::time_point t0; std::atomic<double> seconds{0};
  ~Search(){ stop=true; join(); for(auto c:found) delete c; }
  void join(){ for(auto& x:th) if(x.joinable()) x.join(); }

  static bool keep(const Params& p,int t,int k){ double e=k-t*std::log2((double)p.a); return !p.sign || (e>0?1:-1)==p.sign; }
  static double count(const Params& p){ double s=0; for(int L=2;L<=p.L;L++) for(int t=1;2*t<=L;t++) if(keep(p,t,L-t)) s+=neckCount(t,L-t); return s; }

  void split(int t,int k,int pos,int per,int sum,std::vector<int>& Q,int depth){
    if(pos==depth){ tasks.push_back({t,k,pos,per,sum,std::vector<int>(Q.begin(),Q.begin()+pos)}); return; }
    int r=t-pos,lo=pos?Q[pos-per]:1,mx=pos?k-sum-(r-1)*Q[0]:k/r;
    for(int j=lo;j<=mx;j++){ Q[pos]=j; split(t,k,pos+1,(j==lo&&pos)?per:pos+1,sum+j,Q,depth); } }

  template<class T> struct Gen { Search& S; int t,k; int Q[256]; Mod<T> m; std::vector<T> P,mods; std::vector<u64> iv,mxq; u64 n=0;
    void leaf(const T& x){
      if(!(++n&262143)) S.work+=262144;
      bool h=false;
      if constexpr(std::is_same<T,u64>::value){ for(size_t i=0;i<iv.size();i++) if(x*iv[i]<=mxq[i]){ h=true; break; } }
      else for(auto& d:mods) if(x%d==0){ h=true; break; }
      if(h){ Cycle* c=new Cycle(makeCycle(std::vector<int>(Q,Q+t),S.p.a)); 
        std::lock_guard<std::mutex> g(S.mx); S.found.push_back(c); } }
    void gen(int pos,int per,int sum,const T& C){
      int r=t-pos,lo=pos?Q[pos-per]:1; T x=m.step(C,P[sum]);
      if(r==1){ int j=k-sum; if(j<lo||(pos&&j==lo&&per!=t)) return; Q[pos]=j; leaf(x); return; }
      if(S.stop.load(std::memory_order_relaxed)) return;
      int mx=pos?k-sum-(r-1)*Q[0]:k/r;
      for(int j=lo;j<=mx;j++){ Q[pos]=j; gen(pos+1,(j==lo&&pos)?per:pos+1,sum+j,x); } } };

  template<class T> void runTask(const Task& w,const Big& M,const std::vector<Big>& mods){
    Gen<T> g{*this,w.t,w.k}; g.m.set(M,p.a); for(int d=0;d<=w.k;d++) g.P.push_back((T)((Big(1)<<d)%M));
    for(auto& b:mods){ g.mods.push_back((T)b);
      if constexpr(std::is_same<T,u64>::value){ u64 o=(u64)b,i=o; for(int s=0;s<6;s++) i*=2-o*i; g.iv.push_back(i); g.mxq.push_back(~0ull/o); } } // odd-divisor test
    T C=0; int s=0; for(int i=0;i<w.pos;i++){ g.Q[i]=w.pre[i]; C=g.m.step(C,g.P[s]); s+=w.pre[i]; }
    g.gen(w.pos,w.per,w.sum,C); work+=g.n&262143; }

  void one(const Task& w){
    Big A=1; for(int i=0;i<w.t;i++) A*=p.a; Big D=babs((Big(1)<<w.k)-A),M=D; std::vector<Big> mods;
    if(p.census()){ for(int s=1;s<=p.b2;s+=2) if(D%s==0) mods.push_back(D/s); }
    else { M=D/gcd(D,Big(p.b1)); mods.push_back(M); }
    Big top=M*(p.a+1); if(top<(Big(1)<<62)) runTask<u64>(w,M,mods); else if(top<(Big(1)<<127)) runTask<u128>(w,M,mods); else runTask<Big>(w,M,mods); }

  void start(int threads=0){
    t0=std::chrono::steady_clock::now(); left=std::vector<std::atomic<int>>(p.L+1);
    for(int L=2;L<=p.L;L++){ size_t s=tasks.size(); std::vector<int> Q(256);
      for(int t=1;2*t<=L;t++){ int k=L-t; if(!keep(p,t,k)) continue; double n=neckCount(t,k); total+=n;
        if(n>2e6&&t>8) split(t,k,0,1,0,Q,7); else tasks.push_back({t,k,0,1,0,{}}); }
      left[L]=(int)(tasks.size()-s); }
    int N=threads?threads:std::max(1u,std::thread::hardware_concurrency()); alive=N;
    for(int i=0;i<N;i++) th.emplace_back([this]{
      try{ size_t i; while(!stop&&(i=next++)<tasks.size()){ one(tasks[i]); if(!stop) left[tasks[i].t+tasks[i].k]--; } }
      catch(std::exception& e){ std::lock_guard<std::mutex> g(mx); error=e.what(); stop=true; }
      double s=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count(); if(alive.fetch_sub(1)==1) seconds=s; }); }
  // every layer up to this one is complete
  int complete(){ int L=1; while(L<p.L&&left[L+1]==0) L++; return L; }

  std::vector<Row> rows(bool nativeOnly=false){
    std::lock_guard<std::mutex> g(mx); std::vector<Row> R;
    for(int b=p.b1;b<=p.b2;b+=2) for(auto c:found) if(Big(b)%c->beta==0){ Big f=Big(b)/c->beta; if(nativeOnly&&f!=1) continue; R.push_back({c,b,f,c->els[0]*f}); }
    std::sort(R.begin(),R.end(),[](const Row& x,const Row& y){ if(x.b!=y.b) return x.b<y.b; if(x.c->sg!=y.c->sg) return x.c->sg>y.c->sg;
      int l=x.c->t+x.c->k,m=y.c->t+y.c->k; if(l!=m) return l<m; return babs(x.min)<babs(y.min); });
    return R; }
};
inline std::string wordStr(const std::vector<int>& q){ std::string s; for(int x:q){ if(s.size()) s+=' '; s+=std::to_string(x); } return s; }
inline std::string csv(const Params& p,const std::vector<Row>& R){
  std::string s="a,b,sign,min,t,k,L,beta,cls,scale,block,D,C,word_from_min\n"; auto n=[](int x){ return std::to_string(x)+","; };
  for(auto& r:R){ auto& c=*r.c; s+=n(p.a)+n(r.b)+n(c.sg)+r.min.str()+","+n(c.t)+n(c.k)+n(c.t+c.k)+c.beta.str()+","+(r.f==1?"Native,":"Inherited,")+r.f.str()+","+(c.comp?"Composite,":"Atomic,")+c.D.str()+","+c.C.str()+","+wordStr(c.q)+"\n"; }
  return s; }
inline const wchar_t* problem(const Params& p){
  if(p.a<3||p.a>9999||p.a%2==0) return L"اكتب a عددًا فرديًا من 3 إلى 9999.";
  if(p.b1<1||p.b1>999999||p.b1%2==0) return L"اكتب b عددًا فرديًا موجبًا لا يزيد على 999999. للنظام an−b اختر الدورات السالبة.";
  if(p.b2<p.b1||p.b2%2==0||(p.census()&&p.b2>9999)) return L"اكتب نهاية المدى عددًا فرديًا لا يقل عن بدايته ولا يزيد على 9999.";
  if(p.L<2||p.L>80) return L"اكتب أقصى L من 2 إلى 80.";
  return nullptr; }
