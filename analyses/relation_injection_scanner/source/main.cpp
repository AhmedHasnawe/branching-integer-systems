// main.cpp -- Windows window (Arabic): cycle scanner with injection of the shared relations between the system constants a, b, C.
// Command line: RelationInjectionScanner.exe --cli a b L sign native(0/1) methods(e.g. 111) out.csv
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <cstdio>
#include <memory>
#include "core.hpp"
using std::wstring;
enum{ IA=100,IB,IL,ISG,IKIND,IPRE,IM0,IM1,IM2,IGO,IEST,IBAR,IST,IRUNS,ICYC,IVER,ISAVE,IDET };
static HWND W,H[200],lab[8]; static HFONT F,FB; static int dpi=96; static HINSTANCE HI;
static std::unique_ptr<Compare> S; static bool running=false; static std::vector<const Found*> CR;
static const wchar_t* TITLE=L"ماسح الدورات بحقن العلائق التشاركية بين ثوابت النظام";
static int px(int x){ return MulDiv(x,dpi,96); }
static wstring w(const std::string& s){ return wstring(s.begin(),s.end()); }
static wstring ltr(const wstring& s){ return L"\u202A"+s+L"\u202C"; }
static wstring num(long double x){ if(x>=1e15L){ wchar_t b[40]; swprintf(b,40,L"%.2Le",x); return ltr(b); }
  wstring s=w(std::to_string((u64)(x+0.5L))); for(int i=(int)s.size()-3;i>0;i-=3) s.insert(i,L","); return ltr(s); }
static wstring secs(double s){ wchar_t b[40]; const wchar_t* u;
  if(s<1e-3){ swprintf(b,40,L"%.0f",s*1e6); u=L" ميكروثانية"; } else if(s<1){ swprintf(b,40,L"%.2f",s*1e3); u=L" ملّي ثانية"; }
  else if(s<60){ swprintf(b,40,L"%.2f",s); u=L" ثانية"; } else if(s<5400){ swprintf(b,40,L"%.1f",s/60); u=L" دقيقة"; } else { swprintf(b,40,L"%.1f",s/3600); u=L" ساعة"; }
  return ltr(b)+u; }
static int geti(int id){ wchar_t b[32]; GetWindowTextW(H[id],b,32); wchar_t* e; long v=wcstol(b,&e,10); while(*e==L' ') e++; return *e||!b[0]?-1:(int)v; }
static bool checked(int id){ return SendMessageW(H[id],BM_GETCHECK,0,0)==BST_CHECKED; }
static Params read(){ Params p; p.a0=geti(IA); p.b0=geti(IB); reduce(p); p.L=geti(IL); int s=(int)SendMessageW(H[ISG],CB_GETCURSEL,0,0); p.sign=s==1?1:s==2?-1:0;
  p.native=SendMessageW(H[IKIND],CB_GETCURSEL,0,0)==1; for(int m=0;m<3;m++) p.use[m]=checked(IM0+m); return p; }
static void text(int id,const wstring& s){ SetWindowTextW(H[id],s.c_str()); }
static const double DIV_RATE=6e7;   // estimated half-words per second, measured on one core (for the warning only)

static wstring reduction(const Params& p){ if(p.f0==1&&!p.halvings) return L"";
  wstring r=L"اختُزل النظام "+ltr(std::to_wstring(p.a0)+L"n+"+std::to_wstring(p.b0))+L" إلى "+ltr(std::to_wstring(p.a)+L"n+"+std::to_wstring(p.b));
  if(p.f0!=1) r+=L"، ودوراته = "+ltr(std::to_wstring(p.f0))+L" × دورات المختزل";
  return r+L". "; }
static long double divWords(const Params& p,bool& kept0){ long double s=0; kept0=true;
  for(int sg:{1,-1}){ if((sg>0&&p.sign<0)||(sg<0&&p.sign>0)) continue; DivPlan pl=divPlan(p,sg); s+=pl.halves; if(!pl.pairs.empty()) kept0=false; } return s; }
