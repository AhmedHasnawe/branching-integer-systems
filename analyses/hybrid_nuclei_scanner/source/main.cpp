// main.cpp -- "الماسح الهجين للأنوية" (HybridNucleiScanner): Windows window (Arabic).
// Search: hybrid tree hyb.c (complete for L <= Lmax, both signs, native and inherited, many b in one tree),
//         run as a child process of this exe ("--hyb ...").
// Report: for every cycle found, the full per-word report of the effective nuclei scanner (nreport.hpp):
//         families G_Q, L_Q, B_Q, denominator N, C-defect E_Q, cycle lock, channel of C, rotations, status.
// Also: analyse one word Q typed by hand in the current system (the nuclei scanner's certifier).
// Command line: HybridNucleiScanner.exe --cli a b_lo b_hi sign(0 both,1,-1) Lmax native(0/1) out.csv
#ifndef UNICODE
#define UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <io.h>
#include <fcntl.h>
#include <cstdio>
#include <thread>
#include <mutex>
#include <atomic>
#include <map>
#include <memory>
#include <sstream>
#include "nreport.hpp"
extern "C" int hyb_main(int,char**);
using std::wstring; using std::string; typedef unsigned long long u64;
enum{ IA=100,IBLO,IBHI,ISG,IKIND,IL,IGO,IBAR,IST,ICYC,IVER,ISAVE,ITXT,IDET,IWORD,IANAL };
static HWND W,H[200],lab[10]; static HFONT F,FM; static int dpi=96; static HINSTANCE HI;
static const wchar_t* TITLE=L"الماسح الهجين للأنوية: سرعة الهجين مع تقرير ماسح الأنوية";
static int px(int x){ return MulDiv(x,dpi,96); }
static wstring w(const string& s){ return wstring(s.begin(),s.end()); }
static wstring ltr(const wstring& s){ return L"\u202A"+s+L"\u202C"; }
static wstring num(const string& s0){ string s=s0; bool neg=!s.empty()&&s[0]=='-'; if(neg) s=s.substr(1); for(int i=(int)s.size()-3;i>0;i-=3) s.insert(i,","); return ltr(w((neg?"-":"")+s)); }
static long gcdl(long x,long y){ while(y){ long t=x%y; x=y; y=t; } return x<0?-x:x; }

struct Cyc{ long b0,b,scale; Report R; };
struct Job{ long a; long blo,bhi; int sign; bool native; int L; std::atomic<double> prog{0}; std::atomic<bool> stop{false}, done{false};
  std::mutex mx; std::map<string,Cyc> cyc; wstring stage; string err; double sec=0; int systems=0,skipped=0; HANDLE child=0; std::thread th; };
static std::unique_ptr<Job> J; static bool running=false, autoRun=false; static std::vector<const Cyc*> CR;

// purity (h = 2): a and b odd; a common factor g of a and b is removed: Cycles(a,b) = g x Cycles(a,b/g)
struct Pure{ long b; long scale; bool ok; };
static Pure purify(long a,long b0){ Pure p{b0,1,true}; if(a%2==0||b0%2==0||b0<=0){ p.ok=false; return p; } long g; while((g=gcdl(a,p.b))>1){ p.b/=g; p.scale*=g; } return p; }
static string key(long b0,int s,const Word& q){ return std::to_string(b0)+"|"+std::to_string(s)+"|"+wordStr(q); }
static bool runChild(Job& j,const wchar_t* args,string& out){ wchar_t me[MAX_PATH]; GetModuleFileNameW(0,me,MAX_PATH); wchar_t cmd[1200]; swprintf(cmd,1200,L"\"%ls\" --hyb %ls",me,args);
  SECURITY_ATTRIBUTES sa{sizeof sa,0,TRUE}; HANDLE rd,wr; CreatePipe(&rd,&wr,&sa,0); SetHandleInformation(rd,HANDLE_FLAG_INHERIT,0);
  STARTUPINFOW si{sizeof si}; si.dwFlags=STARTF_USESTDHANDLES; si.hStdOutput=wr; si.hStdError=GetStdHandle(STD_ERROR_HANDLE); si.hStdInput=0;
  PROCESS_INFORMATION pi{}; if(!CreateProcessW(0,cmd,0,0,TRUE,CREATE_NO_WINDOW,0,0,&si,&pi)){ CloseHandle(rd); CloseHandle(wr); j.err="cannot start the hybrid search"; return false; }
  CloseHandle(wr); j.child=pi.hProcess; char tmp[65536]; DWORD n; while(ReadFile(rd,tmp,sizeof tmp,&n,0)&&n) out.append(tmp,n);
  WaitForSingleObject(pi.hProcess,INFINITE); DWORD code=0; GetExitCodeProcess(pi.hProcess,&code); CloseHandle(pi.hProcess); CloseHandle(pi.hThread); CloseHandle(rd); j.child=0;
  if(code!=0&&!j.stop) j.err="hybrid search stopped with code "+std::to_string(code); return code==0; }
