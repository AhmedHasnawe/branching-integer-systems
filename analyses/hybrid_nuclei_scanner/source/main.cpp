// main.cpp -- "NO-MM Pure Mersenne Nuclei Scanner" (HybridNucleiScanner v3), Windows 10/11, English window.
// Layout and options of the NO-MM Effective Nuclei Scanner (sections 1-4, three result tabs), restricted to PURE
// Mersenne systems: a = 2^r - 1 (r = 3..13 = SPM_r; r = 2, Collatz family, on request), h = 2, b odd, gcd(a,b) = 1.
// a, h and b are chosen from lists that hold only these values, and the scan refuses anything else.
// Engine: the hybrid tree hyb.c (complete for L <= Lmax, both signs), run as a child process that writes to a
// temporary file (hybout.h). Report: the nuclei scanner's per-word report (nreport.hpp), plus the cycle's odd elements.
// Command line: HybridNucleiScanner.exe --cli a b sign(0 both,1,-1) Lmin Lmax native(0/1) out.csv
#ifndef UNICODE
#define UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <cstdio>
#include <thread>
#include <mutex>
#include <atomic>
#include <map>
#include <memory>
#include <sstream>
#include <array>
#include <cmath>
#include "nreport.hpp"
extern "C" int hyb_main(int,char**);
extern "C" { FILE* HYBOUT=0; extern void (*HYB_PROGRESS)(double); }
using std::wstring; using std::string;

enum{ IA=100,IREF,IH,INB,ISHOW,IB,ISG,IKIND,ICHK,ILMIN,ILMAX,IREC,IRECNOTE,IGO,ISTOP,IBAR,ILAY,ICOPY,ICLR,ICSV,IJSON,ISTAT,ITAB,ILIST,IREP,ILAYS,
      G1,G2,G3,G4,IAV,LA,LH,LNB,LB,LSG,LKIND,LLMIN,LLMAX,IMAX };
static HWND W,H[IMAX]; static HFONT F,FB,FH,FS,FM; static int dpi=96; static HINSTANCE HI; static HBRUSH BRW,BRST;
static const wchar_t* TITLE=L"NO-MM Pure Mersenne Nuclei Scanner v3.3";
static int px(int x){ return MulDiv(x,dpi,96); }
static wstring w(const string& s){ int n=MultiByteToWideChar(CP_UTF8,0,s.c_str(),(int)s.size(),0,0); wstring r(n,0); if(n) MultiByteToWideChar(CP_UTF8,0,s.c_str(),(int)s.size(),&r[0],n); return r; }
static long long gcdl(long long x,long long y){ while(y){ long long t=x%y; x=y; y=t; } return x<0?-x:x; }
static const int RMAX=63;   // engine limit: a = 2^r - 1 must fit a signed 64-bit integer (a < 2^63)
static int mersR(long long a){ for(int r=2;r<=RMAX;r++) if((unsigned long long)a==(1ULL<<r)-1) return r; return -1; }
static bool chkBad=false;
// pure Mersenne system check (PROVED conditions of the library: P1 No-MM for h=2 = a,b odd; P2 = gcd(a,b)=1)
static string pureWhy(long long a,long long b){ int r=mersR(a); if(r<2) return "a must be 2^r - 1";
  if(b<=0) return "b must be positive"; if(b%2==0) return "b must be odd (No-MM for h = 2 needs a and b of the same parity)";
  if(gcdl(a,b)!=1) return "gcd(a,b) = "+std::to_string(gcdl(a,b))+" > 1: not pure (the cycles would be a multiple of those of a smaller b)"; return ""; }

struct Cyc{ Report R; };
struct Job{ long long a,b; int sign; bool native; int Lmin,Lmax; std::atomic<bool> stop{false},done{false}; std::mutex mx; std::vector<Cyc> cyc; string err; double sec=0; HANDLE child=0; std::thread th;
  bool rec=false; int recL=0; double recSec=0; wstring stage; wstring prog; int phase=0,nphase=1; };
static std::unique_ptr<Job> J; static bool running=false, autoRun=false; static DWORD T0;

static bool runChild(Job& j,const string& args,string& out){ wchar_t me[MAX_PATH]; GetModuleFileNameW(0,me,MAX_PATH);
  wchar_t dir[MAX_PATH],tf[MAX_PATH]; GetTempPathW(MAX_PATH,dir); if(!GetTempFileNameW(dir,L"pmn",0,tf)){ j.err="cannot create a temporary file"; return false; }
  wchar_t pf[MAX_PATH]; if(!GetTempFileNameW(dir,L"pmp",0,pf)){ DeleteFileW(tf); j.err="cannot create a temporary file"; return false; }
  { std::lock_guard<std::mutex> g(j.mx); j.prog=pf; }
  wstring cmd=L"\""+wstring(me)+L"\" --hyb \""+tf+L"\" \""+pf+L"\" "+w(args); std::vector<wchar_t> cb(cmd.begin(),cmd.end()); cb.push_back(0);
  STARTUPINFOW si{sizeof si}; PROCESS_INFORMATION pi{};
  if(!CreateProcessW(0,cb.data(),0,0,FALSE,CREATE_NO_WINDOW,0,0,&si,&pi)){ DeleteFileW(tf); DeleteFileW(pf); j.err="cannot start the hybrid search"; return false; }
  j.child=pi.hProcess; WaitForSingleObject(pi.hProcess,INFINITE); DWORD code=0; GetExitCodeProcess(pi.hProcess,&code); CloseHandle(pi.hProcess); CloseHandle(pi.hThread); j.child=0;
  HANDLE h=CreateFileW(tf,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,0,OPEN_EXISTING,0,0);
  if(h!=INVALID_HANDLE_VALUE){ char b[65536]; DWORD n; while(ReadFile(h,b,sizeof b,&n,0)&&n) out.append(b,n); CloseHandle(h); } DeleteFileW(tf);
  { std::lock_guard<std::mutex> g(j.mx); j.prog.clear(); } DeleteFileW(pf);
  if(j.stop) return false; if(code!=0){ size_t p=out.find("OVER"); j.err=code==3?"a walk passed the size of the big-number buffer":code==2?"precision or memory limit of the search":"hybrid search stopped with code "+std::to_string(code); (void)p; return false; }
  if(out.find("END")==string::npos){ j.err="hybrid search gave no end mark (output lost)"; return false; } return true; }
