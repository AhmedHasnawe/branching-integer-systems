// main.cpp -- "ماسح دورات أنظمة ميرسين النقية" : Windows window (Arabic) for a = 2^r - 1, h = 2.
// Method 1: peak (maximum) tracer, complete for every layer for cycles with maximum <= B (mcore.hpp).
// Method 2: hybrid tree hyb.c (complete for L <= Lmax), run as a child process of this exe ("--hyb ...").
// Command line test: MersenneScanner.exe --cli a b_lo b_hi sign(0 both,1,-1) B Lmax(0 = no hybrid) out.csv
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
#include <map>
#include <memory>
#include <sstream>
#include "mcore.hpp"
extern "C" int hyb_main(int,char**);
extern "C" { FILE* HYBOUT=0; }
using std::wstring; using std::string;
enum{ IA=100,IBLO,IBHI,ISG,IKIND,IB,IHYB,IL,IGO,IBAR,IST,ICYC,IVER,ISAVE,IDET };
static HWND W,H[200],lab[10]; static HFONT F; static int dpi=96; static HINSTANCE HI;
static const wchar_t* TITLE=L"ماسح دورات أنظمة ميرسين النقية  a = 2^r − 1";
static int px(int x){ return MulDiv(x,dpi,96); }
static wstring w(const string& s){ return wstring(s.begin(),s.end()); }
static wstring ltr(const wstring& s){ return L"\u202A"+s+L"\u202C"; }
static wstring num(u64 x){ wstring s=std::to_wstring(x); for(int i=(int)s.size()-3;i>0;i-=3) s.insert(i,L","); return ltr(s); }
static const long AS[]={3,7,15,31,63,127,255,511,1023,2047,4095,8191};

struct Job{ long a; long blo,bhi; int sign; bool native; u64 B; int L; std::atomic<double> prog{0}; std::atomic<bool> stop{false}, done{false};
  std::mutex mx; std::map<string,MCycle> cyc; wstring stage; string err; double sec=0; u64 starts=0,steps=0; int systems=0,skipped=0; HANDLE child=0;
  std::vector<long> bs; std::thread th; };
static std::unique_ptr<Job> J; static bool running=false, autoRun=false; static std::vector<const MCycle*> CR;

static string key(const MCycle& c){ return std::to_string(c.b0)+"|"+std::to_string(c.sign)+"|"+wordStr(c.word); }
// rebuild a hybrid cycle (reduced b) from its word: n = b C / D computed mod 2^64, then checked by walking the word
static bool fromWord(long a,long b,int s,const std::vector<int>& wd,MCycle& c){ u64 C=0,P2=1,Am=1; int k=0;
  for(size_t i=0;i<wd.size();i++){ C=C*(u64)a; (void)0; }
  // C = sum a^(t-1-i) 2^(d_i)  (mod 2^64), computed by Horner: C_{i+1} = a C_i + 2^{d_i}
  C=0; int d=0; for(size_t i=0;i<wd.size();i++){ C=C*(u64)a+(d<64?(1ULL<<d):0); d+=wd[i]; } k=d;
  for(size_t i=0;i<wd.size();i++) Am*=(u64)a; P2=k<64?(1ULL<<k):0; u64 D=P2-Am; if(s<0) D=Am-P2;   // |D| mod 2^64 (sign known)
  u64 inv=D; for(int i=0;i<6;i++) inv*=2-D*inv; u64 n=(u64)b*C*inv;
  u64 x=n; for(size_t i=0;i<wd.size();i++){ u64 y; int q; if(!stepS(a,b,s,x,y,q)||q!=wd[i]) return false; x=y; } if(x!=n) return false;
  return true; }