static void work(Job* jp){ Job& j=*jp; DWORD t0=GetTickCount();
  std::map<long,std::vector<long>> red; for(long b0=j.blo;b0<=j.bhi;b0+=2){ Pure p=purify(j.a,b0); if(!p.ok){ j.skipped++; continue; } if(j.native&&p.scale!=1) continue; red[p.b].push_back(b0); j.systems++; }
  std::vector<std::pair<long,long>> ranges; if(red.size()>8) ranges.push_back({red.begin()->first,red.rbegin()->first}); else for(auto& kv:red) ranges.push_back({kv.first,kv.first});
  std::map<long,FamilyTable> TT; int nsg=j.sign==0?2:1; double total=(double)ranges.size()*nsg, doneU=0;
  for(int s:{1,-1}){ if((j.sign>0&&s<0)||(j.sign<0&&s>0)) continue;
    for(auto& rg:ranges){ if(j.stop) break;
      { std::lock_guard<std::mutex> g(j.mx); j.stage=L"البحث الهجين حتى "+ltr(L"L = "+std::to_wstring(j.L))+L" في "+ltr(std::to_wstring(j.a)+L"n+"+std::to_wstring(rg.first)+(rg.second!=rg.first?L".."+std::to_wstring(rg.second):L""))+(s>0?L"، الدورات الموجبة":L"، الدورات السالبة"); }
      wchar_t args[200]; swprintf(args,200,L"%ld %ld %ld %d %d%ls",j.a,rg.first,rg.second,s,j.L,j.native?L" native":L""); string out; runChild(j,args,out); if(j.stop) break;
      { std::lock_guard<std::mutex> g(j.mx); j.stage=L"كتابة تقرير الأنوية لكل دورة"; }
      std::istringstream in(out); string line;
      while(std::getline(in,line)){ if(j.stop) break; if(line.size()<2||line[0]!='W') continue; std::istringstream ls(line.substr(2)); long a,b; int sg,t,k; ls>>a>>b>>sg>>t>>k; Word q(t); for(auto& x:q) ls>>x;
        auto it=red.find(b); if(it==red.end()) continue; if(!TT.count(b)) TT[b]=familyTable(a,b);
        Report R=makeReport(a,b,sg,q,TT[b]);
        for(long b0:it->second){ Cyc c{b0,b,b0/b,R}; std::lock_guard<std::mutex> g(j.mx); j.cyc[key(b0,sg,q)]=c; } }
      doneU+=1; j.prog=doneU/total; } }
  j.sec=(GetTickCount()-t0)/1000.0; j.done=true; }

static const wchar_t* chAr(const string& c){ return c=="lower"?L"سفلية":c=="upper"?L"عليا":L"وسطى"; }
static const wchar_t* stAr(const string& s){
  if(s=="primitive_birth") return L"ولادة أولية"; if(s=="inherited_cycle") return L"قوة كلمة أقصر"; if(s=="D_nonpositive") return L"D ≤ 0 (سالبة)";
  if(s=="denominator_family_failure") return L"فشل المقام"; if(s=="below_legal_family") return L"تحت العائلة الشرعية"; if(s=="cycle_value_not_in_legal_family") return L"خارج العائلة الشرعية";
  if(s=="nonintegral_cycle_value") return L"قيمة غير صحيحة"; if(s=="lock_pass_but_execution_failed") return L"القفل نجح والتنفيذ فشل"; return L"فشل القفل"; }
static const wchar_t* eAr(const string& s){ if(s=="first_legal_nucleus_hit") return L"أول نواة شرعية (E = 0)"; if(s=="higher_family_cycle_phase") return L"طور أعلى في العائلة (D | E)";
  if(s=="below_legal_family") return L"تحت العائلة (E < 0)"; if(s=="wrong_cycle_phase") return L"طور خاطئ (D ∤ E)"; if(s=="not_evaluated") return L"لم يُحسب (D ≤ 0)"; return L"خطأ داخلي"; }

