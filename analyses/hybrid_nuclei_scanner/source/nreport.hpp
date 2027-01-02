// nreport.hpp -- per-cycle structural report of the "effective nuclei scanner" (no_mm_effective_nuclei_gui_en,
// engine "reduced-seed-deep", ChatGPT conversation) rebuilt on top of the hybrid search hyb.c.
// Every formula below is the scanner's own (read from its bytecode), in exact big integers (boost cpp_int).
// h = 2, a and b odd, word Q = (q_1..q_t) read from the cycle minimum m, k = q_1+..+q_t, L = t + k.
//   D = 2^k - a^t,  Cbar(Q) = sum_j a^(t-1-j) 2^(S_j) (S_j = q_1+..+q_j, S_0 = 0),  C = b Cbar,  m D = C.
//   General-condition family  G_Q : 2^(q_t) m == b (mod a)      -> residue g_Q mod 2a (odd representative)
//   Local-consistency family  L_Q : m == rho_Q (mod 2^(k+1)),   rho_Q = a^(-t) (2^k - C) mod 2^(k+1)
//   Legal nucleus family      B_Q = G_Q cap L_Q = { m_Q + j a 2^(k+1) },  m_Q in 1..a 2^(k+1)
//   Denominator family        N = D / gcd(D,b) divides Cbar
//   C-defect                  E_Q = (C - D m_Q) / (a 2^(k+1));  cycle lock: E_Q in D Z_{>=0}
//   Channel of C in layer L   lower (C = b), upper (C = max over the layer, Q = (k-t+1,1,..,1)), else middle
// Also kept from the hybrid side: sign, Native/Inherited by the support beta = b / gcd(b, all elements).
#pragma once
#include <boost/multiprecision/cpp_int.hpp>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
using big = boost::multiprecision::cpp_int;
static inline big pw(long long x,long long e){ big r=1,b=x; while(e>0){ if(e&1) r*=b; b*=b; e>>=1; } return r; }
static inline big pmod(const big& x,const big& m){ big r=x%m; if(r<0) r+=m; return r; }   // Python % (m>0)
static inline big fdiv(const big& x,const big& m){ big q=x/m; if((x%m!=0)&&((x<0)!=(m<0))) q-=1; return q; } // Python //
static inline big gcdb(big x,big y){ if(x<0)x=-x; if(y<0)y=-y; while(y!=0){ big r=x%y; x=y; y=r; } return x; }
static inline big invmod(const big& a,const big& m){ big t=0,nt=1,r=m,nr=pmod(a,m); while(nr!=0){ big q=r/nr; big tt=t-q*nt; t=nt; nt=tt; big rr=r-q*nr; r=nr; nr=rr; } return pmod(t,m); }
static inline big powmod(big b,long long e,const big& m){ big r=1%m; b=pmod(b,m); while(e>0){ if(e&1) r=r*b%m; b=b*b%m; e>>=1; } return r; }
static inline std::string S(const big& x){ return x.str(); }
typedef std::vector<int> Word;
static inline big cbar(long long a,const Word& Q){ int t=Q.size(); big tot=0; long long s=0; for(int j=0;j<t;j++){ tot+=pw(a,t-1-j)*pw(2,s); s+=Q[j]; } return tot; }
static inline std::vector<Word> rotationsOf(const Word& Q){ std::vector<Word> R; for(size_t i=0;i<Q.size();i++){ Word w(Q.begin()+i,Q.end()); w.insert(w.end(),Q.begin(),Q.begin()+i); R.push_back(w);} return R; }
static inline int cyclicPeriod(const Word& Q){ int n=Q.size(); for(int d=1;d<=n;d++){ if(n%d) continue; bool ok=true; for(int i=0;i<n;i++) if(Q[i]!=Q[(i+d)%n]){ ok=false; break; } if(ok) return d; } return n; }
struct FamilyTable{ long long period=1; std::vector<big> res; };
static inline FamilyTable familyTable(long long a,long long b){ FamilyTable T; if(a==1){ T.res={1}; return T; }
  big inv2=invmod(2,a), start=pmod(b,a); std::map<big,long long> seen; big x=start; long long st=0; while(!seen.count(x)){ seen[x]=st; x=x*inv2%a; st++; } T.period=st-seen[x];
  x=start; for(long long i=0;i<T.period;i++){ big g= (x%2==1)? x : x+a; T.res.push_back(pmod(g,2*a)); x=x*inv2%a; } return T; }