static void work(Job* jp){ Job& j=*jp; DWORD t0=GetTickCount(); FamilyTable T=familyTable(j.a,j.b); j.nphase=j.sign==0?2:1; j.phase=0;
  for(int s:{1,-1}){ if((j.sign>0&&s<0)||(j.sign<0&&s>0)||j.stop) continue;
    { std::lock_guard<std::mutex> g(j.mx); j.stage=s>0?L"positive cycles":L"negative cycles"; }
    string out; if(!runChild(j,std::to_string(j.a)+" "+std::to_string(j.b)+" "+std::to_string(j.b)+" "+std::to_string(s)+" "+std::to_string(j.Lmax)+(j.native?" native":""),out)) break;
    std::istringstream in(out); string line;
    while(std::getline(in,line)){ if(line.size()<2||line[0]!='W') continue; std::istringstream ls(line.substr(2)); long long a,b; int sg,t,k; ls>>a>>b>>sg>>t>>k; Word q(t); for(auto& x:q) ls>>x;
      if(t+k<j.Lmin) continue; Cyc c{makeReport(a,b,sg,q,T)}; std::lock_guard<std::mutex> g(j.mx); j.cyc.push_back(c); }
    j.phase++; }
  std::sort(j.cyc.begin(),j.cyc.end(),[](const Cyc& x,const Cyc& y){ if(x.R.sign!=y.R.sign) return x.R.sign>y.R.sign; if(x.R.L!=y.R.L) return x.R.L<y.R.L; return x.R.minEl<y.R.minEl; });
  j.sec=(GetTickCount()-t0)/1000.0; j.done=true; }
// recommended depth: the largest L (doubling from 100) whose positive+negative hybrid search ends within 3 s
static void recWork(Job* jp){ Job& j=*jp; int best=0; double bs=0;
  j.nphase=16; j.phase=0;
  for(int L=100;L<=20000&&!j.stop;L*=2){ { std::lock_guard<std::mutex> g(j.mx); j.stage=L"trying L = "+std::to_wstring(L); }
    DWORD t0=GetTickCount(); bool ok=true; for(int s:{1,-1}){ string out; if(!runChild(j,std::to_string(j.a)+" "+std::to_string(j.b)+" "+std::to_string(j.b)+" "+std::to_string(s)+" "+std::to_string(L),out)){ ok=false; break; } j.phase++; }
    double sec=(GetTickCount()-t0)/1000.0; if(!ok) break; best=L; bs=sec; if(sec>3.0) break; if(L>=16000){ best=20000; break; } }
  j.recL=best; j.recSec=bs; j.done=true; }

// ---------- text helpers ----------
static string chain(const Report& R,size_t maxEl){ if(!R.isCycle||R.els.empty()) return "-"; string o; size_t n=R.els.size();
  for(size_t i=0;i<n&&i<maxEl;i++){ if(i) o+=" \xE2\x86\x92 "; o+=S(R.els[i]*R.sign); }
  if(n>maxEl) o+=" \xE2\x86\x92 ... ("+std::to_string(n)+" elements)"; o+=" \xE2\x86\x92 "+S(R.els[0]*R.sign); return o; }
static string nucleus(const Report& R){ return S(R.minEl*R.sign); }
static string reportText(long long a,long long b,const Report& R,int idx){ string o; auto L=[&](const string& s){ o+=s+"\r\n"; };
  L("Effective nucleus #"+std::to_string(idx)+":  n = "+nucleus(R)+(R.sign>0?"  (positive cycle)":"  (negative cycle)"));
  L("    cycle (odd elements): "+chain(R,100000));
  L("    location: L = "+std::to_string(R.L)+", pair (t,k) = ("+std::to_string(R.t)+","+std::to_string(R.k)+"),  accelerated word Q = ("+wordStr(R.Q)+")");
  L("    actual word: "+actualWord(R.Q)+"   (M = a n + b, D = n/2)");
  L("    D = 2^k - a^t = "+S(R.D)+",  Cbar = "+S(R.Cbar)+",  C = b Cbar = "+S(R.C)+"  (n D = b C)");
  L("    channel of C: "+R.channel+",  C mod a = "+S(R.Cmod_a)+",  C mod 2a = "+S(R.Cmod_2a)+",  C-family residue b 2^(k-q_t) mod a = "+S(R.Cfam));
  L("    denominator family: N = |D|/gcd(|D|,b) = "+S(R.N)+",  N | Cbar: "+(R.denomPass?"yes":"no"));
  if(R.hasFam){ L("    general-condition family G_Q: 2^(q_t) m == b (mod a)  ->  m == "+S(R.gq)+" (mod "+std::to_string(2*a)+")");
    L("    local-consistency family L_Q: m == "+S(R.rho)+" (mod 2^"+std::to_string(R.k+1)+")");
    L("    legal nucleus family B_Q: m_Q = "+S(R.mQ)+", step a 2^(k+1) = "+S(R.step));
    L("    C-defect E_Q = (C - D m_Q)/(a 2^(k+1)) = "+S(R.E)+"  ->  "+R.Estatus);
    if(R.hasMstar) L("    cycle lock: m* = C/D = "+S(R.mstar)+(R.hasU?" = m_Q + "+S(R.u)+" a 2^(k+1)":"")+",  lock "+(R.lockPass?"passed":"failed")+(R.lockPass?string(",  execution ")+(R.execOk?"returns to m*":"FAILED"):"")); }
  else L("    families G_Q, L_Q, B_Q and E_Q are defined for D > 0 (positive cycles); here D < 0");
  L("    necklace = ("+wordStr(R.neck)+"),  support beta = "+S(R.beta)+",  "+(R.native?"native":"inherited")+",  status: "+R.status);
  return o; }
static string fullReport(Job& j){ int r=mersR(j.a); string o="Effective Nuclei Report (hybrid engine)\r\n========================================================================\r\n";
  o+="System: T(n) = ("+std::to_string(j.a)+" n + "+std::to_string(j.b)+") / 2^v,  a = 2^"+std::to_string(r)+" - 1 ("+(r>=3?"SPM_"+std::to_string(r):string("PM_2, Collatz family"))+"),  h = 2,  gcd(a,b) = 1: pure\r\n";
  o+="Scanned layers: L = "+std::to_string(j.Lmin)+" .. "+std::to_string(j.Lmax)+"  (complete for every cycle in this range)\r\n";
  o+="Cycles: "+string(j.sign==0?"positive and negative":j.sign>0?"positive":"negative")+(j.native?", native only":", native and inherited")+"\r\n";
  size_t pos=0,nat=0; for(auto& c:j.cyc){ pos+=c.R.sign>0; nat+=c.R.native; }
  o+="Effective nuclei found: "+std::to_string(j.cyc.size())+"  ("+std::to_string(pos)+" positive, "+std::to_string(j.cyc.size()-pos)+" negative; "+std::to_string(nat)+" native)\r\n";
  char b[64]; snprintf(b,64,"%.3f",j.sec); o+="Elapsed time: "+string(b)+" s\r\n========================================================================\r\n";
  if(j.cyc.empty()) o+="No effective nuclei were found in the requested layer range.\r\n";
  int i=1; for(auto& c:j.cyc){ o+=reportText(j.a,j.b,c.R,i++)+"------------------------------------------------------------------------\r\n"; } return o; }