static void estimate(){ Params p=read(); if(auto e=problem(p)){ text(IEST,e); return; }
  wstring s=reduction(p);
  if(p.use[M_DIV]){ if(p.L<=400){ bool k0; long double wd=divWords(p,k0); s+=L"القاسم أولًا سيقرأ نحو "+num(wd)+L" نصف كلمة";
      if(wd>DIV_RATE*5) s+=L" (نحو "+secs((double)(wd/DIV_RATE))+L")"; s+=L". "; }
    else s+=L"القاسم أولًا: عدد أنصاف الكلمات فلكي عند هذا العمق. "; }
  if(p.use[M_CYC]){ long double n=0; for(int sg:{1,-1}){ if((sg>0&&p.sign<0)||(sg<0&&p.sign>0)) continue; n+=(p.b*minBoundZ(p.a,sg,p.L)+1)/2; } s+=L"أصغر عنصر سيبدأ من نحو "+num(n)+L" عددًا. "; }
  if(p.use[M_HYB]) s+=L"الهجين يقرر بنفسه ما يقطعه من الشجرة.";
  text(IEST,s); }

static void addRow(HWND l,int i,const wstring* v,int n){ LVITEMW it{}; it.mask=LVIF_TEXT; it.iItem=i; it.pszText=(LPWSTR)v[0].c_str(); SendMessageW(l,LVM_INSERTITEMW,0,(LPARAM)&it);
  for(int j=1;j<n;j++){ it.iSubItem=j; it.pszText=(LPWSTR)v[j].c_str(); SendMessageW(l,LVM_SETITEMTEXTW,i,(LPARAM)&it); } }
static void setCell(HWND l,int i,int j,const wstring& v){ LVITEMW it{}; it.iSubItem=j; it.pszText=(LPWSTR)v.c_str(); SendMessageW(l,LVM_SETITEMTEXTW,i,(LPARAM)&it); }

static wstring scanned(const Run& r){
  if(r.m==M_HYB) return L"عقد الشجرة "+num(r.u1)+L"، أعداد مُشّاة "+num(r.u2);
  if(r.m==M_CYC) return L"أعداد بدء "+num(r.u1)+L" من نحو "+num(r.est);
  return L"أزواج (t,k): "+num(r.u2)+L" من "+num(r.u1)+L"، أنصاف كلمات "+num(r.u3); }
static wstring state(Compare& C,const Run& r,int idx){
  if(!r.done) return idx==C.cur? L"يعمل" : L"ينتظر";
  if(r.err.size()) return L"توقف: "+w(r.err);
  if(r.stopped) return L"أوقفته (ناقص)";
  if(r.m==M_CYC&&r.u3) return L"ناقص: "+num(r.u3)+L" مسارًا تجاوز 2^120";
  return L"مكتمل"; }
static void fillRuns(){ HWND l=H[IRUNS]; Compare& C=*S;
  for(size_t i=0;i<C.runs.size();i++){ Run& r=C.runs[i]; bool now=(int)i==C.cur&&!r.done;
    setCell(l,(int)i,2,r.done?secs(r.sec):now?L"…":L"");
    setCell(l,(int)i,3,r.done?scanned(r):L""); setCell(l,(int)i,4,r.done&&r.m!=M_DIV?num(r.m==M_HYB?r.u3:r.u2):r.done?L"—":L"");
    std::lock_guard<std::mutex> g(C.mx); setCell(l,(int)i,5,r.done?num(C.cyclesOf(r)):L""); setCell(l,(int)i,6,state(C,r,(int)i)); } }
static void fillCycles(){ HWND l=H[ICYC]; Compare& C=*S; SendMessageW(l,WM_SETREDRAW,FALSE,0); ListView_DeleteAllItems(l); CR.clear();
  std::lock_guard<std::mutex> g(C.mx);
  for(auto& kv:C.cyc) CR.push_back(&kv.second);
  std::sort(CR.begin(),CR.end(),[](const Found* x,const Found* y){ if(x->c.sg!=y->c.sg) return x->c.sg>y->c.sg; return babs(x->min)<babs(y->min); });
  for(size_t i=0;i<CR.size()&&i<5000;i++){ auto& F=*CR[i]; wstring mk[3];
    for(int m=0;m<3;m++){ bool ran=false,done=false; for(auto& r:C.runs) if(r.m==m&&r.sg==F.c.sg){ ran=true; done=r.done; }
      mk[m]= !ran? L"" : F.by[m]? L"✓" : done? L"✗" : L"…"; }
    wstring v[]={ltr(w(F.min.str())),F.f==1?L"أصلية":L"موروثة",std::to_wstring(F.c.t+F.c.k),std::to_wstring(F.c.t),std::to_wstring(F.c.k),mk[0],mk[1],mk[2],ltr(w(wordStr(F.c.q)))};
    addRow(l,(int)i,v,9); }
  SendMessageW(l,WM_SETREDRAW,TRUE,0); InvalidateRect(l,0,TRUE); }