static int geti(int id,long long& v){ wchar_t b[40]; GetWindowTextW(H[id],b,40); wchar_t* e; v=wcstoll(b,&e,10); return !b[0]||*e? 0:1; }
static void text(int id,const wstring& s){ SetWindowTextW(H[id],s.c_str()); }
static void addRow(HWND l,int i,const wstring* v,int n){ LVITEMW it{}; it.mask=LVIF_TEXT; it.iItem=i; it.pszText=(LPWSTR)v[0].c_str(); SendMessageW(l,LVM_INSERTITEMW,0,(LPARAM)&it);
  for(int k=1;k<n;k++){ it.iSubItem=k; it.pszText=(LPWSTR)v[k].c_str(); SendMessageW(l,LVM_SETITEMTEXTW,i,(LPARAM)&it); } }
static string scaled(const big& x,long s){ return S(x*s); }
static void fillCycles(){ HWND l=H[ICYC]; SendMessageW(l,WM_SETREDRAW,FALSE,0); ListView_DeleteAllItems(l); CR.clear();
  std::lock_guard<std::mutex> g(J->mx); for(auto& kv:J->cyc) CR.push_back(&kv.second);
  std::sort(CR.begin(),CR.end(),[](const Cyc* x,const Cyc* y){ if(x->b0!=y->b0) return x->b0<y->b0; if(x->R.sign!=y->R.sign) return x->R.sign>y->R.sign; return x->R.minEl<y->R.minEl; });
  for(size_t i=0;i<CR.size()&&i<20000;i++){ auto& c=*CR[i]; auto& R=c.R; bool nat=R.native&&c.scale==1;
    wstring v[]={std::to_wstring(c.b0),R.sign>0?L"+":L"−",num(scaled(R.minEl,c.scale)),num(scaled(R.maxEl,c.scale)),std::to_wstring(R.L),std::to_wstring(R.t),std::to_wstring(R.k),
      nat?L"أصلية":L"موروثة",num(S(R.beta)),chAr(R.channel),stAr(R.status),R.sign>0?eAr(R.Estatus):L"—",ltr(w(wordStr(R.Q)))};
    addRow(l,(int)i,v,13); }
  SendMessageW(l,WM_SETREDRAW,TRUE,0); InvalidateRect(l,0,TRUE); }
static wstring verdict(){ Job& j=*J; std::lock_guard<std::mutex> g(j.mx); size_t n=j.cyc.size(),nat=0,pos=0,first=0; std::map<long,int> fert; std::map<string,int> ch;
  for(auto& kv:j.cyc){ auto& c=kv.second; nat+=c.R.native&&c.scale==1; pos+=c.R.sign>0; fert[c.b0]++; ch[c.R.channel]++; first+=c.R.Estatus=="first_legal_nucleus_hit"; }
  wstring s=L"فُحص "+num(std::to_string(j.systems))+L" نظامًا في "+ltr(std::to_wstring(j.sec).substr(0,5))+L" ثانية. وُجدت "+num(std::to_string(n))+L" دورة ("+num(std::to_string(nat))+L" أصلية، "+num(std::to_string(pos))+L" موجبة) في "+num(std::to_string(fert.size()))+L" نظامًا. ";
  s+=L"القائمة كاملة لكل دورة ذات "+ltr(L"L ≤ "+std::to_wstring(j.L))+L". القنوات: سفلية "+num(std::to_string(ch["lower"]))+L"، وسطى "+num(std::to_string(ch["middle"]))+L"، عليا "+num(std::to_string(ch["upper"]))+L". ";
  if(pos) s+=L"من الموجبة، "+num(std::to_string(first))+L" دورة أصغر عنصرها هو أول نواة شرعية في عائلتها (E = 0). ";
  if(j.skipped) s+=L"تُركت "+num(std::to_string(j.skipped))+L" قيمة b زوجية أو غير صالحة. ";
  if(j.err.size()) s+=L"خطأ: "+w(j.err); return s; }