static inline big layerMaxC(long long a,long long b,int L){ big best=-1; for(int t=1;t<=L/2;t++){ int k=L-t; if(k<t) continue; Word Q(t,1); Q[0]=k-t+1; big v=b*cbar(a,Q); if(v>best) best=v; } return best; }
struct Report{
  int sign=1,t=0,k=0,L=0; Word Q; big D,N,Cbar,C,Cmod_a,Cmod_2a,Cfam,gq,rho,mQ,step,E,mstar,u; bool hasFam=false,hasN=false,hasMstar=false,denomPass=false,lockPass=false,execOk=false,hasU=false;
  int qtail=0; std::string channel,Estatus="not_evaluated",status; std::vector<big> rot; big effSeed; Word effRot,neck,root; bool powerWord=false;
  big minEl,maxEl,beta; bool native=false,isCycle=false; std::vector<big> els; };
static inline std::string wordStr(const Word& w){ std::string s; for(size_t i=0;i<w.size();i++){ if(i) s+=","; s+=std::to_string(w[i]); } return s; }
static inline std::string actualWord(const Word& w){ std::string s; for(int q:w){ s+="M"; for(int i=0;i<q;i++) s+="D"; } return s; }
// run the word on n (actual M/D steps): returns true if every step is legal and n returns to itself
static inline bool execWord(long long a,long long b,const Word& Q,big n){ big x=n; for(int q:Q){ if(x%2==0) return false; x=a*x+b; for(int i=0;i<q;i++){ if(x%2!=0) return false; x/=2; } } return x==n; }
// sign s=+1: n>0 cycle of a n + b.  s=-1: n<0, word read from the smallest |n| (same letters as x=|n| under (a x - b)/2^v).
// D, Cbar, C = b Cbar always use the true b, so n D = b C holds with n<0; min_abs/max_abs are values of |n|.
static inline Report makeReport(long long a,long long b,int s,const Word& Q,const FamilyTable& T){
  Report R; R.sign=s; R.Q=Q; R.t=Q.size(); for(int q:Q) R.k+=q; R.L=R.t+R.k; int t=R.t,k=R.k;
  R.D=pw(2,k)-pw(a,t); R.Cbar=cbar(a,Q); R.C=b*R.Cbar; big C=R.C,D=R.D;
  big up=layerMaxC(a,b,R.L); R.channel = (C==b)? "lower" : (C==up? "upper":"middle");
  R.Cmod_a=pmod(C,a); R.Cmod_2a=pmod(C,2*a); R.qtail=Q.back(); R.Cfam = a>1? pmod(b*powmod(2,k-Q.back(),a),a) : big(0);
  // elements (exact): m = s*bC/D ; the hybrid word of |n| for s=-1 is the word of n under a n + b (same letters)
  long long bs=s*b; big Cs=s*C;  // s=-1: x=|n| runs under (a x - b)/2^v, i.e. a x + bs
  if(D!=0 && pmod(Cs,D)==0 && execWord(a,bs,Q,Cs/D)){ R.isCycle=true; big m=Cs/D; big x=m, g=b; big mx=m, mn=m; for(int q:Q){ R.els.push_back(x); g=gcdb(g,x); x=(a*x+bs)/pw(2,q); if(x>mx) mx=x; if(x<mn) mn=x; } R.maxEl=mx; R.minEl=mn; R.beta=b/g; if(R.beta<0) R.beta=-R.beta; R.native=(g==1); }
  if(D>0){
    big mod=pw(2,k+1); big inv_at=invmod(pw(a,t),mod); R.rho=pmod(inv_at*pmod(pw(2,k)-C,mod),mod);
    R.gq=T.res[(long long)(R.qtail%T.period)];
    // CRT of rho mod 2^(k+1) and g_Q mod 2a (both odd): modulus a 2^(k+1)
    big m1=mod, m2=2*a, g=gcdb(m1,m2), m1g=m1/g, m2g=m2/g; big x=pmod(((R.gq-R.rho)/g)*invmod(m1g,m2g),m2g); big r=pmod(R.rho+m1*x,m1*m2g);
    R.step=a*mod; R.mQ = (pmod(r,R.step)==0)? R.step : pmod(r,R.step); R.hasFam=true;
    big diff=C-D*R.mQ; if(pmod(diff,R.step)!=0) R.Estatus="nonintegral_C_defect_internal_error";
    else { R.E=fdiv(diff,R.step); if(R.E<0) R.Estatus="below_legal_family"; else if(R.E==0) R.Estatus="first_legal_nucleus_hit"; else if(pmod(R.E,D)==0) R.Estatus="higher_family_cycle_phase"; else R.Estatus="wrong_cycle_phase"; }
    big gD=gcdb(D,b); R.N=D/gD; R.hasN=true; R.denomPass = (R.N==1) || (pmod(R.Cbar,R.N)==0);
    if(pmod(C,D)==0){ R.mstar=C/D; R.hasMstar=true; }
    if(R.hasMstar && R.mstar>=R.mQ && pmod(R.mstar-R.mQ,R.step)==0){ R.u=(R.mstar-R.mQ)/R.step; R.hasU=true; R.lockPass=true; R.execOk=execWord(a,b,Q,R.mstar);
      auto rots=rotationsOf(Q); bool ok=true; for(auto& w:rots){ big c=b*cbar(a,w); if(pmod(c,D)!=0){ ok=false; break; } R.rot.push_back(c/D); } if(!ok) R.rot.clear();
      if(!R.rot.empty()){ size_t i=std::min_element(R.rot.begin(),R.rot.end())-R.rot.begin(); R.effSeed=R.rot[i]; R.effRot=rots[i]; } }
  } else { big gD=gcdb(D,b); R.N=(D<0?-D:D)/gD; R.hasN=true; R.denomPass=(R.N==1)||(pmod(R.Cbar,R.N)==0); R.Estatus="not_evaluated"; }
  auto rots=rotationsOf(Q); R.neck=*std::min_element(rots.begin(),rots.end()); int p=cyclicPeriod(Q); R.root=Word(Q.begin(),Q.begin()+p); R.powerWord=p<(int)Q.size();
  if(D<=0) R.status="D_nonpositive"; else if(!R.denomPass) R.status="denominator_family_failure";
  else if(!R.lockPass){ if(R.Estatus=="below_legal_family") R.status="below_legal_family"; else if(R.Estatus=="wrong_cycle_phase") R.status="cycle_value_not_in_legal_family"; else if(!R.hasMstar) R.status="nonintegral_cycle_value"; else R.status="lock_failure"; }
  else if(!R.execOk) R.status="lock_pass_but_execution_failed"; else if(R.powerWord) R.status="inherited_cycle"; else R.status="primitive_birth";
  return R; }