static wstring verdict(){ Compare& C=*S; wstring s=reduction(C.p); std::lock_guard<std::mutex> g(C.mx);
  size_t n=C.cyc.size(), nat=0; for(auto& kv:C.cyc) nat+=kv.second.f==1;
  if(n==0) s+=L"لم توجد أي دورة حتى "+ltr(L"L = "+std::to_wstring(C.p.L))+L": النظام عقيم في هذا المدى. ";
  else s+=L"النظام خصب: "+num(n)+L" دورة ("+num(nat)+L" أصلية). ";
  // agreement between the methods that finished completely
  bool agree=true; int ncomplete=0;
  for(auto& r:C.runs){ if(!C.complete(r)) continue; ncomplete++;
    for(auto& kv:C.cyc) if(kv.second.c.sg==r.sg && !kv.second.by[r.m]){ bool otherComplete=false;
        for(auto& q:C.runs) if(q.sg==r.sg && q.m!=r.m && C.complete(q) && kv.second.by[q.m]) otherComplete=true;
        if(otherComplete) agree=false; } }
  if(ncomplete>1) s+= agree? L"الطرق المكتملة وجدت الدورات نفسها. " : L"تنبيه: الطرق المكتملة اختلفت في الدورات، انظر علامات ✗. ";
  // speed ranking (both signs added)
  double t[3]={0,0,0}; bool ok[3]={false,false,false},bad[3]={false,false,false};
  for(auto& r:C.runs){ t[r.m]+=r.sec; ok[r.m]=true; if(!C.complete(r)) bad[r.m]=true; }
  std::vector<int> ord; for(int m=0;m<3;m++) if(ok[m]) ord.push_back(m);
  std::sort(ord.begin(),ord.end(),[&](int x,int y){ return t[x]<t[y]; });
  if(ord.size()>1){ s+=L"الترتيب بالزمن: "; for(size_t i=0;i<ord.size();i++){ if(i) s+=L"، ثم "; s+=wstring(methodName(ord[i]))+L" "+secs(t[ord[i]]); if(bad[ord[i]]) s+=L" (ناقص)"; } s+=L"."; }
  return s; }

static void ended(){ running=false; KillTimer(W,1); S->join(); fillRuns(); fillCycles(); text(IGO,L"ابدأ المقارنة"); SendMessageW(H[IBAR],PBM_SETPOS,1000,0);
  text(IST,S->stop? L"أوقفت المقارنة قبل اكتمالها." : L"اكتملت المقارنة."); text(IVER,verdict()); EnableWindow(H[ISAVE],TRUE); }
static void go(){
  if(running){ S->stop=true; S->join(); ended(); return; }
  Params p=read(); estimate(); if(auto e=problem(p)){ MessageBoxW(W,e,TITLE,MB_OK|MB_ICONINFORMATION|MB_RTLREADING|MB_RIGHT); return; }
  if(p.L<=300){ bool k0; long double wd=divWords(p,k0);
    if(k0 && MessageBoxW(W,L"هذا النظام عقيم حتمًا حتى أقصى L: لا يمر أي زوج (t,k) بغربال القواسم، فلن توجد دورة تقارن بها. هل تريد المتابعة مع ذلك؟",TITLE,MB_YESNO|MB_ICONQUESTION|MB_RTLREADING|MB_RIGHT)!=IDYES) return;
    if(p.use[M_DIV] && wd>DIV_RATE*120){ wstring m=L"طريقة القاسم أولًا ستقرأ نحو "+num(wd)+L" نصف كلمة، وقد تستغرق نحو "+secs((double)(wd/DIV_RATE))+L". يمكنك إيقافها في أي وقت. هل تتابع؟";
      if(MessageBoxW(W,m.c_str(),TITLE,MB_YESNO|MB_ICONQUESTION|MB_RTLREADING|MB_RIGHT)!=IDYES) return; } }
  else if(p.use[M_DIV] && MessageBoxW(W,L"عند هذا العمق تقرأ طريقة القاسم أولًا عددًا فلكيًا من أنصاف الكلمات ولن تنتهي. هل تتابع مع ذلك؟",TITLE,MB_YESNO|MB_ICONWARNING|MB_RTLREADING|MB_RIGHT)!=IDYES) return;
  S.reset(new Compare); S->p=p; S->plan();
  ListView_DeleteAllItems(H[IRUNS]); ListView_DeleteAllItems(H[ICYC]); CR.clear(); text(IVER,L""); text(IDET,L""); EnableWindow(H[ISAVE],FALSE);
  for(size_t i=0;i<S->runs.size();i++){ wstring v[]={methodName(S->runs[i].m),S->runs[i].sg>0?L"الموجبة":L"السالبة",L"",L"",L"",L"",L"ينتظر"}; addRow(H[IRUNS],(int)i,v,7); }
  S->runs.clear(); running=true; SendMessageW(H[IBAR],PBM_SETPOS,0,0); text(IGO,L"أوقف المقارنة"); text(IST,L"تبدأ المقارنة: تعمل الطرق واحدة بعد الأخرى على نواة واحدة، حتى يكون الزمن عادلًا.");
  S->start(); SetTimer(W,1,200,0); }