static void ended(){ running=false; KillTimer(W,1); if(J->th.joinable()) J->th.join(); fillCycles(); text(IGO,L"ابدأ المسح"); SendMessageW(H[IBAR],PBM_SETPOS,1000,0);
  text(IST,J->stop?L"أوقفت المسح قبل اكتماله (النتائج ناقصة).":L"اكتمل المسح. انقر أي دورة لترى تقرير الأنوية الكامل لها."); text(IVER,verdict()); EnableWindow(H[ISAVE],TRUE); EnableWindow(H[ITXT],TRUE);
  if(autoRun&&CR.size()>1){ ListView_SetItemState(H[ICYC],1,LVIS_SELECTED|LVIS_FOCUSED,LVIS_SELECTED|LVIS_FOCUSED); } }
static bool readInputs(long& a,long long& blo,long long& bhi,long long& L){ long long A;
  if(!geti(IA,A)||!geti(IBLO,blo)||!geti(IBHI,bhi)||!geti(IL,L)){ MessageBoxW(W,L"اكتب أعدادًا صحيحة في a وb وL.",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); return false; }
  a=(long)A; if(a<3||a%2==0||a>100001){ MessageBoxW(W,L"المضروب a عدد فردي بين 3 و 100001 (القاسم h = 2، وشرط No-MM يطلب a وb فرديين).",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); return false; }
  if(blo%2==0) blo++; if(bhi<blo||blo<1||bhi>10000000){ MessageBoxW(W,L"مدى b: أعداد فردية بين 1 و 10,000,000.",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); return false; }
  if(L<2||L>20000){ MessageBoxW(W,L"أقصى L بين 2 و 20000.",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); return false; } return true; }
static void go(){ if(running){ J->stop=true; if(J->child) TerminateProcess(J->child,1); if(J->th.joinable()) J->th.join(); ended(); return; }
  long a; long long blo,bhi,L; if(!readInputs(a,blo,bhi,L)) return;
  if((bhi-blo)>2000 && L>1000 && MessageBoxW(W,L"مدى b واسع مع عمق كبير قد يطول كثيرًا. هل تتابع؟",TITLE,MB_YESNO|MB_RTLREADING|MB_RIGHT)!=IDYES) return;
  J.reset(new Job); J->a=a; J->blo=blo; J->bhi=bhi; int s=(int)SendMessageW(H[ISG],CB_GETCURSEL,0,0); J->sign=s==1?1:s==2?-1:0;
  J->native=SendMessageW(H[IKIND],CB_GETCURSEL,0,0)==1; J->L=(int)L;
  ListView_DeleteAllItems(H[ICYC]); CR.clear(); text(IVER,L""); text(IDET,L""); EnableWindow(H[ISAVE],FALSE); EnableWindow(H[ITXT],FALSE);
  running=true; text(IGO,L"أوقف المسح"); SendMessageW(H[IBAR],PBM_SETPOS,0,0); J->th=std::thread(work,J.get()); SetTimer(W,1,250,0); }
static size_t lastN=0;
static void tick(){ if(!running) return; if(J->done){ ended(); return; }
  SendMessageW(H[IBAR],PBM_SETPOS,(int)(J->prog*1000),0); wchar_t b[24]; swprintf(b,24,L"%.0f%%",J->prog*100);
  wstring st; size_t n; { std::lock_guard<std::mutex> g(J->mx); st=J->stage; n=J->cyc.size(); } text(IST,L"يعمل الآن: "+st+L". التقدم "+ltr(b)+L". الدورات حتى الآن: "+num(std::to_string(n))+L".");
  if(n!=lastN){ lastN=n; fillCycles(); } }
