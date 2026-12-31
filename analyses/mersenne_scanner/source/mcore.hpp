// mcore.hpp -- Mersenne peak tracer core (portable C++17). a = 2^r - 1, h = 2, b odd.
// PROVED (analyses/mersenne_pure/mersenne_all_tools.md):
//   a(b + 2^r u) + b = 2^r (a u + b);  T(n) < n  =>  n == b (mod 2^r)   (positive side)
//   negative side (x = |n|, map (a x - b)/2^q):  T(x) < x  =>  x == -b (mod 2^r)  or  x < b/(2^(r-1)-1)
// So every cycle maximum lies in one class mod 2^r (plus, on the negative side, a short list of small x).
// Walking from a candidate maximum M while values stay <= M always terminates: the list of cycles with
// maximum <= B is complete at EVERY layer.
#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <unordered_set>
#include <atomic>
#include <algorithm>
#include <cmath>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static inline u64 gcdu(u64 x,u64 y){ while(y){ u64 t=x%y; x=y; y=t; } return x; }
struct MCycle{ long b0; int sign; u64 min,max; int t,k; std::vector<int> word; std::vector<u64> els; u64 beta,f; bool byPeak=false,byHyb=false; };
inline int mersR(long a){ int r=0; while(r<62 && ((1LL<<r)-1)<a) r++; return ((1LL<<r)-1)==a? r : -1; }
// reduction to the pure system: b odd required; common factor g of a,b removed (Cycles(a,b) = g * Cycles(a,b/g))
struct Pure{ long a,b0,b; long scale; bool ok; std::string why; };
inline Pure purify(long a,long b0){ Pure p{a,b0,b0,1,true,""};
  if(mersR(a)<2){ p.ok=false; p.why="a is not 2^r-1 with r>=2"; return p; }
  if(b0<=0||b0%2==0){ p.ok=false; p.why="b must be odd and positive (h=2, No-MM)"; return p; }
  long g; while((g=(long)gcdu(a,p.b))>1){ p.b/=g; p.scale*=g; } return p; }
// letters and elements of the cycle through x (sign s), x = |n|
inline bool stepS(long a,long b,int s,u64 x,u64& y,int& q){ u128 v; if(s>0) v=(u128)a*x+b; else { u128 ax=(u128)a*x; if(ax<=(u128)b) return false; v=ax-b; }
  q=0; while(!(v&1)){ v>>=1; q++; } if(v>~(u64)0) return false; y=(u64)v; return true; }
inline MCycle buildCycle(long a,long b,int s,u64 any,long b0,long scale){ MCycle c; c.b0=b0; c.sign=s; u64 x=any,mn=any,mx=any;
  do{ u64 y; int q; stepS(a,b,s,x,y,q); x=y; mn=std::min(mn,x); mx=std::max(mx,x); }while(x!=any);
  c.min=mn; c.max=mx; c.t=0; c.k=0; x=mn; u64 g=(u64)b;
  do{ u64 y; int q; stepS(a,b,s,x,y,q); c.word.push_back(q); c.els.push_back(x); g=gcdu(g,x); c.k+=q; c.t++; x=y; }while(x!=mn);
  c.beta=(u64)b/g; c.f=g;   // beta = b / gcd(b, all elements)  (support of the word; native iff f = 1)
  if(scale!=1){ for(auto& e:c.els) e*=scale; c.min*=scale; c.max*=scale; c.f*=scale; }
  return c; }
struct PeakRun{ long a,b,b0,scale; int r,s; u64 B; std::atomic<double>* prog=nullptr; std::atomic<bool>* stop=nullptr;
  u64 starts=0,steps=0; bool stopped=false; std::vector<MCycle> out;
  void run(){ std::unordered_set<u64> known; u64 mod=1ULL<<r;
    // candidate maxima: class b (s=+1) or -b (s=-1) mod 2^r; negative side also every odd x < b/(2^(r-1)-1)
    std::vector<u64> small; if(s<0){ long double lim=(r>=2)? (long double)b/((long double)(1ULL<<(r-1))-1) : 0; for(u64 x=1;(long double)x<=lim+1 && x<=B;x+=2) small.push_back(x); }
    u64 c0 = s>0? (u64)(b%mod) : (u64)((mod-(u64)(b%mod))%mod); if(c0==0) c0=mod;
    auto tryM=[&](u64 M){ if(!(M&1) || M%(u64)a==0) return; starts++; u64 x=M;
      for(;;){ u64 y; int q; steps++; if(!stepS(a,b,s,x,y,q)) return; if(y>M) return; x=y; if(x==M) break; if(known.count(x)) return; }
      MCycle c=buildCycle(a,b,s,M,b0,scale); c.byPeak=true; u64 y=M; do{ known.insert(y); int q; u64 z; stepS(a,b,s,y,z,q); y=z; }while(y!=M); out.push_back(c); };
    // ascending order of M over both lists (needed for the 'known cycle' shortcut)
    size_t i=0; u64 M=c0; u64 last=0;
    while(true){ if(stop&&*stop){ stopped=true; return; }
      u64 next; bool fromSmall; if(i<small.size() && (M>B || small[i]<M)){ next=small[i]; fromSmall=true; } else if(M<=B){ next=M; fromSmall=false; } else break;
      if(fromSmall) i++; else M+=mod;
      if(next==last) continue; last=next; tryM(next);
      if(prog && (starts&0xFFFFF)==0) *prog=(double)next/(double)B; }
    if(prog) *prog=1.0; }
};
// saw-knot case 2 (all elements > B, positive side): first t with frac(t*lam) < t*log2(1+b/(aB)), k = r t - floor(t lam)
inline long firstCase2T(long a,long b,u64 B,long tmax){ long double lam=log2l(1.0L+1.0L/a), eps=log2l(1.0L+(long double)b/((long double)a*(long double)B));
  for(long t=1;t<=tmax;t++){ long double x=t*lam; long double fr=x-floorl(x); if(fr < t*eps) return t; } return -1; }
inline std::string wordStr(const std::vector<int>& w){ std::string s; for(size_t i=0;i<w.size();i++){ if(i) s+=","; s+=std::to_string(w[i]); } return s; }