static size_t lastDone=0;
static void tick(){ if(!running) return; if(S->finished){ ended(); return; }
  int c=S->cur; size_t nd=0; for(auto& r:S->runs) nd+=r.done; if(nd!=lastDone){ lastDone=nd; fillCycles(); }
  fillRuns(); double f=S->prog.load(); SendMessageW(H[IBAR],PBM_SETPOS,(int)(f*1000),0);
  if(c>=0&&c<(int)S->runs.size()){ wchar_t b[20]; swprintf(b,20,L"%.1f%%",f*100); auto& r=S->runs[c];
    text(IST,L"يعمل الآن: "+wstring(methodName(r.m))+(r.sg>0?L"، الدورات الموجبة":L"، الدورات السالبة")+L". تقدّمه "+ltr(b)+L". الطريقة "+std::to_wstring(c+1)+L" من "+std::to_wstring(S->runs.size())+L"."); } }
static void detail(int i){ if(i<0||i>=(int)CR.size()) return; auto& F=*CR[i]; auto& c=F.c; std::string e; for(auto& x:c.els){ if(e.size()) e+=" -> "; e+=Big(x*F.f*Big(S->p.f0)).str(); }
  std::string o="Q = ("+wordStr(c.q)+")\r\nn = "+e+"\r\nD = "+c.D.str()+",   C = "+c.C.str()+",   beta = "+c.beta.str();
  if(S->p.f0!=1||S->p.halvings) o+="\r\nreduced system "+std::to_string(S->p.a)+"n+"+std::to_string(S->p.b)+" (typed "+std::to_string(S->p.a0)+"n+"+std::to_string(S->p.b0)+"), cycles of the typed system = "+std::to_string(S->p.f0)+" x cycles of the reduced one";
  o+="\r\nbeta = |D|/gcd(|D|,C) = "+c.beta.str()+" divides b = "+std::to_string(S->p.b)+"  (relation injection: cycle iff beta | b)";
  if(F.f!=1) o+="\r\n"+std::to_string(S->p.a)+"n+"+std::to_string(S->p.b)+"  =  "+F.f.str()+" x ("+std::to_string(S->p.a)+"n+"+c.beta.str()+")";
  text(IDET,w(o)); }
static std::string csv(Compare& C){ std::string s="# methods\nmethod,sign,seconds,u1,u2,u3,cycles,complete\n# u1,u2,u3 = hybrid: tree nodes, walked starts, steps | minimum: starts, steps, walks over 2^120 | divisor-first (meet in the middle): pairs total, pairs kept, half-words read\n";
  for(auto& r:C.runs){ char b[300]; snprintf(b,300,"%s,%d,%.6f,%llu,%llu,%llu,%d,%d\n",methodTag(r.m),r.sg,r.sec,r.u1,r.u2,r.u3,C.cyclesOf(r),(int)C.complete(r)); s+=b; }
  s+="# typed system "+std::to_string(C.p.a0)+"n+"+std::to_string(C.p.b0)+", reduced "+std::to_string(C.p.a)+"n+"+std::to_string(C.p.b)+", scale "+std::to_string(C.p.f0)+"\n# cycles\na,b,min,sign,t,k,L,beta,class,found_by_hybrid,found_by_minimum,found_by_divisor_first,word_from_min\n";
  for(auto& kv:C.cyc){ auto& F=kv.second; auto& c=F.c; s+=std::to_string(C.p.a)+","+std::to_string(C.p.b)+","+F.min.str()+","+std::to_string(c.sg)+","+std::to_string(c.t)+","+std::to_string(c.k)+","+std::to_string(c.t+c.k)+","+c.beta.str()+","+(F.f==1?"Native":"Inherited")+","+std::to_string(F.by[0])+","+std::to_string(F.by[1])+","+std::to_string(F.by[2])+","+wordStr(c.q)+"\n"; }
  return s; }