// ---------- UI ----------
static void text(int id,const wstring& s){ SetWindowTextW(H[id],s.c_str()); }
static wstring gettext(int id){ wchar_t b[256]; GetWindowTextW(H[id],b,256); return b; }
static void addRow(HWND l,int i,const std::vector<wstring>& v){ LVITEMW it{}; it.mask=LVIF_TEXT; it.iItem=i; it.pszText=(LPWSTR)v[0].c_str(); SendMessageW(l,LVM_INSERTITEMW,0,(LPARAM)&it);
  for(size_t k=1;k<v.size();k++){ it.iSubItem=(int)k; it.pszText=(LPWSTR)v[k].c_str(); SendMessageW(l,LVM_SETITEMTEXTW,i,(LPARAM)&it); } }
static std::vector<long long> BV;
static int curR(){ wstring t=gettext(IA); if(t.empty()||t.size()>3) return -1; int r=_wtoi(t.c_str()); return (r>=2&&r<=RMAX)?r:-1; }
static void refreshB(){ int rr=curR();
  if(rr<0){ chkBad=true; BV.clear(); SendMessageW(H[IB],CB_RESETCONTENT,0,0); text(IAV,L"a = ?");
    text(ICHK,L"\u2717 Enter an integer r from 2 to "+std::to_wstring(RMAX)+L" (engine limit: a = 2^r \u2212 1 < 2^63). r = 2 is the Collatz family."); InvalidateRect(H[ICHK],0,TRUE); return; }
  chkBad=false; long long a=(long long)((1ULL<<rr)-1); text(IAV,L"a = "+std::to_wstring(a)); long long nb=_wtoi64(gettext(INB).c_str()); if(nb<1) nb=15; if(nb>5000) nb=5000;
  long long keep=0; int bi=(int)SendMessageW(H[IB],CB_GETCURSEL,0,0); if(bi>=0&&bi<(int)BV.size()) keep=BV[bi];
  BV.clear(); SendMessageW(H[IB],CB_RESETCONTENT,0,0); for(long long b=1;(long long)BV.size()<nb;b+=2) if(gcdl(a,b)==1){ BV.push_back(b); SendMessageW(H[IB],CB_ADDSTRING,0,(LPARAM)std::to_wstring(b).c_str()); }
  int sel=0; for(size_t i=0;i<BV.size();i++) if(BV[i]==keep) sel=(int)i; SendMessageW(H[IB],CB_SETCURSEL,sel,0);
  InvalidateRect(H[ICHK],0,TRUE); int r=mersR(a); wstring s=L"\u2713 Pure Mersenne: a = 2^"+std::to_wstring(r)+L" \u2212 1"+(r>=3?L" (SPM_"+std::to_wstring(r)+L")":L" (PM_2, Collatz)")+L", h = 2, b odd, gcd(a,b) = 1.  NO-MM: SATISFIED.";
  text(ICHK,s); text(IRECNOTE,L"Optional: the largest Lmax that ends in about 3 s."); }
static bool readSpec(long long& a,long long& b,int& Lmin,int& Lmax){ int rr=curR(), bi=(int)SendMessageW(H[IB],CB_GETCURSEL,0,0);
  if(rr<0){ MessageBoxW(W,(L"The exponent r must be an integer from 2 to "+std::to_wstring(RMAX)+L".").c_str(),TITLE,MB_OK|MB_ICONWARNING); return false; }
  if(bi<0||bi>=(int)BV.size()){ MessageBoxW(W,L"Choose a legal value b from the list.",TITLE,MB_OK|MB_ICONWARNING); return false; }
  a=(long long)((1ULL<<rr)-1); b=BV[bi]; string why=pureWhy(a,b); if(!why.empty()){ MessageBoxW(W,(L"This is not a pure Mersenne system: "+w(why)).c_str(),TITLE,MB_OK|MB_ICONERROR); return false; }
  Lmin=_wtoi(gettext(ILMIN).c_str()); Lmax=_wtoi(gettext(ILMAX).c_str());
  if(Lmin<2||Lmax<Lmin||Lmax>20000){ MessageBoxW(W,L"Layer range: 2 \u2264 Lmin \u2264 Lmax \u2264 20000.",TITLE,MB_OK|MB_ICONWARNING); return false; } return true; }
static void setBusy(bool b){ running=b; EnableWindow(H[IGO],!b); EnableWindow(H[ISTOP],b); EnableWindow(H[IREC],!b); EnableWindow(H[IA],!b); EnableWindow(H[IB],!b); EnableWindow(H[IREF],!b); EnableWindow(H[ISHOW],!b);
  if(b){ SendMessageW(H[IBAR],PBM_SETSTATE,PBST_NORMAL,0); SendMessageW(H[IBAR],PBM_SETPOS,0,0); }
  InvalidateRect(H[IGO],0,TRUE); InvalidateRect(H[ISTOP],0,TRUE); }
static void clearResults(){ ListView_DeleteAllItems(H[ILIST]); ListView_DeleteAllItems(H[ILAYS]); text(IREP,L""); text(ISTAT,L"No scan has been started yet."); text(ILAY,L"Progress: 0 %");
  SendMessageW(H[IBAR],PBM_SETPOS,0,0); EnableWindow(H[ICOPY],FALSE); EnableWindow(H[ICSV],FALSE); EnableWindow(H[IJSON],FALSE); }