static void runHyb(Job& j,int s,const std::vector<long>& bl){   // one child per reduced b list (contiguous pure range when possible)
  wchar_t me[MAX_PATH]; GetModuleFileNameW(0,me,MAX_PATH);
  std::map<long,std::vector<long>> red; for(long b0:j.bs){ Pure p=purify(j.a,b0); if(p.ok) red[p.b].push_back(b0); }
  std::vector<std::pair<long,long>> ranges; for(auto& kv:red) ranges.push_back({kv.first,kv.first});
  if(red.size()>8){ ranges.clear(); ranges.push_back({red.begin()->first,red.rbegin()->first}); }
  for(auto& rg:ranges){ if(j.stop) return;
    // 2027-01-02: the child writes to a temporary file (hybout.h), not to a pipe on stdout: on real Windows a window
    // program can have no valid stdout, and the hybrid then returned nothing.
    wchar_t dir[MAX_PATH],tf[MAX_PATH]; GetTempPathW(MAX_PATH,dir); if(!GetTempFileNameW(dir,L"msh",0,tf)){ j.err="cannot create a temporary file"; return; }
    wchar_t cmd[1600]; swprintf(cmd,1600,L"\"%ls\" --hyb \"%ls\" %ld %ld %ld %d %d%ls",me,tf,j.a,rg.first,rg.second,s,j.L,j.native?L" native":L"");
    STARTUPINFOW si{sizeof si}; PROCESS_INFORMATION pi{};
    if(!CreateProcessW(0,cmd,0,0,FALSE,CREATE_NO_WINDOW,0,0,&si,&pi)){ DeleteFileW(tf); j.err="cannot start hybrid"; return; }
    j.child=pi.hProcess; WaitForSingleObject(pi.hProcess,INFINITE); DWORD code=0; GetExitCodeProcess(pi.hProcess,&code); CloseHandle(pi.hProcess); CloseHandle(pi.hThread); j.child=0;
    string buf; { HANDLE h=CreateFileW(tf,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,0,OPEN_EXISTING,0,0);
      if(h!=INVALID_HANDLE_VALUE){ char tmp[65536]; DWORD n; while(ReadFile(h,tmp,sizeof tmp,&n,0)&&n) buf.append(tmp,n); CloseHandle(h); } }
    DeleteFileW(tf);
    if(j.stop) return; if(code!=0){ j.err="hybrid stopped with code "+std::to_string(code); } else if(buf.find("END")==string::npos){ j.err="hybrid gave no end mark (output lost)"; }
    std::istringstream in(buf); string line;
    while(std::getline(in,line)){ if(line.size()<2||line[0]!='W') continue; std::istringstream ls(line.substr(2)); long a,b; int sg,t,k; ls>>a>>b>>sg>>t>>k; std::vector<int> wd(t); for(auto& q:wd) ls>>q;
      auto it=red.find(b); if(it==red.end()) continue;
      for(long b0:it->second){ long scale=b0/b; MCycle c; c.b0=b0; c.sign=sg; c.t=t; c.k=k; c.word=wd; c.byHyb=true;
        if(fromWord(a,b,sg,wd,c)){ u64 x; { // exact elements available
            u64 C=0; int d=0; for(int i=0;i<t;i++){ C=C*(u64)a+(d<64?(1ULL<<d):0); d+=wd[i]; } u64 Am=1; for(int i=0;i<t;i++) Am*=(u64)a; u64 P2=k<64?(1ULL<<k):0; u64 D=sg>0?P2-Am:Am-P2; u64 inv=D; for(int i=0;i<6;i++) inv*=2-D*inv; x=(u64)b*C*inv; }
          MCycle e=buildCycle(a,b,sg,x,b0,scale); e.byHyb=true; c=e; }
        else { c.min=c.max=0; c.beta=0; c.f=0; }
        if(j.native && scale!=1) continue;
        std::lock_guard<std::mutex> g(j.mx); string kk=key(c); auto f=j.cyc.find(kk); if(f!=j.cyc.end()) f->second.byHyb=true; else j.cyc[kk]=c; } } } }