// full nuclei-style report of one word (English symbols, one item per line)
static string reportText(long a,long b0,long b,long scale,const Report& R){ string o; auto L=[&](const string& s){ o+=s+"\r\n"; };
  L("System "+std::to_string(a)+"n+"+std::to_string(b0)+(scale!=1?"  = "+std::to_string(scale)+" x ("+std::to_string(a)+"n+"+std::to_string(b)+"), report for the reduced system":"")+",  h = 2,  sign "+(R.sign>0?"+":"-"));
  L("Word from the minimum  Q = ("+wordStr(R.Q)+"),  t = "+std::to_string(R.t)+",  k = "+std::to_string(R.k)+",  layer L = t + k = "+std::to_string(R.L));
  L("Actual word  "+actualWord(R.Q)+"   (M = a n + b,  D = n/2)");
  L("D = 2^k - a^t = "+S(R.D)); L("Cbar(Q) = sum a^(t-1-j) 2^(S_j) = "+S(R.Cbar)); L("C = b Cbar = "+S(R.C)+"      (n D = b C)");
  L("Channel of C in layer L: "+R.channel+(R.channel=="lower"?"  (C = b)":R.channel=="upper"?"  (C = largest C of the layer)":"  (between b and the largest C)"));
  L("C mod a = "+S(R.Cmod_a)+",  C mod 2a = "+S(R.Cmod_2a)+",  C-family residue b 2^(k - q_t) mod a = "+S(R.Cfam)+",  q_t = "+std::to_string(R.qtail));
  L("Denominator family  N = |D| / gcd(|D|, b) = "+S(R.N)+",  N | Cbar : "+string(R.denomPass?"yes":"no"));
  if(R.hasFam){ big mod=pw(2,R.k+1);
    L("General-condition family  G_Q : 2^(q_t) m == b (mod a)   ->  m == "+S(R.gq)+" (mod "+std::to_string(2*a)+")");
    L("Local-consistency family  L_Q : m == rho_Q (mod 2^(k+1)),  rho_Q = a^(-t)(2^k - C) = "+S(R.rho)+" (mod "+S(mod)+")");
    L("Legal nucleus family  B_Q = G_Q cap L_Q = { m_Q + j a 2^(k+1) },  m_Q = "+S(R.mQ)+",  step a 2^(k+1) = "+S(R.step));
    L("C-defect  E_Q = (C - D m_Q) / (a 2^(k+1)) = "+(R.Estatus=="nonintegral_C_defect_internal_error"?string("not an integer"):S(R.E))+"   ->  "+R.Estatus);
    if(R.hasMstar) L("Cycle value  m* = C / D = "+S(R.mstar)+(R.hasU?",  m* = m_Q + u a 2^(k+1) with u = "+S(R.u):""));
    L("Cycle lock (E_Q in D Z>=0): "+string(R.lockPass?"passed":"failed")+(R.lockPass?string(",  direct execution of the word on m*: ")+(R.execOk?"returns to m*":"FAILED"):""));
    if(!R.rot.empty()){ string rv; for(size_t i=0;i<R.rot.size()&&i<60;i++){ if(i) rv+=", "; rv+=S(R.rot[i]); } if(R.rot.size()>60) rv+=", ..."; L("Rotation values (all elements) = ("+rv+")"); L("Effective seed = "+S(R.effSeed)+",  effective rotation = ("+wordStr(R.effRot)+")"); } }
  else L("Families G_Q, L_Q, B_Q and the C-defect are defined for D > 0 only (positive cycles); this word has D <= 0.");
  L("Cyclic necklace = ("+wordStr(R.neck)+"),  cyclic root = ("+wordStr(R.root)+")"+(R.powerWord?"  (a power of a shorter word)":""));
  L("Scanner status: "+R.status);
  if(R.isCycle){ L("Hybrid side: min |n| = "+S(R.minEl*scale)+",  max |n| = "+S(R.maxEl*scale)+",  support beta = b / gcd(b, all elements) = "+S(R.beta)+",  "+((R.native&&scale==1)?"Native":"Inherited"));
    string e; for(size_t i=0;i<R.els.size()&&i<60;i++){ if(i) e+=", "; e+=S(R.els[i]*scale*R.sign); } if(R.els.size()>60) e+=", ..."; L("Elements n from the minimum = ("+e+")"); }
  else L("This word is not a cycle of the system (no integer start returns through it).");
  return o; }
static void detail(int i){ if(i<0||i>=(int)CR.size()) return; auto& c=*CR[i]; SetWindowTextW(H[IDET],w(reportText(J->a,c.b0,c.b,c.scale,c.R)).c_str()); }
static void analyseWord(){ long a; long long blo,bhi,L; if(!readInputs(a,blo,bhi,L)) return; Pure p=purify(a,(long)blo); if(!p.ok) return;
  wchar_t buf[4000]; GetWindowTextW(H[IWORD],buf,4000); Word Q; long v=0; bool in=false; for(wchar_t* c=buf;;c++){ if(*c>=L'0'&&*c<=L'9'){ v=v*10+(*c-L'0'); in=true; } else { if(in){ Q.push_back((int)v); v=0; in=false; } if(!*c) break; } }
  if(Q.empty()||Q.size()>2000){ MessageBoxW(W,L"اكتب الكلمة أعدادًا موجبة مفصولة بفواصل، مثل 1,2,1,2,4",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); return; }
  for(int q:Q) if(q<1||q>4000){ MessageBoxW(W,L"كل حرف q عدد بين 1 و 4000.",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); return; }
  Report R=makeReport(a,p.b,1,Q,familyTable(a,p.b)); SetWindowTextW(H[IDET],w("(word typed by hand, tested in the system a n + b with b = the 'b from' box)\r\n"+reportText(a,(long)blo,p.b,p.scale,R)).c_str()); }