static bool writeFile(const wchar_t* f,const std::string& d){ HANDLE h=CreateFileW(f,GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0); if(h==INVALID_HANDLE_VALUE) return false; DWORD n=0; bool ok=WriteFile(h,d.data(),(DWORD)d.size(),&n,0)&&n==d.size(); CloseHandle(h); return ok; }
static void save(){ if(!S) return; wchar_t f[1024]; swprintf(f,1024,L"injection_%ldn+%ld_L%d.csv",S->p.a0,S->p.b0,S->p.L);
  OPENFILENAMEW o{sizeof o}; o.hwndOwner=W; o.lpstrFilter=L"CSV\0*.csv\0"; o.lpstrFile=f; o.nMaxFile=1024; o.lpstrDefExt=L"csv"; o.Flags=OFN_OVERWRITEPROMPT|OFN_PATHMUSTEXIST;
  if(!GetSaveFileNameW(&o)) return; std::string d; { std::lock_guard<std::mutex> g(S->mx); d=csv(*S); }
  if(!writeFile(f,d)) MessageBoxW(W,L"تعذر حفظ الملف في هذا المكان.",TITLE,MB_OK|MB_ICONWARNING|MB_RTLREADING|MB_RIGHT); }

struct Preset{ const wchar_t* name; int a,b,L; };
static const Preset PR[]={{L"اختر مثالًا…",0,0,0},{L"5n+27  (L = 44)",5,27,44},{L"3n+5  (L = 40)",3,5,40},{L"3n+23  (L = 40)",3,23,40},{L"7n+45  (L = 40)",7,45,40},
  {L"7n+5  (L = 44)",7,5,44},{L"11n+7  (L = 40)",11,7,40},{L"5n+13  (L = 40)",5,13,40},{L"17n+251  (L = 44)",17,251,44},{L"5n+27 بعمق  (L = 1000، بلا القاسم أولًا)",5,27,1000},{L"10n+54 ← يُختزل إلى 5n+27  (L = 44)",10,54,44},{L"15n+45 ← يُختزل إلى 15n+1  (L = 44)",15,45,44},{L"5n+27 القاسم أولًا بعمق  (L = 56)",5,27,56}};
static void preset(){ int i=(int)SendMessageW(H[IPRE],CB_GETCURSEL,0,0); if(i<=0) return; auto& p=PR[i];
  text(IA,std::to_wstring(p.a)); text(IB,std::to_wstring(p.b)); text(IL,std::to_wstring(p.L)); SendMessageW(H[IM2],BM_SETCHECK,p.L>80?BST_UNCHECKED:BST_CHECKED,0); estimate(); }

static HWND mk(int id,const wchar_t* cls,const wchar_t* t,DWORD st,DWORD ex=0){ HWND h=CreateWindowExW(id==IDET?ex:ex|WS_EX_LAYOUTRTL,cls,t,WS_CHILD|WS_VISIBLE|st,0,0,10,10,W,(HMENU)(INT_PTR)id,HI,0); SendMessageW(h,WM_SETFONT,(WPARAM)F,TRUE); if(id>=100) H[id]=h; return h; }
static void layout(){ RECT r; GetClientRect(W,&r); int w=r.right,h=r.bottom,m=px(14),y=m,x=m; auto put=[](HWND h,int x,int y,int cx,int cy){ MoveWindow(h,x,y,cx,cy,TRUE); };
  int ids[]={IA,IB,IL},cw=px(84); for(int i=0;i<3;i++){ put(lab[i],x,y,cw,px(22)); put(H[ids[i]],x,y+px(24),cw,px(30)); x+=cw+px(10); }
  put(lab[3],x,y,px(160),px(22)); put(H[ISG],x,y+px(24),px(160),px(200)); x+=px(170);
  put(lab[4],x,y,px(200),px(22)); put(H[IKIND],x,y+px(24),px(200),px(200)); x+=px(210);
  put(lab[5],x,y,px(120),px(22)); put(H[IPRE],x,y+px(24),std::max(px(160),w-x-m),px(300)); y+=px(64); x=m;
  put(lab[6],x,y+px(6),px(70),px(22)); x+=px(74); for(int i=0;i<3;i++){ put(H[IM0+i],x,y,px(150),px(32)); x+=px(156); }
  put(H[IGO],x+px(10),y-px(2),std::max(px(140),w-x-px(10)-m),px(38)); y+=px(44);
  put(H[IEST],m,y,w-2*m,px(24)); y+=px(28); put(H[IBAR],m,y,w-2*m,px(14)); y+=px(20); put(H[IST],m,y,w-2*m,px(24)); y+=px(30);
  int rh=px(36+24*6); put(H[IRUNS],m,y,w-2*m,rh); y+=rh+px(8);
  int bot=px(84),by=h-m-bot; put(H[IVER],m,by-px(56),w-2*m-px(160),px(52)); put(H[ISAVE],w-m-px(150),by-px(46),px(150),px(32));
  put(H[ICYC],m,y,w-2*m,std::max(px(60),by-px(62)-y)); put(H[IDET],m,by,w-2*m,bot); }