static void fill(){ Job& j=*J; HWND l=H[ILIST]; SendMessageW(l,WM_SETREDRAW,FALSE,0); ListView_DeleteAllItems(l); int i=0;
  for(auto& c:j.cyc){ auto& R=c.R; std::vector<wstring> v={std::to_wstring(i+1),w(nucleus(R)),std::to_wstring(R.L),L"("+std::to_wstring(R.t)+L","+std::to_wstring(R.k)+L")",w(wordStr(R.Q)),w(chain(R,16)),w(R.channel),R.native?L"native":L"inherited",w(S(R.beta)),w(R.status),R.sign>0?w(R.Estatus):L"\u2014"};
    addRow(l,i++,v); }
  SendMessageW(l,WM_SETREDRAW,TRUE,0);
  // layer statistics: every layer with at least one cycle, plus totals of the pairs (t,k) with D > 0
  HWND s=H[ILAYS]; SendMessageW(s,WM_SETREDRAW,FALSE,0); ListView_DeleteAllItems(s); std::map<int,std::array<int,3>> cnt; for(auto& c:j.cyc){ auto& x=cnt[c.R.L]; x[c.R.sign>0?0:1]++; x[2]+=c.R.native; }
  double la=log2((double)j.a); int row=0;
  for(int L=j.Lmin;L<=j.Lmax;L++){ auto it=cnt.find(L); if(it==cnt.end()&&L!=j.Lmin&&L!=j.Lmax) continue; int pp=0,np=0; for(int t=1;t<L;t++){ int k=L-t; if(k>t*la) pp++; else if(k>=t) np++; }
    int p=0,n=0,na=0; if(it!=cnt.end()){ p=it->second[0]; n=it->second[1]; na=it->second[2]; }
    addRow(s,row++,{std::to_wstring(L),std::to_wstring(pp),std::to_wstring(np),std::to_wstring(p),std::to_wstring(n),std::to_wstring(na)}); }
  SendMessageW(s,WM_SETREDRAW,TRUE,0);
  text(IREP,w(fullReport(j))); size_t pos=0; for(auto& c:j.cyc) pos+=c.R.sign>0; char b[32]; snprintf(b,32,"%.3f",j.sec);
  text(ISTAT,L"System "+std::to_wstring(j.a)+L"n+"+std::to_wstring(j.b)+L"  |  layers "+std::to_wstring(j.Lmin)+L"\u2013"+std::to_wstring(j.Lmax)+L"  |  effective nuclei: "+std::to_wstring(j.cyc.size())+L" ("+std::to_wstring(pos)+L" positive, "+std::to_wstring(j.cyc.size()-pos)+L" negative)  |  elapsed: "+w(b)+L" s"+(j.err.size()?L"  |  ERROR: "+w(j.err):L""));
  text(ILAY,L"Progress: 100 %  \u2014  all layers "+std::to_wstring(j.Lmin)+L".."+std::to_wstring(j.Lmax)+L" complete"); SendMessageW(H[IBAR],PBM_SETPOS,1000,0);
  EnableWindow(H[ICOPY],TRUE); EnableWindow(H[ICSV],TRUE); EnableWindow(H[IJSON],TRUE); }
static void start(){ long long a,b; int Lmin,Lmax; if(!readSpec(a,b,Lmin,Lmax)) return; clearResults();
  J.reset(new Job); J->a=a; J->b=b; J->Lmin=Lmin; J->Lmax=Lmax; int s=(int)SendMessageW(H[ISG],CB_GETCURSEL,0,0); J->sign=s==0?1:s==1?-1:0; J->native=SendMessageW(H[IKIND],CB_GETCURSEL,0,0)==1;
  text(ISTAT,L"Scan started: system "+std::to_wstring(a)+L"n+"+std::to_wstring(b)+L", L = "+std::to_wstring(Lmin)+L".."+std::to_wstring(Lmax)); text(ILAY,L"Progress: 0 %");
  setBusy(true); T0=GetTickCount(); J->th=std::thread(work,J.get()); SetTimer(W,1,200,0); }
static void startRec(){ long long a,b; int Lmin,Lmax; if(!readSpec(a,b,Lmin,Lmax)) return; J.reset(new Job); J->a=a; J->b=b; J->rec=true; J->sign=0; J->Lmin=Lmin; J->Lmax=Lmax;
  text(IRECNOTE,L"Calculating the recommended depth (largest L finished within 3 s)..."); setBusy(true); T0=GetTickCount(); J->th=std::thread(recWork,J.get()); SetTimer(W,1,200,0); }
static void stop(){ if(!running||!J) return; J->stop=true; if(J->child) TerminateProcess(J->child,1); text(ISTAT,L"Stop requested \u2014 ending the search..."); }
static void tick(){ if(!running) return; Job& j=*J; double el=(GetTickCount()-T0)/1000.0; wchar_t b[64]; swprintf(b,64,L"%.1f s",el);
  wstring st,pf; { std::lock_guard<std::mutex> g(j.mx); st=j.stage; pf=j.prog; }
  double f=0; if(!pf.empty()){ HANDLE h=CreateFileW(pf.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,0,OPEN_EXISTING,0,0);
    if(h!=INVALID_HANDLE_VALUE){ char c[64]={0}; DWORD n=0; ReadFile(h,c,63,&n,0); CloseHandle(h); f=atof(c); if(!(f>=0&&f<=1)) f=0; } }
  if(!j.done){ double tot=(j.phase+f)/j.nphase; if(tot>1) tot=1; SendMessageW(H[IBAR],PBM_SETPOS,(int)(tot*1000),0);
    if(!j.rec){ wchar_t m[200]; if(tot>0.02&&el>2){ double left=el*(1-tot)/tot; swprintf(m,200,left<90?L"Progress: %.1f %%  \u2014  about %.0f s left":L"Progress: %.1f %%  \u2014  about %.0f min left",tot*100,left<90?left:left/60); }
      else swprintf(m,200,L"Progress: %.1f %%",tot*100); text(ILAY,m); } if(j.rec) text(IRECNOTE,L"Calculating the recommended depth: "+st+L"  ("+b+L")"); else text(ISTAT,L"Scanning system a="+std::to_wstring(j.a)+L", b="+std::to_wstring(j.b)+L", L = "+std::to_wstring(j.Lmin)+L".."+std::to_wstring(j.Lmax)+L": "+st+L"  ("+b+L")"); return; }
  KillTimer(W,1); if(j.th.joinable()) j.th.join(); setBusy(false);
  if(j.rec){ if(j.stop) text(IRECNOTE,L"Operation stopped."); else { wchar_t m[200]; swprintf(m,200,L"Recommended Lmax = %d (both signs in %.1f s).",j.recL,j.recSec); text(IRECNOTE,m); if(j.recL>0) text(ILMAX,std::to_wstring(j.recL)); } return; }
  if(j.stop){ text(ISTAT,L"Operation stopped; no incomplete result was reported."); text(ILAY,L"Stopped"); SendMessageW(H[IBAR],PBM_SETPOS,0,0); return; }
  if(!j.err.empty()){ // never show a failed search as complete
    ListView_DeleteAllItems(H[ILIST]); ListView_DeleteAllItems(H[ILAYS]); text(IREP,L"");
    SendMessageW(H[IBAR],PBM_SETSTATE,PBST_ERROR,0); text(ILAY,L"FAILED \u2014 no layer range is certified");
    wstring m=L"The search did not finish, so no result is shown (a partial list could miss cycles).\r\n\r\nReason: "+w(j.err)+L"\r\n\r\nTry a smaller Lmax.";
    text(ISTAT,L"SEARCH FAILED: "+w(j.err)+L" \u2014 no result is shown."); if(!autoRun) MessageBoxW(W,m.c_str(),TITLE,MB_OK|MB_ICONERROR); return; }
  fill(); if(autoRun&&ListView_GetItemCount(H[ILIST])>1) ListView_SetItemState(H[ILIST],1,LVIS_SELECTED,LVIS_SELECTED); }