static string csv(Job& j){ string s="# Hybrid nuclei scanner: a="+std::to_string(j.a)+" b="+std::to_string(j.blo)+".."+std::to_string(j.bhi)+" sign="+std::to_string(j.sign)+" Lmax="+std::to_string(j.L)+" native_only="+std::to_string(j.native)+"\n";
  s+="b_typed,scale,"+csvHeader(); std::lock_guard<std::mutex> g(j.mx); for(auto& kv:j.cyc){ auto& c=kv.second; s+=std::to_string(c.b0)+","+std::to_string(c.scale)+","+csvRow(j.a,c.b,c.R); } return s; }
static string txt(Job& j){ string s="Hybrid nuclei scanner -- detailed report\r\nsystem a = "+std::to_string(j.a)+", b = "+std::to_string(j.blo)+".."+std::to_string(j.bhi)+", Lmax = "+std::to_string(j.L)+"\r\n\r\n";
  std::vector<const Cyc*> v; { std::lock_guard<std::mutex> g(j.mx); for(auto& kv:j.cyc) v.push_back(&kv.second); }
  std::sort(v.begin(),v.end(),[](const Cyc* x,const Cyc* y){ if(x->b0!=y->b0) return x->b0<y->b0; if(x->R.sign!=y->R.sign) return x->R.sign>y->R.sign; return x->R.minEl<y->R.minEl; });
  for(auto c:v) s+=reportText(j.a,c->b0,c->b,c->scale,c->R)+"------------------------------------------------------------------------\r\n"; return s; }
static bool writeFile(const wchar_t* f,const string& d){ HANDLE h=CreateFileW(f,GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0); if(h==INVALID_HANDLE_VALUE) return false; DWORD n=0; bool ok=WriteFile(h,d.data(),(DWORD)d.size(),&n,0)&&n==d.size(); CloseHandle(h); return ok; }
static void save(bool asTxt){ if(!J) return; wchar_t f[1024]; swprintf(f,1024,L"nuclei_%ldn_b%ld-%ld.%ls",J->a,J->blo,J->bhi,asTxt?L"txt":L"csv");
  OPENFILENAMEW o{sizeof o}; o.hwndOwner=W; o.lpstrFilter=asTxt?L"Text\0*.txt\0":L"CSV\0*.csv\0"; o.lpstrFile=f; o.nMaxFile=1024; o.lpstrDefExt=asTxt?L"txt":L"csv"; o.Flags=OFN_OVERWRITEPROMPT|OFN_PATHMUSTEXIST;
  if(GetSaveFileNameW(&o) && !writeFile(f,asTxt?txt(*J):csv(*J))) MessageBoxW(W,L"تعذر حفظ الملف.",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); }

static HWND mk(int id,const wchar_t* cls,const wchar_t* t,DWORD st,DWORD ex=0){ HWND h=CreateWindowExW(id==IDET||id==IWORD?ex:ex|WS_EX_LAYOUTRTL,cls,t,WS_CHILD|WS_VISIBLE|st,0,0,10,10,W,(HMENU)(INT_PTR)id,HI,0); SendMessageW(h,WM_SETFONT,(WPARAM)(id==IDET?FM:F),TRUE); if(id>=100) H[id]=h; return h; }
static void layout(){ RECT rc; GetClientRect(W,&rc); int wd=rc.right,ht=rc.bottom,m=px(14),y=m,x=m; auto put=[](HWND h,int x,int y,int cx,int cy){ MoveWindow(h,x,y,cx,cy,TRUE); };
  struct C{ int lb,id,cw; } row[]={{0,IA,100},{1,IBLO,100},{2,IBHI,100},{3,ISG,160},{4,IKIND,190},{5,IL,90}};
  for(auto& c:row){ put(lab[c.lb],x,y,px(c.cw),px(22)); put(H[c.id],x,y+px(24),px(c.cw),c.id==ISG||c.id==IKIND?px(300):px(30)); x+=px(c.cw)+px(10); }
  put(H[IGO],x,y+px(20),std::max(px(150),wd-x-m),px(36)); y+=px(64);
  put(H[IBAR],m,y,wd-2*m,px(14)); y+=px(20); put(H[IST],m,y,wd-2*m,px(24)); y+=px(30);
  int bot=px(230),by=ht-m-bot; put(H[IVER],m,by-px(86),wd-2*m-px(240),px(80)); put(H[ISAVE],wd-m-px(230),by-px(86),px(230),px(34)); put(H[ITXT],wd-m-px(230),by-px(46),px(230),px(34));
  put(H[ICYC],m,y,wd-2*m,std::max(px(80),by-px(92)-y));
  put(lab[6],m,by+px(2),px(300),px(26)); put(H[IWORD],m+px(305),by,wd-2*m-px(305)-px(240),px(28)); put(H[IANAL],wd-m-px(230),by-px(2),px(230),px(32));
  put(H[IDET],m,by+px(34),wd-2*m,bot-px(34)); }