static LRESULT CALLBACK proc(HWND h,UINT u,WPARAM a,LPARAM l){ switch(u){
  case WM_SIZE: if(H[IDET]) layout(); return 0;
  case WM_GETMINMAXINFO: ((MINMAXINFO*)l)->ptMinTrackSize={px(980),px(640)}; return 0;
  case WM_TIMER: tick(); return 0;
  case WM_COMMAND: { int id=LOWORD(a),n=HIWORD(a); if(id==IGO||id==IDOK) go(); else if(id==ISAVE) save();
    else if(id==IPRE&&n==CBN_SELCHANGE) preset();
    else if(H[IEST]&&!running&&((n==EN_CHANGE&&id>=IA&&id<=IL)||((id==ISG||id==IKIND)&&n==CBN_SELCHANGE)||(id>=IM0&&id<=IM2))) estimate(); return 0; }
  case WM_NOTIFY: { auto n=(NMLISTVIEW*)l; if(n->hdr.idFrom==ICYC&&n->hdr.code==LVN_ITEMCHANGED&&(n->uNewState&LVIS_SELECTED)) detail(n->iItem); return 0; }
  case WM_CTLCOLORSTATIC: SetBkMode((HDC)a,TRANSPARENT); return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
  case WM_DESTROY: if(S) S->stop=true; PostQuitMessage(0); return 0; }
  return DefWindowProcW(h,u,a,l); }

static int cli(int n,wchar_t** v){ if(n<9) return 2; auto S=std::make_unique<Compare>(); Params& p=S->p; p.a0=_wtoi(v[2]); p.b0=_wtoi(v[3]); reduce(p); p.L=_wtoi(v[4]); p.sign=_wtoi(v[5]); p.native=_wtoi(v[6]);
  for(int m=0;m<3;m++) p.use[m]=v[7][m]==L'1'; if(problem(p)) return 2; S->start(); S->join(); std::string d=csv(*S); return writeFile(v[8],d)?0:3; }