static bool writeFile(const wchar_t* f,const string& d){ HANDLE h=CreateFileW(f,GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0); if(h==INVALID_HANDLE_VALUE) return false; DWORD n=0; bool ok=WriteFile(h,d.data(),(DWORD)d.size(),&n,0)&&n==d.size(); CloseHandle(h); return ok; }
static string csv(Job& j){ string s="# NO-MM pure Mersenne nuclei scanner (hybrid engine): a="+std::to_string(j.a)+" b="+std::to_string(j.b)+" sign="+std::to_string(j.sign)+" L="+std::to_string(j.Lmin)+".."+std::to_string(j.Lmax)+" native_only="+std::to_string(j.native)+"\n";
  string hd=csvHeader(); hd.pop_back(); s+=hd+",cycle_odd_elements\n"; for(auto& c:j.cyc){ string r=csvRow(j.a,j.b,c.R); r.pop_back(); s+=r+",\""+chain(c.R,1000000)+"\"\n"; } return s; }
static string jstr(const string& x){ return "\""+x+"\""; }
static string json(Job& j){ string s="{\n  \"system\": {\"a\": "+std::to_string(j.a)+", \"b\": "+std::to_string(j.b)+", \"h\": 2, \"r\": "+std::to_string(mersR(j.a))+", \"pure\": true},\n  \"layers\": ["+std::to_string(j.Lmin)+", "+std::to_string(j.Lmax)+"],\n  \"sign\": "+std::to_string(j.sign)+", \"native_only\": "+(j.native?"true":"false")+",\n  \"elapsed_seconds\": "+std::to_string(j.sec)+",\n  \"effective_nuclei\": [\n";
  for(size_t i=0;i<j.cyc.size();i++){ auto& R=j.cyc[i].R; string el; for(size_t k=0;k<R.els.size();k++){ if(k) el+=", "; el+=S(R.els[k]*R.sign); }
    string q; for(size_t k=0;k<R.Q.size();k++){ if(k) q+=", "; q+=std::to_string(R.Q[k]); }
    s+="    {\"nucleus\": "+nucleus(R)+", \"sign\": "+std::to_string(R.sign)+", \"L\": "+std::to_string(R.L)+", \"t\": "+std::to_string(R.t)+", \"k\": "+std::to_string(R.k)+", \"Q\": ["+q+"], \"cycle\": ["+el+"], \"D\": "+jstr(S(R.D))+", \"N\": "+jstr(S(R.N))+", \"Cbar\": "+jstr(S(R.Cbar))+", \"C\": "+jstr(S(R.C))+", \"channel\": "+jstr(R.channel)
      +", \"m_Q\": "+(R.hasFam?jstr(S(R.mQ)):"null")+", \"E_Q\": "+(R.hasFam?jstr(S(R.E)):"null")+", \"E_status\": "+jstr(R.Estatus)+", \"lock_pass\": "+(R.lockPass?"true":"false")+", \"beta\": "+jstr(S(R.beta))+", \"native\": "+(R.native?"true":"false")+", \"status\": "+jstr(R.status)+"}"+(i+1<j.cyc.size()?",":"")+"\n"; }
  return s+"  ]\n}\n"; }
static void save(bool js){ if(!J||!J->done||J->rec) return; wchar_t f[1024]; swprintf(f,1024,L"no_mm_results_%lldn_%lld.%ls",J->a,J->b,js?L"json":L"csv");
  OPENFILENAMEW o{sizeof o}; o.hwndOwner=W; o.lpstrFilter=js?L"JSON\0*.json\0":L"CSV\0*.csv\0"; o.lpstrFile=f; o.nMaxFile=1024; o.lpstrDefExt=js?L"json":L"csv"; o.Flags=OFN_OVERWRITEPROMPT|OFN_PATHMUSTEXIST;
  if(GetSaveFileNameW(&o)){ if(writeFile(f,js?json(*J):csv(*J))) text(ISTAT,wstring(js?L"JSON":L"CSV")+L" file saved: "+f); else MessageBoxW(W,L"Unable to save",TITLE,MB_OK|MB_ICONERROR); } }
static void copyReport(){ wstring t=w(fullReport(*J)); if(!OpenClipboard(W)) return; EmptyClipboard(); HGLOBAL g=GlobalAlloc(GMEM_MOVEABLE,(t.size()+1)*2); memcpy(GlobalLock(g),t.c_str(),(t.size()+1)*2); GlobalUnlock(g); SetClipboardData(CF_UNICODETEXT,g); CloseClipboard(); text(ISTAT,L"The report was copied to the clipboard."); }
static void detail(int i){ if(!J||i<0||i>=(int)J->cyc.size()) return; text(IREP,w(reportText(J->a,J->b,J->cyc[i].R,i+1))); TabCtrl_SetCurSel(H[ITAB],1); ShowWindow(H[ILIST],SW_HIDE); ShowWindow(H[ILAYS],SW_HIDE); ShowWindow(H[IREP],SW_SHOW); }