static void work(Job* jp){ Job& j=*jp; DWORD t0=GetTickCount();
  for(long b=j.blo;b<=j.bhi;b+=2) j.bs.push_back(b);
  int nsg=j.sign==0?2:1; double total=(double)j.bs.size()*nsg*(j.L>0?2:1), doneU=0;
  for(int s:{1,-1}){ if((j.sign>0&&s<0)||(j.sign<0&&s>0)) continue;
    for(long b0:j.bs){ if(j.stop) break; Pure p=purify(j.a,b0); if(!p.ok){ j.skipped++; doneU+=1; continue; } if(j.native&&p.scale!=1){ doneU+=1; continue; }
      if(s>0) j.systems++;
      { std::lock_guard<std::mutex> g(j.mx); j.stage=L"متتبع القمة: "+ltr(std::to_wstring(j.a)+L"n+"+std::to_wstring(b0))+(s>0?L"، الدورات الموجبة":L"، الدورات السالبة"); }
      std::atomic<double> pr{0}; PeakRun R; R.a=j.a; R.b=p.b; R.b0=b0; R.scale=p.scale; R.r=mersR(j.a); R.s=s; R.B=j.B; R.prog=&pr; R.stop=&j.stop;
      std::thread mon([&]{ while(!j.done && pr<1.0 && !j.stop){ j.prog=(doneU+pr)/total; Sleep(100); } }); R.run(); mon.join();
      j.starts+=R.starts; j.steps+=R.steps; doneU+=1; j.prog=doneU/total;
      std::lock_guard<std::mutex> g(j.mx); for(auto& c:R.out){ if(j.native&&c.f!=1) continue; j.cyc[key(c)]=c; } } }
  if(j.L>0) for(int s:{1,-1}){ if((j.sign>0&&s<0)||(j.sign<0&&s>0)||j.stop) continue;
    { std::lock_guard<std::mutex> g(j.mx); j.stage=wstring(L"الهجين حتى ")+ltr(L"L = "+std::to_wstring(j.L))+(s>0?L"، الدورات الموجبة":L"، الدورات السالبة"); }
    runHyb(j,s,j.bs); doneU+=(double)j.bs.size(); j.prog=doneU/total; }
  j.sec=(GetTickCount()-t0)/1000.0; j.done=true; }

static int geti(int id,long long& v){ wchar_t b[40]; GetWindowTextW(H[id],b,40); wchar_t* e; v=wcstoll(b,&e,10); return !b[0]||*e? 0:1; }
static void text(int id,const wstring& s){ SetWindowTextW(H[id],s.c_str()); }
static void addRow(HWND l,int i,const wstring* v,int n){ LVITEMW it{}; it.mask=LVIF_TEXT; it.iItem=i; it.pszText=(LPWSTR)v[0].c_str(); SendMessageW(l,LVM_INSERTITEMW,0,(LPARAM)&it);
  for(int k=1;k<n;k++){ it.iSubItem=k; it.pszText=(LPWSTR)v[k].c_str(); SendMessageW(l,LVM_SETITEMTEXTW,i,(LPARAM)&it); } }
static void fillCycles(){ HWND l=H[ICYC]; SendMessageW(l,WM_SETREDRAW,FALSE,0); ListView_DeleteAllItems(l); CR.clear();
  std::lock_guard<std::mutex> g(J->mx); for(auto& kv:J->cyc) CR.push_back(&kv.second);
  std::sort(CR.begin(),CR.end(),[](const MCycle* x,const MCycle* y){ if(x->b0!=y->b0) return x->b0<y->b0; if(x->sign!=y->sign) return x->sign>y->sign; return x->min<y->min; });
  for(size_t i=0;i<CR.size()&&i<20000;i++){ auto& c=*CR[i]; wstring sg=c.sign>0?L"+":L"−";
    wstring v[]={std::to_wstring(c.b0),sg,c.min?num(c.min):L"> 2^64",c.max?num(c.max):L"—",std::to_wstring(c.t+c.k),std::to_wstring(c.t),std::to_wstring(c.k),
      c.f==1?L"أصلية":c.f?L"موروثة":L"؟",c.beta?num(c.beta):L"—",c.byPeak?L"✓":L"",c.byHyb?L"✓":L"",ltr(w(wordStr(c.word)))};
    addRow(l,(int)i,v,12); }
  SendMessageW(l,WM_SETREDRAW,TRUE,0); InvalidateRect(l,0,TRUE); }