int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,PWSTR,int show){
  int n; wchar_t** v=CommandLineToArgvW(GetCommandLineW(),&n); if(n>1&&!wcscmp(v[1],L"--cli")) return cli(n,v);
  HI=hi; HDC dc=GetDC(0); dpi=GetDeviceCaps(dc,LOGPIXELSX); ReleaseDC(0,dc);
  INITCOMMONCONTROLSEX ic{sizeof ic,ICC_LISTVIEW_CLASSES|ICC_PROGRESS_CLASS|ICC_STANDARD_CLASSES}; InitCommonControlsEx(&ic);
  F=CreateFontW(-px(16),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
  WNDCLASSW c{}; c.lpfnWndProc=proc; c.hInstance=hi; c.lpszClassName=L"RelationInjectionScanner"; c.hCursor=LoadCursor(0,IDC_ARROW); c.hIcon=LoadIcon(0,IDI_APPLICATION); c.hbrBackground=(HBRUSH)(COLOR_WINDOW+1); RegisterClassW(&c);
  W=CreateWindowExW(WS_EX_LAYOUTRTL|WS_EX_NOINHERITLAYOUT|WS_EX_CONTROLPARENT,c.lpszClassName,TITLE,WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,px(1120),px(800),0,0,hi,0);
  const wchar_t* LB[]={L"a",L"b",L"أقصى L",L"الإشارة",L"الدورات",L"أمثلة خصبة",L"الطرق:"}; for(int i=0;i<7;i++) lab[i]=mk(0,L"STATIC",LB[i],0);
  const wchar_t* d[]={L"5",L"27",L"40"}; for(int i=0;i<3;i++) mk(IA+i,L"EDIT",d[i],WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE);
  mk(ISG,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST); for(auto s:{L"الموجبة والسالبة",L"الموجبة",L"السالبة"}) SendMessageW(H[ISG],CB_ADDSTRING,0,(LPARAM)s); SendMessageW(H[ISG],CB_SETCURSEL,0,0);
  mk(IKIND,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST); for(auto s:{L"كلها (الأصلية والموروثة)",L"الأصلية فقط"}) SendMessageW(H[IKIND],CB_ADDSTRING,0,(LPARAM)s); SendMessageW(H[IKIND],CB_SETCURSEL,0,0);
  mk(IPRE,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST|WS_VSCROLL); for(auto& p:PR) SendMessageW(H[IPRE],CB_ADDSTRING,0,(LPARAM)p.name); SendMessageW(H[IPRE],CB_SETCURSEL,0,0);
  for(int i=0;i<3;i++){ mk(IM0+i,L"BUTTON",methodName(i),WS_TABSTOP|BS_AUTOCHECKBOX); SendMessageW(H[IM0+i],BM_SETCHECK,BST_CHECKED,0); }
  mk(IGO,L"BUTTON",L"ابدأ المقارنة",WS_TABSTOP|BS_DEFPUSHBUTTON); mk(IEST,L"STATIC",L"",0); mk(IBAR,PROGRESS_CLASSW,L"",0); SendMessageW(H[IBAR],PBM_SETRANGE32,0,1000);
  mk(IST,L"STATIC",L"اكتب a وb وأقصى L أو اختر مثالًا. يُختزل النظام أولًا، ثم تُحقن العلائق: الدورة موجودة إذا كان β يقسم b، وكل عنصر فيها أوّلي مع a.",0);
  mk(IRUNS,WC_LISTVIEWW,L"",WS_TABSTOP|LVS_REPORT|LVS_SINGLESEL|LVS_NOSORTHEADER,WS_EX_CLIENTEDGE); ListView_SetExtendedListViewStyle(H[IRUNS],LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
  { const wchar_t* hd[]={L"الطريقة",L"الإشارة",L"الزمن",L"ما فحصته",L"خطوات المشي",L"الدورات",L"الحالة"}; int wd[]={105,75,150,345,110,70,190};
    for(int i=0;i<7;i++){ LVCOLUMNW q{}; q.mask=LVCF_TEXT|LVCF_WIDTH; q.cx=px(wd[i]); q.pszText=(LPWSTR)hd[i]; SendMessageW(H[IRUNS],LVM_INSERTCOLUMNW,i,(LPARAM)&q); } }
  mk(ICYC,WC_LISTVIEWW,L"",WS_TABSTOP|LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS,WS_EX_CLIENTEDGE); ListView_SetExtendedListViewStyle(H[ICYC],LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
  { const wchar_t* hd[]={L"أصغر عنصر",L"النوع",L"L",L"t",L"k",L"الهجين",L"أصغر عنصر",L"القاسم أولًا (التقاء)",L"الكلمة"}; int wd[]={140,80,50,45,45,70,90,95,380};
    for(int i=0;i<9;i++){ LVCOLUMNW q{}; q.mask=LVCF_TEXT|LVCF_WIDTH; q.cx=px(wd[i]); q.pszText=(LPWSTR)hd[i]; SendMessageW(H[ICYC],LVM_INSERTCOLUMNW,i,(LPARAM)&q); } }
  mk(IVER,L"STATIC",L"",0); mk(ISAVE,L"BUTTON",L"احفظ النتائج CSV",WS_TABSTOP|WS_DISABLED);
  mk(IDET,L"EDIT",L"",WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_READONLY,WS_EX_CLIENTEDGE); layout(); estimate(); ShowWindow(W,show);
  if(n>1&&!wcscmp(v[1],L"--auto")) PostMessageW(W,WM_COMMAND,IGO,0);   // start at once (used for testing)
  MSG m; while(GetMessageW(&m,0,0,0)>0) if(!IsDialogMessageW(W,&m)){ TranslateMessage(&m); DispatchMessageW(&m); }
  if(S){ S->stop=true; S->join(); } return 0; }