static inline std::string csvHeader(){ return "a,b,sign,min_abs,max_abs,t,k,L,word_from_min,actual_word,D,N,Cbar,C,channel,C_mod_a,C_mod_2a,C_family_residue_mod_a,q_tail,general_residue_gQ,rho_Q,m_Q,family_step,E_Q,E_status,denominator_pass,m_star,lock_pass,u,execution_ok,effective_seed,effective_rotation,cyclic_necklace,status,beta,native\n"; }
static inline std::string csvRow(long long a,long long b,const Report& R){ auto o=[](bool h,const big& x){ return h? S(x):std::string(""); };
  std::string s=std::to_string(a)+","+std::to_string(b)+","+std::to_string(R.sign)+","+o(R.isCycle,R.minEl)+","+o(R.isCycle,R.maxEl)+","+std::to_string(R.t)+","+std::to_string(R.k)+","+std::to_string(R.L)+",\""+wordStr(R.Q)+"\","+actualWord(R.Q)+","+S(R.D)+","+S(R.N)+","+S(R.Cbar)+","+S(R.C)+","+R.channel+","+S(R.Cmod_a)+","+S(R.Cmod_2a)+","+S(R.Cfam)+","+std::to_string(R.qtail)+","
   +o(R.hasFam,R.gq)+","+o(R.hasFam,R.rho)+","+o(R.hasFam,R.mQ)+","+o(R.hasFam,R.step)+","+o(R.hasFam&&R.Estatus!="nonintegral_C_defect_internal_error",R.E)+","+R.Estatus+","+(R.denomPass?"1":"0")+","+o(R.hasMstar,R.mstar)+","+(R.lockPass?"1":"0")+","+o(R.hasU,R.u)+","+(R.lockPass?(R.execOk?"1":"0"):"")+","
   +(R.rot.empty()?"":S(R.effSeed))+",\""+(R.rot.empty()?"":wordStr(R.effRot))+"\",\""+wordStr(R.neck)+"\","+R.status+","+o(R.isCycle,R.beta)+","+(R.isCycle?(R.native?"1":"0"):"")+"\n"; return s; }
