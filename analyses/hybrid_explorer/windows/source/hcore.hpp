// hcore.hpp -- labels (Big integers, from the necklace app) + threads around hengine.hpp.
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

inline std::string wordStr(const std::vector<int>& q){ std::string s; for(int x:q){ if(s.size()) s+=' '; s+=std::to_string(x); } return s; }
inline std::string csv(const Params& p,const std::vector<Row>& R){
  std::string s="a,b,sign,min,t,k,L,beta,cls,scale,block,D,C,word_from_min\n"; auto n=[](int x){ return std::to_string(x)+","; };
  for(auto& r:R){ auto& c=*r.c; s+=n(p.a)+n(r.b)+n(c.sg)+r.min.str()+","+n(c.t)+n(c.k)+n(c.t+c.k)+c.beta.str()+","+(r.f==1?"Native,":"Inherited,")+r.f.str()+","+(c.comp?"Composite,":"Atomic,")+c.D.str()+","+c.C.str()+","+wordStr(c.q)+"\n"; }
  return s; }

inline const wchar_t* problem(const Params& p){
  if(p.a<3||p.a>99||p.a%2==0) return L"اكتب a عددًا فرديًا من 3 إلى 99.";
  if(p.b1<1||p.b1>99999||p.b1%2==0) return L"اكتب b عددًا فرديًا موجبًا لا يزيد على 99999. للنظام an−b اختر الدورات السالبة.";
  if(p.b2<p.b1||p.b2%2==0||p.b2>99999) return L"اكتب نهاية المدى عددًا فرديًا لا يقل عن بدايته ولا يزيد على 99999.";
  if(p.L<2||p.L>20000) return L"اكتب أقصى L من 2 إلى 20000.";
  return nullptr; }

struct Search {
  Params p; std::atomic<bool> stop{false}; std::atomic<int> alive{0}; std::string error; double seconds=0;
  std::chrono::steady_clock::time_point t0; std::vector<std::thread> th; std::mutex mx;
  std::map<std::vector<int>,Cycle*> words; std::vector<Engine*> eng; std::vector<std::pair<int,Cycle*>> found;   // (b, cycle)
  ~Search(){ stop=true; join(); for(auto& w:words) delete w.second; for(auto e:eng) delete e; }
  double progress(){ if(eng.empty()) return 0; double s=0; for(auto e:eng) s+=e->PROG.load(); return std::min(1.0,s/eng.size()); }
  void add(long b,const int* q,int t){ std::vector<int> v(q,q+t); std::lock_guard<std::mutex> g(mx);
    auto it=words.find(v); Cycle* c; if(it==words.end()){ try{ c=new Cycle(makeCycle(v,p.a)); }catch(std::exception& e){ error=e.what(); return; } words[v]=c; } else c=it->second;
    found.push_back({(int)b,c}); }
  void start(){ t0=std::chrono::steady_clock::now(); std::vector<int> sg; if(p.sign>=0) sg.push_back(1); if(p.sign<=0) sg.push_back(-1);
    alive=(int)sg.size();
    for(size_t j=0;j<sg.size();j++) eng.push_back(new Engine);
    for(size_t j=0;j<sg.size();j++) th.emplace_back([this,s=sg[j],e=eng[j]]{ e->EMITCB=[this](long b,const int* q,int t){ add(b,q,t); };
      e->run(p.a,p.b1,p.b2,s,p.L,0,&stop);
      { std::lock_guard<std::mutex> g(mx); if(e->ERR.size()&&error.empty()) error=e->ERR; }
      seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count(); alive--; }); }
  void join(){ for(auto& t:th) if(t.joinable()) t.join(); th.clear(); }
  size_t count(){ std::lock_guard<std::mutex> g(mx); return found.size(); }
  std::vector<Row> rows(bool nativeOnly=false){ std::lock_guard<std::mutex> g(mx); std::vector<Row> R;
    for(auto& f:found){ Big ff=Big(f.first)/f.second->beta; if(nativeOnly&&ff!=1) continue; R.push_back({f.second,f.first,ff,f.second->els[0]*ff}); }
    std::sort(R.begin(),R.end(),[](const Row& x,const Row& y){ if(x.b!=y.b) return x.b<y.b; if(x.c->sg!=y.c->sg) return x.c->sg>y.c->sg;
      int l=x.c->t+x.c->k,m=y.c->t+y.c->k; if(l!=m) return l<m; return babs(x.min)<babs(y.min); });
    return R; }
};