static wstring verdict(){ Job& j=*J; std::lock_guard<std::mutex> g(j.mx); size_t n=j.cyc.size(),nat=0,bad=0,hybOnly=0; std::map<long,int> fert;
  for(auto& kv:j.cyc){ auto& c=kv.second; nat+=c.f==1; fert[c.b0]++;
    if(j.L>0){ if(c.byPeak&&!c.byHyb&&c.t+c.k<=j.L) bad++; if(c.byHyb&&!c.byPeak){ if(c.max&&c.max<=j.B) bad++; else hybOnly++; } } }
  wstring s=L"فُحص "+num(j.bs.size())+L" نظامًا (بعد التنقية) في "+ltr(std::to_wstring((int)j.sec))+L" ثانية. وُجدت "+num(n)+L" دورة ("+num(nat)+L" أصلية) في "+num(fert.size())+L" نظامًا. ";
  s+=L"القائمة كاملة لكل الطبقات لكل دورة قمتها ≤ "+num(j.B)+L". ";
  if(j.L>0){ s+=L"وكاملة لكل دورة ذات "+ltr(L"L ≤ "+std::to_wstring(j.L))+L". ";
    s+= bad? L"تنبيه: اختلفت الطريقتان في "+num(bad)+L" دورة! " : L"الطريقتان متفقتان. ";
    if(hybOnly) s+=L"الهجين وجد "+num(hybOnly)+L" دورة قمتها أكبر من B. "; }
  if(j.sign>=0 && j.blo==j.bhi){ long t=firstCase2T(j.a,j.blo,j.B,20000000); if(t>0) s+=L"دورة موجبة كل عناصرها > B تحتاج "+ltr(L"t ≥ "+std::to_wstring(t))+L" (شرط إلياهو). "; }
  if(j.skipped) s+=L"تُركت "+num(j.skipped)+L" قيمة b غير صالحة. ";
  if(j.err.size()) s+=L"خطأ: "+w(j.err);
  return s; }
static void ended(){ running=false; KillTimer(W,1); if(J->th.joinable()) J->th.join(); fillCycles(); text(IGO,L"ابدأ المسح"); SendMessageW(H[IBAR],PBM_SETPOS,1000,0);
  text(IST,J->stop?L"أوقفت المسح قبل اكتماله (النتائج ناقصة).":L"اكتمل المسح."); text(IVER,verdict()); EnableWindow(H[ISAVE],TRUE);
  if(autoRun&&CR.size()>4){ ListView_SetItemState(H[ICYC],4,LVIS_SELECTED|LVIS_FOCUSED,LVIS_SELECTED|LVIS_FOCUSED); } }
static void go(){ if(running){ J->stop=true; if(J->child) TerminateProcess(J->child,1); if(J->th.joinable()) J->th.join(); ended(); return; }
  long long blo,bhi,B,L; int ia=(int)SendMessageW(H[IA],CB_GETCURSEL,0,0);
  if(!geti(IBLO,blo)||!geti(IBHI,bhi)||!geti(IB,B)){ MessageBoxW(W,L"اكتب أعدادًا صحيحة في b وفي B.",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); return; }
  bool hyb=SendMessageW(H[IHYB],BM_GETCHECK,0,0)==BST_CHECKED; if(hyb&&(!geti(IL,L)||L<2||L>4000)){ MessageBoxW(W,L"أقصى L للهجين بين 2 و 4000.",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); return; }
  if(blo%2==0) blo++; if(bhi<blo||blo<1||bhi>1000000){ MessageBoxW(W,L"مدى b: أعداد فردية بين 1 و 1,000,000.",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); return; }
  long a=AS[ia]; if(B<1||(long double)B*a>1.8e19L/4){ MessageBoxW(W,L"B كبير جدًا لهذا a (الحد نحو 4×10^18 / a).",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); return; }
  if(hyb && (long double)bhi*a>1e9L && L>600 && MessageBoxW(W,L"الهجين مع b كبير وعمق كبير قد يطول كثيرًا. هل تتابع؟",TITLE,MB_YESNO|MB_RTLREADING|MB_RIGHT)!=IDYES) return;
  J.reset(new Job); J->a=a; J->blo=blo; J->bhi=bhi; int s=(int)SendMessageW(H[ISG],CB_GETCURSEL,0,0); J->sign=s==1?1:s==2?-1:0;
  J->native=SendMessageW(H[IKIND],CB_GETCURSEL,0,0)==1; J->B=(u64)B; J->L=hyb?(int)L:0;
  ListView_DeleteAllItems(H[ICYC]); CR.clear(); text(IVER,L""); text(IDET,L""); EnableWindow(H[ISAVE],FALSE);
  running=true; text(IGO,L"أوقف المسح"); SendMessageW(H[IBAR],PBM_SETPOS,0,0); J->th=std::thread(work,J.get()); SetTimer(W,1,250,0); }