static LRESULT CALLBACK proc(HWND h,UINT u,WPARAM a,LPARAM l){ switch(u){
  case WM_SIZE: if(H[IDET]) layout(); return 0;
  case WM_GETMINMAXINFO: ((MINMAXINFO*)l)->ptMinTrackSize={px(1040),px(700)}; return 0;
  case WM_TIMER: tick(); return 0;
  case WM_COMMAND: { int id=LOWORD(a); if(id==IGO||id==IDOK) go(); else if(id==ISAVE) save(false); else if(id==ITXT) save(true); else if(id==IANAL) analyseWord(); return 0; }
  case WM_NOTIFY: { auto n=(NMLISTVIEW*)l; if(n->hdr.idFrom==ICYC&&n->hdr.code==LVN_ITEMCHANGED&&(n->uNewState&LVIS_SELECTED)) detail(n->iItem); return 0; }
  case WM_CTLCOLORSTATIC: SetBkMode((HDC)a,TRANSPARENT); return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
  case WM_DESTROY: if(J){ J->stop=true; if(J->child) TerminateProcess(J->child,1); if(J->th.joinable()) J->th.join(); } PostQuitMessage(0); return 0; }
  return DefWindowProcW(h,u,a,l); }

static int hybMode(int n,wchar_t** v){   // child process: run hyb.c with stdout = the pipe
  HANDLE o=GetStdHandle(STD_OUTPUT_HANDLE); if(o&&o!=INVALID_HANDLE_VALUE){ int fd=_open_osfhandle((intptr_t)o,_O_WRONLY|_O_BINARY); if(fd>=0){ _dup2(fd,1); } }
  freopen("NUL","w",stderr); setvbuf(stdout,0,_IOFBF,1<<16);
  std::vector<string> s; for(int i=1;i<n;i++){ wstring x=v[i]; s.push_back(string(x.begin(),x.end())); }
  std::vector<char*> av; av.push_back((char*)"hyb"); for(size_t i=1;i<s.size();i++) av.push_back((char*)s[i].c_str()); av.push_back(0);
  int r=hyb_main((int)av.size()-1,av.data()); fflush(stdout); return r; }
static int cli(int n,wchar_t** v){ if(n<9) return 2; J.reset(new Job); J->a=_wtol(v[2]); J->blo=_wtol(v[3]); J->bhi=_wtol(v[4]); J->sign=_wtoi(v[5]); J->L=_wtoi(v[6]); J->native=_wtoi(v[7])!=0;
  work(J.get()); string d=csv(*J); d+="# elapsed "+std::to_string(J->sec)+" s\n"; return writeFile(v[8],d)?0:3; }