static HWND mk(int id,const wchar_t* cls,const wchar_t* t,DWORD st,DWORD ex=0,HFONT f=0){ HWND h=CreateWindowExW(ex,cls,t,WS_CHILD|WS_VISIBLE|st,0,0,10,10,W,(HMENU)(INT_PTR)id,HI,0); SendMessageW(h,WM_SETFONT,(WPARAM)(f?f:F),TRUE); H[id]=h; return h; }
static const int HEAD=62;
static void layout(){ RECT rc; GetClientRect(W,&rc); int wd=rc.right,ht=rc.bottom; auto put=[](int id,int x,int y,int cx,int cy){ MoveWindow(H[id],px(x),px(y),px(cx),px(cy),TRUE); };
  const int x=14,lw=128,cx=x+lw+8,cw=392-lw-8,gw=404; int y0=HEAD+8,y=y0;
  put(G1,x-6,y,gw,222); y+=24; put(LA,x+2,y+3,lw,20); put(IA,cx,y,44,24); put(IAV,cx+48,y,cw-46,24); y+=30;
  put(LH,x+2,y+3,lw,20); put(IH,cx,y,56,300); put(IREF,cx+62,y-1,cw-62,27); y+=30;
  put(LNB,x+2,y+3,lw,20); put(INB,cx,y,96,24); put(ISHOW,cx+102,y-1,cw-102,27); y+=30;
  put(LB,x+2,y+3,lw,20); put(IB,cx,y,cw,300); y+=30;
  put(LSG,x+2,y+3,lw,20); put(ISG,cx,y,118,300); put(IKIND,cx+124,y,cw-124,300); y+=32;
  put(ICHK,x+2,y,386,40);
  y=y0+228; put(G2,x-6,y,gw,104); y+=24; put(LLMIN,x+2,y+3,40,20); put(ILMIN,x+44,y,146,24); put(LLMAX,x+204,y+3,40,20); put(ILMAX,x+246,y,142,24); y+=30; put(IREC,x+2,y,386,27); y+=31; put(IRECNOTE,x+2,y,386,18);
  y=y0+338; put(G3,x-6,y,gw,146); y+=24; put(IGO,x+2,y,188,34); put(ISTOP,x+200,y,188,34); y+=40; put(IBAR,x+2,y,386,20); y+=24; put(ILAY,x+2,y,386,20); y+=24; put(ICOPY,x+2,y,188,28); put(ICLR,x+200,y,188,28);
  y=y0+490; put(G4,x-6,y,gw,62); y+=24; put(ICSV,x+2,y,188,28); put(IJSON,x+200,y,188,28);
  int rx=424, rw=MulDiv(wd,96,dpi)-rx-10, rh=MulDiv(ht,96,dpi)-HEAD-8-10; put(ISTAT,rx+6,HEAD+8,rw-12,34); put(ITAB,rx,HEAD+46,rw,rh-38);
  put(ILIST,rx+8,HEAD+76,rw-16,rh-76); put(IREP,rx+8,HEAD+76,rw-16,rh-76); put(ILAYS,rx+8,HEAD+76,rw-16,rh-76); InvalidateRect(W,0,TRUE); }
static void drawBtn(DRAWITEMSTRUCT* d){ bool go=d->CtlID==IGO; bool en=IsWindowEnabled(d->hwndItem); COLORREF bg= go? (en?RGB(14,110,100):RGB(160,200,195)) : (en?RGB(200,60,70):RGB(225,170,175));
  HBRUSH b=CreateSolidBrush(bg); FillRect(d->hDC,&d->rcItem,b); DeleteObject(b); SetBkMode(d->hDC,TRANSPARENT); SetTextColor(d->hDC,RGB(255,255,255)); SelectObject(d->hDC,FB);
  DrawTextW(d->hDC,go?L"Start scan":L"Stop scan",-1,&d->rcItem,DT_CENTER|DT_VCENTER|DT_SINGLELINE); if(d->itemState&ODS_FOCUS){ RECT r=d->rcItem; InflateRect(&r,-3,-3); DrawFocusRect(d->hDC,&r); } }
static LRESULT CALLBACK proc(HWND h,UINT u,WPARAM a,LPARAM l){ switch(u){
  case WM_SIZE: if(H[IREP]) layout(); return 0;
  case WM_GETMINMAXINFO: ((MINMAXINFO*)l)->ptMinTrackSize={px(960),px(690)}; return 0;
  case WM_PAINT: { PAINTSTRUCT ps; HDC dc=BeginPaint(h,&ps); RECT rc; GetClientRect(h,&rc); RECT hd{0,0,rc.right,px(HEAD)}; HBRUSH b=CreateSolidBrush(RGB(24,48,74)); FillRect(dc,&hd,b); DeleteObject(b);
      RECT bar{px(416),px(HEAD+6),px(419),rc.bottom-px(8)}; HBRUSH g=CreateSolidBrush(RGB(210,214,218)); FillRect(dc,&bar,g); DeleteObject(g);
      SetBkMode(dc,TRANSPARENT); SetTextColor(dc,RGB(255,255,255)); SelectObject(dc,FH); RECT t{px(16),px(6),rc.right,px(36)}; DrawTextW(dc,L"NO-MM Pure Mersenne Nuclei Scanner",-1,&t,DT_LEFT|DT_SINGLELINE);
      SelectObject(dc,FS); RECT t2{px(16),px(36),rc.right,px(58)}; DrawTextW(dc,L"Hybrid-tree engine (complete up to Lmax, both signs) with the effective-nuclei report \u2014 pure Mersenne systems a = 2^r \u2212 1 (r = 2..63), h = 2, gcd(a,b) = 1",-1,&t2,DT_LEFT|DT_SINGLELINE);
      EndPaint(h,&ps); return 0; }
  case WM_DRAWITEM: drawBtn((DRAWITEMSTRUCT*)l); return TRUE;
  case WM_TIMER: if(a==7){ KillTimer(h,7); TabCtrl_SetCurSel(H[ITAB],2); NMHDR nm{H[ITAB],ITAB,TCN_SELCHANGE}; SendMessageW(h,WM_NOTIFY,ITAB,(LPARAM)&nm); return 0; } tick(); return 0;
  case WM_CTLCOLORBTN: return (LRESULT)BRW;
  case WM_CTLCOLORSTATIC: { HWND c=(HWND)l; HDC dc=(HDC)a; SetBkMode(dc,TRANSPARENT);
      if(c==H[ICHK]){ SetTextColor(dc,chkBad?RGB(200,30,30):RGB(20,120,60)); return (LRESULT)BRW; } if(c==H[ILAY]){ SetTextColor(dc,RGB(200,30,30)); return (LRESULT)BRW; }
      if(c==H[ISTAT]){ return (LRESULT)BRST; } if(c==H[IRECNOTE]){ SetTextColor(dc,RGB(90,90,90)); return (LRESULT)BRW; } return (LRESULT)BRW; }
  case WM_COMMAND: { int id=LOWORD(a), code=HIWORD(a);
      if(id==IGO) start(); else if(id==ISTOP) stop(); else if(id==IREC) startRec(); else if(id==IREF||id==ISHOW) refreshB(); else if(id==ICLR) clearResults(); else if(id==ICOPY) copyReport(); else if(id==ICSV) save(false); else if(id==IJSON) save(true);
      else if(id==IA&&code==EN_CHANGE&&H[ICHK]) refreshB(); return 0; }
  case WM_NOTIFY: { auto n=(NMHDR*)l; if(n->idFrom==ITAB&&n->code==TCN_SELCHANGE){ int s=TabCtrl_GetCurSel(H[ITAB]); ShowWindow(H[ILIST],s==0?SW_SHOW:SW_HIDE); ShowWindow(H[IREP],s==1?SW_SHOW:SW_HIDE); ShowWindow(H[ILAYS],s==2?SW_SHOW:SW_HIDE);
        if(s==1&&J&&J->done&&!J->rec) text(IREP,w(fullReport(*J))); }
      if(n->idFrom==ILIST&&n->code==NM_DBLCLK){ detail(((NMITEMACTIVATE*)l)->iItem); } return 0; }
  case WM_DESTROY: if(J){ J->stop=true; if(J->child) TerminateProcess(J->child,1); if(J->th.joinable()) J->th.join(); } PostQuitMessage(0); return 0; }
  return DefWindowProcW(h,u,a,l); }