static size_t lastN=0;
static void tick(){ if(!running) return; if(J->done){ ended(); return; }
  SendMessageW(H[IBAR],PBM_SETPOS,(int)(J->prog*1000),0); wchar_t b[24]; swprintf(b,24,L"%.1f%%",J->prog*100);
  wstring st; size_t n; { std::lock_guard<std::mutex> g(J->mx); st=J->stage; n=J->cyc.size(); } text(IST,L"يعمل الآن: "+st+L". التقدم "+ltr(b)+L". الدورات حتى الآن: "+num(n)+L".");
  if(n!=lastN){ lastN=n; fillCycles(); } }
static string bin(u64 x,int nb){ string s; for(int i=nb-1;i>=0;i--) s+=((x>>i)&1)?'1':'0'; return s; }
static void detail(int i){ if(i<0||i>=(int)CR.size()) return; auto& c=*CR[i]; int r=mersR(J->a); long b=c.b0/(long)std::max<u64>(1,c.f/(c.beta?c.f:1));
  Pure p=purify(J->a,c.b0); string o="system "+std::to_string(J->a)+"n+"+std::to_string(c.b0)+(p.scale!=1?"  = "+std::to_string(p.scale)+" x ("+std::to_string(J->a)+"n+"+std::to_string(p.b)+")":"")
    +",  r = "+std::to_string(r)+",  sign "+(c.sign>0?"+":"-")+"\r\nword from the minimum Q = ("+wordStr(c.word)+"),  t = "+std::to_string(c.t)+",  k = "+std::to_string(c.k)+",  L = "+std::to_string(c.t+c.k)+",  k - r t = "+std::to_string(c.k-r*c.t);
  if(c.min){ o+="\r\nbeta = "+std::to_string(c.beta)+",  inherited factor f = b/beta = "+std::to_string(c.f)+(c.f==1?"  (native)":"")+",  min = "+std::to_string(c.min)+",  max = "+std::to_string(c.max);
    o+="\r\nlast 3r bits of each element |n| (q = letter; '*' = in the falling class |n| == "+string(c.sign>0?"b":"-b")+" mod 2^r):";
    long bb=p.b; u64 mod=1ULL<<r; for(size_t k=0;k<c.els.size()&&k<200;k++){ u64 x=c.els[k]/(u64)p.scale; bool cls= c.sign>0? (x%mod==(u64)(bb%mod)) : ((x+bb)%mod==0);
      o+="\r\n  "+std::to_string(c.els[k])+"   ..."+bin(x,std::min(3*r,62))+"   q = "+std::to_string(c.word[k])+(cls?"  *":""); }
    if(c.els.size()>200) o+="\r\n  ..."; }
  else o+="\r\n(this cycle has elements above 2^64; only its word is shown)";
  (void)b; SetWindowTextW(H[IDET],w(o).c_str()); }