int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,PWSTR,int show){
  int n; wchar_t** v=CommandLineToArgvW(GetCommandLineW(),&n);
  if(n>1&&!wcscmp(v[1],L"--hyb")) return hybMode(n,v);
  if(n>1&&!wcscmp(v[1],L"--cli")) return cli(n,v);
  HI=hi; HDC dc=GetDC(0); dpi=GetDeviceCaps(dc,LOGPIXELSX); ReleaseDC(0,dc);
  INITCOMMONCONTROLSEX ic{sizeof ic,ICC_LISTVIEW_CLASSES|ICC_PROGRESS_CLASS|ICC_STANDARD_CLASSES}; InitCommonControlsEx(&ic);
  F=CreateFontW(-px(16),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
  FM=CreateFontW(-px(15),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,FIXED_PITCH,L"Consolas");
  WNDCLASSW c{}; c.lpfnWndProc=proc; c.hInstance=hi; c.lpszClassName=L"HybridNucleiScanner"; c.hCursor=LoadCursor(0,IDC_ARROW); c.hIcon=LoadIcon(0,IDI_APPLICATION); c.hbrBackground=(HBRUSH)(COLOR_WINDOW+1); RegisterClassW(&c);
  W=CreateWindowExW(WS_EX_LAYOUTRTL|WS_EX_NOINHERITLAYOUT|WS_EX_CONTROLPARENT,c.lpszClassName,TITLE,WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,px(1240),px(880),0,0,hi,0);
  const wchar_t* LB[]={L"المضروب a",L"b من",L"b إلى",L"الإشارة",L"الدورات",L"أقصى L",L"حلّل كلمة Q بيدك في النظام:"};
  for(int i=0;i<7;i++) lab[i]=mk(0,L"STATIC",LB[i],0);
  mk(IA,L"EDIT",L"5",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE);
  mk(IBLO,L"EDIT",L"27",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE); mk(IBHI,L"EDIT",L"27",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE);
  mk(ISG,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST); for(auto s:{L"الموجبة والسالبة",L"الموجبة",L"السالبة"}) SendMessageW(H[ISG],CB_ADDSTRING,0,(LPARAM)s); SendMessageW(H[ISG],CB_SETCURSEL,0,0);
  mk(IKIND,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST); for(auto s:{L"كلها (الأصلية والموروثة)",L"الأصلية فقط"}) SendMessageW(H[IKIND],CB_ADDSTRING,0,(LPARAM)s); SendMessageW(H[IKIND],CB_SETCURSEL,0,0);
  mk(IL,L"EDIT",L"300",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE);
  mk(IGO,L"BUTTON",L"ابدأ المسح",WS_TABSTOP|BS_DEFPUSHBUTTON); mk(IBAR,PROGRESS_CLASSW,L"",0); SendMessageW(H[IBAR],PBM_SETRANGE32,0,1000);
  mk(IST,L"STATIC",L"اكتب a وb (فرديين) وأقصى L. البحث بالشجرة الهجينة (كامل حتى L، بالإشارتين)، ثم يُكتب لكل دورة تقرير ماسح الأنوية الكامل.",0);
  mk(ICYC,WC_LISTVIEWW,L"",WS_TABSTOP|LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS,WS_EX_CLIENTEDGE); ListView_SetExtendedListViewStyle(H[ICYC],LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
  { const wchar_t* hd[]={L"b",L"الإشارة",L"أصغر |n|",L"أكبر |n|",L"L",L"t",L"k",L"النوع",L"β",L"قناة C",L"حالة الماسح",L"عيب C",L"الكلمة من أصغر عنصر"}; int wd[]={55,65,105,105,45,40,40,65,50,65,125,215,250};
    for(int i=0;i<13;i++){ LVCOLUMNW q{}; q.mask=LVCF_TEXT|LVCF_WIDTH; q.cx=px(wd[i]); q.pszText=(LPWSTR)hd[i]; SendMessageW(H[ICYC],LVM_INSERTCOLUMNW,i,(LPARAM)&q); } }
  mk(IVER,L"STATIC",L"",0); mk(ISAVE,L"BUTTON",L"احفظ الجدول CSV",WS_TABSTOP|WS_DISABLED); mk(ITXT,L"BUTTON",L"احفظ التقرير المفصل TXT",WS_TABSTOP|WS_DISABLED);
  mk(IWORD,L"EDIT",L"1,2,1,2,4,5,3,2,4,3,4",WS_TABSTOP|ES_AUTOHSCROLL,WS_EX_CLIENTEDGE); mk(IANAL,L"BUTTON",L"حلّل الكلمة",WS_TABSTOP);
  mk(IDET,L"EDIT",L"",WS_TABSTOP|WS_VSCROLL|WS_HSCROLL|ES_MULTILINE|ES_READONLY,WS_EX_CLIENTEDGE); layout(); ShowWindow(W,show);
  if(n>1&&!wcscmp(v[1],L"--auto")) autoRun=true; if(autoRun) PostMessageW(W,WM_COMMAND,IGO,0);
  MSG m; while(GetMessageW(&m,0,0,0)>0) if(!IsDialogMessageW(W,&m)){ TranslateMessage(&m); DispatchMessageW(&m); }
  if(J){ J->stop=true; if(J->child) TerminateProcess(J->child,1); if(J->th.joinable()) J->th.join(); } return 0; }