static FILE* PROGF=0; static DWORD PROGT=0;
static void progWrite(double f){ DWORD t=GetTickCount(); if(f<1&&t-PROGT<150) return; PROGT=t; rewind(PROGF); fprintf(PROGF,"%.6f          \n",f); fflush(PROGF); }
static int hybMode(int n,wchar_t** v){   // child: --hyb <outfile> <progressfile> a b_lo b_hi sign L [native]
  if(n<4) return 2; HYBOUT=_wfopen(v[2],L"wb"); if(!HYBOUT) return 4; setvbuf(HYBOUT,0,_IOFBF,1<<16); freopen("NUL","w",stderr);
  PROGF=_wfopen(v[3],L"wb"); if(PROGF) HYB_PROGRESS=progWrite;
  std::vector<string> s; for(int i=4;i<n;i++){ wstring x=v[i]; s.push_back(string(x.begin(),x.end())); }
  std::vector<char*> av; av.push_back((char*)"hyb"); for(auto& x:s) av.push_back((char*)x.c_str()); av.push_back(0);
  int r=hyb_main((int)av.size()-1,av.data()); fprintf(HYBOUT,"END\n"); fclose(HYBOUT); if(PROGF) fclose(PROGF); return r; }
static int cli(int n,wchar_t** v){ if(n<9) return 2; J.reset(new Job); J->a=_wtoi64(v[2]); J->b=_wtoi64(v[3]); J->sign=_wtoi(v[4]); J->Lmin=_wtoi(v[5]); J->Lmax=_wtoi(v[6]); J->native=_wtoi(v[7])!=0;
  string why=pureWhy(J->a,J->b); if(!why.empty()){ writeFile(v[8],"# refused: not a pure Mersenne system: "+why+"\n"); return 5; }
  work(J.get()); if(!J->err.empty()){ writeFile(v[8],"# FAILED: "+J->err+" (no result: the search did not finish)\n"); return 6; } string d=csv(*J); d+="# elapsed "+std::to_string(J->sec)+" s"+(J->err.size()?" ERROR "+J->err:"")+"\n"; return writeFile(v[8],d)?0:3; }