static string csv(Job& j){ string s="# Mersenne scanner: a="+std::to_string(j.a)+" b="+std::to_string(j.blo)+".."+std::to_string(j.bhi)+" sign="+std::to_string(j.sign)+" B="+std::to_string(j.B)+" Lmax(hybrid)="+std::to_string(j.L)+"\n";
  s+="a,b,sign,min,max,t,k,L,beta,inherited_factor,class,by_peak,by_hybrid,word_from_min\n";
  std::lock_guard<std::mutex> g(j.mx); for(auto& kv:j.cyc){ auto& c=kv.second; s+=std::to_string(j.a)+","+std::to_string(c.b0)+","+std::to_string(c.sign)+","+std::to_string(c.min)+","+std::to_string(c.max)+","+std::to_string(c.t)+","+std::to_string(c.k)+","+std::to_string(c.t+c.k)+","+std::to_string(c.beta)+","+std::to_string(c.f)+","+(c.f==1?"Native":"Inherited")+","+std::to_string(c.byPeak)+","+std::to_string(c.byHyb)+",\""+wordStr(c.word)+"\"\n"; }
  return s; }
static bool writeFile(const wchar_t* f,const string& d){ HANDLE h=CreateFileW(f,GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0); if(h==INVALID_HANDLE_VALUE) return false; DWORD n=0; bool ok=WriteFile(h,d.data(),(DWORD)d.size(),&n,0)&&n==d.size(); CloseHandle(h); return ok; }
static void save(){ if(!J) return; wchar_t f[1024]; swprintf(f,1024,L"mersenne_%ldn_b%ld-%ld.csv",J->a,J->blo,J->bhi);
  OPENFILENAMEW o{sizeof o}; o.hwndOwner=W; o.lpstrFilter=L"CSV\0*.csv\0"; o.lpstrFile=f; o.nMaxFile=1024; o.lpstrDefExt=L"csv"; o.Flags=OFN_OVERWRITEPROMPT|OFN_PATHMUSTEXIST;
  if(GetSaveFileNameW(&o) && !writeFile(f,csv(*J))) MessageBoxW(W,L"تعذر حفظ الملف.",TITLE,MB_OK|MB_RTLREADING|MB_RIGHT); }

static HWND mk(int id,const wchar_t* cls,const wchar_t* t,DWORD st,DWORD ex=0){ HWND h=CreateWindowExW(id==IDET?ex:ex|WS_EX_LAYOUTRTL,cls,t,WS_CHILD|WS_VISIBLE|st,0,0,10,10,W,(HMENU)(INT_PTR)id,HI,0); SendMessageW(h,WM_SETFONT,(WPARAM)F,TRUE); if(id>=100) H[id]=h; return h; }
static void layout(){ RECT rc; GetClientRect(W,&rc); int wd=rc.right,ht=rc.bottom,m=px(14),y=m,x=m; auto put=[](HWND h,int x,int y,int cx,int cy){ MoveWindow(h,x,y,cx,cy,TRUE); };
  struct C{ int lb,id,cw; } row[]={{0,IA,170},{1,IBLO,90},{2,IBHI,90},{3,ISG,160},{4,IKIND,190},{5,IB,170}};
  for(auto& c:row){ put(lab[c.lb],x,y,px(c.cw),px(22)); put(H[c.id],x,y+px(24),px(c.cw),c.id==IA||c.id==ISG||c.id==IKIND?px(300):px(30)); x+=px(c.cw)+px(10); }
  y+=px(64); x=m; put(H[IHYB],x,y,px(190),px(30)); put(H[IL],x+px(195),y,px(80),px(30)); put(lab[6],x+px(280),y+px(4),px(330),px(24));
  put(H[IGO],x+px(620),y-px(2),std::max(px(160),wd-x-px(620)-m),px(36)); y+=px(42);
  put(H[IBAR],m,y,wd-2*m,px(14)); y+=px(20); put(H[IST],m,y,wd-2*m,px(24)); y+=px(30);
  int bot=px(170),by=ht-m-bot; put(H[IVER],m,by-px(66),wd-2*m-px(170),px(62)); put(H[ISAVE],wd-m-px(160),by-px(52),px(160),px(34));
  put(H[ICYC],m,y,wd-2*m,std::max(px(80),by-px(72)-y)); put(H[IDET],m,by,wd-2*m,bot); }