int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,PWSTR,int show){
  int n; wchar_t** v=CommandLineToArgvW(GetCommandLineW(),&n);
  if(n>1&&!wcscmp(v[1],L"--hyb")) return hybMode(n,v);
  if(n>1&&!wcscmp(v[1],L"--cli")) return cli(n,v);
  HI=hi; HDC dc=GetDC(0); dpi=GetDeviceCaps(dc,LOGPIXELSX); ReleaseDC(0,dc);
  INITCOMMONCONTROLSEX ic{sizeof ic,ICC_LISTVIEW_CLASSES|ICC_PROGRESS_CLASS|ICC_STANDARD_CLASSES|ICC_TAB_CLASSES|ICC_UPDOWN_CLASS}; InitCommonControlsEx(&ic);
  F=CreateFontW(-px(15),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI"); FB=CreateFontW(-px(16),0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
  FH=CreateFontW(-px(22),0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI"); FS=CreateFontW(-px(13),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
  FM=CreateFontW(-px(14),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,FIXED_PITCH,L"Consolas");
  BRW=CreateSolidBrush(RGB(255,255,255)); BRST=CreateSolidBrush(RGB(228,242,240));
  WNDCLASSW c{}; c.lpfnWndProc=proc; c.hInstance=hi; c.lpszClassName=L"PureMersenneNucleiScanner"; c.hCursor=LoadCursor(0,IDC_ARROW); c.hIcon=LoadIcon(0,IDI_APPLICATION); c.hbrBackground=BRW; RegisterClassW(&c);
  W=CreateWindowExW(WS_EX_CONTROLPARENT,c.lpszClassName,TITLE,WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,px(1100),px(700),0,0,hi,0);
  mk(G1,L"BUTTON",L"1. Define the system (pure Mersenne only)",BS_GROUPBOX,WS_EX_TRANSPARENT,FB); mk(G2,L"BUTTON",L"2. Layer range",BS_GROUPBOX,WS_EX_TRANSPARENT,FB); mk(G3,L"BUTTON",L"3. Run",BS_GROUPBOX,WS_EX_TRANSPARENT,FB); mk(G4,L"BUTTON",L"4. Export results",BS_GROUPBOX,WS_EX_TRANSPARENT,FB);
  mk(LA,L"STATIC",L"Exponent r (2\u201363)",0); mk(IA,L"EDIT",L"3",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE); SendMessageW(H[IA],EM_SETLIMITTEXT,2,0);
  mk(IAV,L"STATIC",L"",SS_CENTERIMAGE,0,FS);
  mk(IREF,L"BUTTON",L"Refresh b list",WS_TABSTOP); mk(LH,L"STATIC",L"Divisor h",0); mk(IH,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_DISABLED); SendMessageW(H[IH],CB_ADDSTRING,0,(LPARAM)L"2"); SendMessageW(H[IH],CB_SETCURSEL,0,0);
  mk(LNB,L"STATIC",L"b options shown",0); mk(INB,L"EDIT",L"15",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE); mk(ISHOW,L"BUTTON",L"Show",WS_TABSTOP);
  mk(LB,L"STATIC",L"Legal value b",0); mk(IB,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST|WS_VSCROLL);
  mk(LSG,L"STATIC",L"Cycles",0); mk(ISG,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST); for(auto s:{L"positive",L"negative",L"both signs"}) SendMessageW(H[ISG],CB_ADDSTRING,0,(LPARAM)s); SendMessageW(H[ISG],CB_SETCURSEL,0,0);
  mk(IKIND,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST); for(auto s:{L"all",L"native only"}) SendMessageW(H[IKIND],CB_ADDSTRING,0,(LPARAM)s); SendMessageW(H[IKIND],CB_SETCURSEL,0,0);
  mk(ICHK,L"STATIC",L"",0);
  mk(LLMIN,L"STATIC",L"Lmin",0); mk(ILMIN,L"EDIT",L"2",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE); mk(LLMAX,L"STATIC",L"Lmax",0); mk(ILMAX,L"EDIT",L"300",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE);
  mk(IREC,L"BUTTON",L"Calculate recommended depth",WS_TABSTOP); mk(IRECNOTE,L"STATIC",L"",0);
  mk(IGO,L"BUTTON",L"Start scan",WS_TABSTOP|BS_OWNERDRAW); mk(ISTOP,L"BUTTON",L"Stop scan",WS_TABSTOP|BS_OWNERDRAW|WS_DISABLED);
  mk(IBAR,PROGRESS_CLASSW,L"",0); SendMessageW(H[IBAR],PBM_SETRANGE32,0,1000); mk(ILAY,L"STATIC",L"Progress: 0 %",SS_CENTER,0,FB);
  mk(ICOPY,L"BUTTON",L"Copy report",WS_TABSTOP|WS_DISABLED); mk(ICLR,L"BUTTON",L"Clear results",WS_TABSTOP);
  mk(ICSV,L"BUTTON",L"Save CSV",WS_TABSTOP|WS_DISABLED); mk(IJSON,L"BUTTON",L"Save JSON",WS_TABSTOP|WS_DISABLED);
  mk(ISTAT,L"STATIC",L"No scan has been started yet.",SS_CENTERIMAGE);
  mk(ITAB,WC_TABCONTROLW,L"",WS_CLIPSIBLINGS); { const wchar_t* tb[]={L"Effective nuclei",L"Detailed report",L"Layer statistics"}; for(int i=0;i<3;i++){ TCITEMW t{}; t.mask=TCIF_TEXT; t.pszText=(LPWSTR)tb[i]; SendMessageW(H[ITAB],TCM_INSERTITEMW,i,(LPARAM)&t); } }
  mk(ILIST,WC_LISTVIEWW,L"",WS_TABSTOP|LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS,WS_EX_CLIENTEDGE); ListView_SetExtendedListViewStyle(H[ILIST],LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
  { const wchar_t* hd[]={L"#",L"Nucleus",L"L",L"(t,k)",L"Q",L"Cycle (odd elements)",L"C channel",L"Type",L"\u03b2",L"Status",L"C-defect"}; int wd[]={40,90,50,70,160,360,80,75,50,120,170};
    for(int i=0;i<11;i++){ LVCOLUMNW q{}; q.mask=LVCF_TEXT|LVCF_WIDTH|LVCF_FMT; q.fmt=i==5||i==4?LVCFMT_LEFT:LVCFMT_CENTER; q.cx=px(wd[i]); q.pszText=(LPWSTR)hd[i]; SendMessageW(H[ILIST],LVM_INSERTCOLUMNW,i,(LPARAM)&q); } }
  mk(IREP,L"EDIT",L"",WS_VSCROLL|WS_HSCROLL|ES_MULTILINE|ES_READONLY|ES_AUTOHSCROLL|ES_AUTOVSCROLL,WS_EX_CLIENTEDGE,FM); ShowWindow(H[IREP],SW_HIDE);
  mk(ILAYS,WC_LISTVIEWW,L"",LVS_REPORT|LVS_SINGLESEL,WS_EX_CLIENTEDGE); ListView_SetExtendedListViewStyle(H[ILAYS],LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES); ShowWindow(H[ILAYS],SW_HIDE);
  { const wchar_t* hd[]={L"L",L"pairs (t,k) with D > 0",L"pairs with D < 0, k \u2265 t",L"positive cycles",L"negative cycles",L"native"}; int wd[]={60,170,190,130,130,80};
    for(int i=0;i<6;i++){ LVCOLUMNW q{}; q.mask=LVCF_TEXT|LVCF_WIDTH|LVCF_FMT; q.fmt=LVCFMT_CENTER; q.cx=px(wd[i]); q.pszText=(LPWSTR)hd[i]; SendMessageW(H[ILAYS],LVM_INSERTCOLUMNW,i,(LPARAM)&q); } }
  refreshB(); layout(); ShowWindow(W,show);
  if(n>2&&!wcscmp(v[1],L"--auto")) text(ILMAX,v[2]);
  if(n>3&&!wcscmp(v[1],L"--auto")) text(IA,v[3]);
  if(n>2&&!wcscmp(v[1],L"--setr")) text(IA,v[2]);
  if(n>1&&!wcscmp(v[1],L"--auto")){ autoRun=true; SendMessageW(H[ISG],CB_SETCURSEL,2,0); SendMessageW(H[IB],CB_SETCURSEL,2,0); PostMessageW(W,WM_COMMAND,IGO,0); }
  if(n>1&&!wcscmp(v[1],L"--autorec")) PostMessageW(W,WM_COMMAND,IREC,0);
  if(n>1&&!wcscmp(v[1],L"--autotab")){ autoRun=true; SendMessageW(H[ISG],CB_SETCURSEL,2,0); SendMessageW(H[IB],CB_SETCURSEL,2,0); PostMessageW(W,WM_COMMAND,IGO,0); SetTimer(W,7,6000,0); }
  MSG m; while(GetMessageW(&m,0,0,0)>0) if(!IsDialogMessageW(W,&m)){ TranslateMessage(&m); DispatchMessageW(&m); }
  if(J){ J->stop=true; if(J->child) TerminateProcess(J->child,1); if(J->th.joinable()) J->th.join(); } return 0; }