static LRESULT CALLBACK proc(HWND h,UINT u,WPARAM a,LPARAM l){ switch(u){
  case WM_SIZE: if(H[IDET]) layout(); return 0;
  case WM_GETMINMAXINFO: ((MINMAXINFO*)l)->ptMinTrackSize={px(1000),px(660)}; return 0;
  case WM_TIMER: tick(); return 0;
  case WM_COMMAND: { int id=LOWORD(a); if(id==IGO||id==IDOK) go(); else if(id==ISAVE) save(); else if(id==IHYB) EnableWindow(H[IL],SendMessageW(H[IHYB],BM_GETCHECK,0,0)==BST_CHECKED); return 0; }
  case WM_NOTIFY: { auto n=(NMLISTVIEW*)l; if(n->hdr.idFrom==ICYC&&n->hdr.code==LVN_ITEMCHANGED&&(n->uNewState&LVIS_SELECTED)) detail(n->iItem); return 0; }
  case WM_CTLCOLORSTATIC: SetBkMode((HDC)a,TRANSPARENT); return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
  case WM_DESTROY: if(J){ J->stop=true; if(J->child) TerminateProcess(J->child,1); if(J->th.joinable()) J->th.join(); } PostQuitMessage(0); return 0; }
  return DefWindowProcW(h,u,a,l); }

static int hybMode(int n,wchar_t** v){   // child process: --hyb <outfile> a b_lo b_hi sign L [native]
  if(n<3) return 2; HYBOUT=_wfopen(v[2],L"wb"); if(!HYBOUT) return 4; setvbuf(HYBOUT,0,_IOFBF,1<<16);
  freopen("NUL","w",stderr);
  std::vector<string> s; for(int i=3;i<n;i++){ wstring x=v[i]; s.push_back(string(x.begin(),x.end())); }
  std::vector<char*> av; av.push_back((char*)"hyb"); for(auto& x:s) av.push_back((char*)x.c_str()); av.push_back(0);
  int r=hyb_main((int)av.size()-1,av.data()); fprintf(HYBOUT,"END\n"); fclose(HYBOUT); return r; }
static int cli(int n,wchar_t** v){ if(n<9) return 2; J.reset(new Job); J->a=_wtol(v[2]); J->blo=_wtol(v[3]); J->bhi=_wtol(v[4]); J->sign=_wtoi(v[5]); J->B=_wcstoui64(v[6],0,10); J->L=_wtoi(v[7]);
  if(mersR(J->a)<2) return 2; work(J.get()); string d=csv(*J); d+="# verdict (utf-16 shown in window): elapsed "+std::to_string(J->sec)+" s\n"; return writeFile(v[8],d)?0:3; }

int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,PWSTR,int show){
  int n; wchar_t** v=CommandLineToArgvW(GetCommandLineW(),&n);
  if(n>1&&!wcscmp(v[1],L"--hyb")) return hybMode(n,v);
  if(n>1&&!wcscmp(v[1],L"--cli")) return cli(n,v);
  HI=hi; HDC dc=GetDC(0); dpi=GetDeviceCaps(dc,LOGPIXELSX); ReleaseDC(0,dc);
  INITCOMMONCONTROLSEX ic{sizeof ic,ICC_LISTVIEW_CLASSES|ICC_PROGRESS_CLASS|ICC_STANDARD_CLASSES}; InitCommonControlsEx(&ic);
  F=CreateFontW(-px(16),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
  WNDCLASSW c{}; c.lpfnWndProc=proc; c.hInstance=hi; c.lpszClassName=L"MersenneScanner"; c.hCursor=LoadCursor(0,IDC_ARROW); c.hIcon=LoadIcon(0,IDI_APPLICATION); c.hbrBackground=(HBRUSH)(COLOR_WINDOW+1); RegisterClassW(&c);
  W=CreateWindowExW(WS_EX_LAYOUTRTL|WS_EX_NOINHERITLAYOUT|WS_EX_CONTROLPARENT,c.lpszClassName,TITLE,WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,px(1180),px(820),0,0,hi,0);
  const wchar_t* LB[]={L"المضروب a = 2^r − 1",L"b من",L"b إلى",L"الإشارة",L"الدورات",L"حد القمة B",L"(الهجين كامل حتى أقصى L)"};
  for(int i=0;i<7;i++) lab[i]=mk(0,L"STATIC",LB[i],0);
  mk(IA,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST|WS_VSCROLL); for(int i=0;i<12;i++){ wstring s=std::to_wstring(AS[i])+L"   (r = "+std::to_wstring(i+2)+L")"; SendMessageW(H[IA],CB_ADDSTRING,0,(LPARAM)s.c_str()); } SendMessageW(H[IA],CB_SETCURSEL,1,0);
  mk(IBLO,L"EDIT",L"1",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE); mk(IBHI,L"EDIT",L"255",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE);
  mk(ISG,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST); for(auto s:{L"الموجبة والسالبة",L"الموجبة",L"السالبة"}) SendMessageW(H[ISG],CB_ADDSTRING,0,(LPARAM)s); SendMessageW(H[ISG],CB_SETCURSEL,0,0);
  mk(IKIND,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST); for(auto s:{L"كلها (الأصلية والموروثة)",L"الأصلية فقط"}) SendMessageW(H[IKIND],CB_ADDSTRING,0,(LPARAM)s); SendMessageW(H[IKIND],CB_SETCURSEL,0,0);
  mk(IB,L"EDIT",L"10000000",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE);
  mk(IHYB,L"BUTTON",L"تحقّق بالهجين حتى L =",WS_TABSTOP|BS_AUTOCHECKBOX); SendMessageW(H[IHYB],BM_SETCHECK,BST_CHECKED,0); mk(IL,L"EDIT",L"300",WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE);
  mk(IGO,L"BUTTON",L"ابدأ المسح",WS_TABSTOP|BS_DEFPUSHBUTTON); mk(IBAR,PROGRESS_CLASSW,L"",0); SendMessageW(H[IBAR],PBM_SETRANGE32,0,1000);
  mk(IST,L"STATIC",L"اختر a واكتب مدى b. يُنقّى كل نظام أولًا (b فردي، ويُزال العامل المشترك مع a). قمة كل دورة تقع في صنف b بقياس 2^r، فيُتتبّع ذلك الصنف وحده.",0);
  mk(ICYC,WC_LISTVIEWW,L"",WS_TABSTOP|LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS,WS_EX_CLIENTEDGE); ListView_SetExtendedListViewStyle(H[ICYC],LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
  { const wchar_t* hd[]={L"b",L"الإشارة",L"أصغر عنصر",L"أكبر عنصر",L"L",L"t",L"k",L"النوع",L"β",L"القمة",L"الهجين",L"الكلمة من أصغر عنصر"}; int wd[]={60,75,120,120,45,45,45,70,70,70,70,300};
    for(int i=0;i<12;i++){ LVCOLUMNW q{}; q.mask=LVCF_TEXT|LVCF_WIDTH; q.cx=px(wd[i]); q.pszText=(LPWSTR)hd[i]; SendMessageW(H[ICYC],LVM_INSERTCOLUMNW,i,(LPARAM)&q); } }
  mk(IVER,L"STATIC",L"",0); mk(ISAVE,L"BUTTON",L"احفظ النتائج CSV",WS_TABSTOP|WS_DISABLED);
  mk(IDET,L"EDIT",L"",WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_READONLY,WS_EX_CLIENTEDGE); layout(); ShowWindow(W,show);
  if(n>1&&!wcscmp(v[1],L"--auto")) autoRun=true; if(autoRun) PostMessageW(W,WM_COMMAND,IGO,0);
  MSG m; while(GetMessageW(&m,0,0,0)>0) if(!IsDialogMessageW(W,&m)){ TranslateMessage(&m); DispatchMessageW(&m); }
  if(J){ J->stop=true; if(J->child) TerminateProcess(J->child,1); if(J->th.joinable()) J->th.join(); } return 0; }
