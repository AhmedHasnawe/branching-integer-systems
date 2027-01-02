// main.cpp -- Windows window (Arabic) around hcore.hpp (hybrid search). Layout from the necklace app.
// Command line: HybridExplorer.exe --cli a b1 b2 L sign out.csv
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
#include "hcore.hpp"
using std::wstring;
enum{ IA=100,IB1,IB2,IL,ISG,INAT,IGO,ISAVE,ILIST,IDET,IBAR,IST,IEST,IMODE };
static HWND W,H[200]; static HFONT F; static int dpi=96; static HINSTANCE HI;
static std::unique_ptr<Search> S; static std::vector<Row> R; static size_t shownFound=0; static bool running=false;
static const size_t MAXROWS=5000;
static int px(int x){ return MulDiv(x,dpi,96); }
static wstring w(const std::string& s){ return wstring(s.begin(),s.end()); }
static wstring ltr(const wstring& s){ return L"\u202A"+s+L"\u202C"; }   // keep numbers left-to-right inside Arabic
static wstring num(double x){ wstring s=w(std::to_string((u64)x)); for(int i=(int)s.size()-3;i>0;i-=3) s.insert(i,L","); return ltr(s); }
static wstring secs(double s){ wchar_t b[40]; if(s<60) swprintf(b,40,L"%.1f",s); else if(s<5400) swprintf(b,40,L"%.0f",s/60); else swprintf(b,40,L"%.1f",s/3600);
  return ltr(b)+(s<60?L" ثانية":s<5400?L" دقيقة":L" ساعة"); }
static int geti(int id){ wchar_t b[32]; GetWindowTextW(H[id],b,32); wchar_t* e; long v=wcstol(b,&e,10); while(*e==L' ') e++; return *e||!b[0]?-1:(int)v; }
static bool single(){ return SendMessageW(H[IMODE],CB_GETCURSEL,0,0)==0; }
static Params read(){ Params p; p.a=geti(IA); p.b1=geti(IB1); wchar_t b[8]; GetWindowTextW(H[IB2],b,8); p.b2=(single()||!b[0])?p.b1:geti(IB2); p.L=geti(IL);
  int s=(int)SendMessageW(H[ISG],CB_GETCURSEL,0,0); p.sign=s==1?1:s==2?-1:0; return p; }
static void text(int id,const wstring& s){ SetWindowTextW(H[id],s.c_str()); }

static void estimate(){ Params p=read(); if(auto e=problem(p)){ text(IEST,e); return; }
  text(IEST,L"يبحث عن كل دورة طولها لا يزيد على أقصى L، ويجدها عند أصغر عناصرها."); }

static void fill(){
  bool nat=SendMessageW(H[INAT],BM_GETCHECK,0,0)==BST_CHECKED; R=S->rows(nat); HWND l=H[ILIST];
  SendMessageW(l,WM_SETREDRAW,FALSE,0); ListView_DeleteAllItems(l);
  for(size_t i=0;i<R.size()&&i<MAXROWS;i++){ auto& r=R[i]; auto& c=*r.c;
    wstring v[]={ltr(w(std::to_string(S->p.a)+"n+"+std::to_string(r.b))),ltr(w(r.min.str())),r.f==1?L"أصلية":L"موروثة",c.comp?L"مركبة":L"ذرية",
      std::to_wstring(c.t+c.k),std::to_wstring(c.t),std::to_wstring(c.k),ltr(w(wordStr(c.q)))};
    LVITEMW it{}; it.mask=LVIF_TEXT; it.iItem=(int)i; it.pszText=&v[0][0]; SendMessageW(l,LVM_INSERTITEMW,0,(LPARAM)&it);
    for(int j=1;j<8;j++){ it.iSubItem=j; it.pszText=&v[j][0]; SendMessageW(l,LVM_SETITEMTEXTW,i,(LPARAM)&it); } }
  SendMessageW(l,WM_SETREDRAW,TRUE,0); InvalidateRect(l,0,TRUE); EnableWindow(H[ISAVE],!R.empty()); }
static wstring tally(){ size_t n=0; for(auto& r:R) n+=r.f==1; wstring s=L" الدورات: "+num(R.size())+L"، الأصلية منها "+num(n)+L"."; if(R.size()>MAXROWS) s+=L" يعرض الجدول أول "+num(MAXROWS)+L"، والحفظ يشملها كلها."; return s; }

static void ended(){ running=false; KillTimer(W,1); S->join(); fill(); text(IGO,L"ابدأ البحث"); SendMessageW(H[IBAR],PBM_SETPOS,(int)(S->progress()*1000),0);
  if(S->error.size()) text(IST,L"توقف: "+w(S->error)+L". قلّل أقصى L أو نهاية مدى b.");
  else if(S->stop) text(IST,L"أوقفته قبل الاكتمال، فالجدول ناقص."+tally());
  else text(IST,L"اكتمل: كل الدورات حتى "+ltr(L"L = "+std::to_wstring(S->p.L))+L" في "+secs(S->seconds)+L"."+tally()); }
static void go(){
  if(running){ S->stop=true; ended(); return; }
  Params p=read(); estimate(); if(auto e=problem(p)){ MessageBoxW(W,e,L"المستكشف الهجين",MB_OK|MB_ICONINFORMATION|MB_RTLREADING|MB_RIGHT); return; }
  ListView_DeleteAllItems(H[ILIST]); R.clear(); text(IDET,L""); S.reset(new Search); S->p=p; shownFound=0; running=true;
  SendMessageW(H[IBAR],PBM_SETPOS,0,0); text(IGO,L"أوقف البحث"); text(IST,L"يبدأ البحث."); UpdateWindow(W); S->start(); SetTimer(W,1,250,0); }
static void tick(){ if(!running) return; if(S->alive==0){ ended(); return; }
  double s=std::chrono::duration<double>(std::chrono::steady_clock::now()-S->t0).count(); size_t n=S->count();
  if(n!=shownFound){ shownFound=n; fill(); }
  double f=S->progress(); SendMessageW(H[IBAR],PBM_SETPOS,(int)(f*1000),0);
  wchar_t b[20]; swprintf(b,20,L"%.1f%%",f*100); wstring m=L"التقدم "+ltr(b)+L"، مضى "+secs(s);
  if(s>2&&f>.01) m+=L"، بقي نحو "+secs(s*(1-f)/f); text(IST,m+L"."+tally()); }
static void detail(int i){ if(i<0||i>=(int)R.size()) return; auto& r=R[i]; auto& c=*r.c; std::string e; for(auto& x:c.els){ if(e.size()) e+=" -> "; e+=Big(x*r.f).str(); }
  std::string o="Q = ("+wordStr(c.q)+")\r\nn = "+e+"\r\nD = "+c.D.str()+",   C = "+c.C.str()+",   beta = "+c.beta.str();
  if(r.f!=1) o+="\r\n"+std::to_string(S->p.a)+"n+"+std::to_string(r.b)+"  =  "+r.f.str()+" x ("+std::to_string(S->p.a)+"n+"+c.beta.str()+")";
  wstring s=w(o); text(IDET,s); }
static bool writeFile(const wchar_t* f,const std::string& d){ HANDLE h=CreateFileW(f,GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0); if(h==INVALID_HANDLE_VALUE) return false; DWORD n=0; bool ok=WriteFile(h,d.data(),(DWORD)d.size(),&n,0)&&n==d.size(); CloseHandle(h); return ok; }
static void save(){ if(!S) return; wchar_t f[1024]; auto& p=S->p; if(p.census()) swprintf(f,1024,L"%dn+%d-%d_L%d.csv",p.a,p.b1,p.b2,p.L); else swprintf(f,1024,L"%dn+%d_L%d.csv",p.a,p.b1,p.L);
  OPENFILENAMEW o{sizeof o}; o.hwndOwner=W; o.lpstrFilter=L"CSV\0*.csv\0"; o.lpstrFile=f; o.nMaxFile=1024; o.lpstrDefExt=L"csv"; o.Flags=OFN_OVERWRITEPROMPT|OFN_PATHMUSTEXIST;
  if(!GetSaveFileNameW(&o)) return; if(!writeFile(f,csv(p,R))) MessageBoxW(W,L"تعذر حفظ الملف في هذا المكان.",L"المستكشف الهجين",MB_OK|MB_ICONWARNING|MB_RTLREADING|MB_RIGHT); }

static HWND mk(int id,const wchar_t* cls,const wchar_t* t,DWORD st,DWORD ex=0){ HWND h=CreateWindowExW(id==IDET?ex:ex|WS_EX_LAYOUTRTL,cls,t,WS_CHILD|WS_VISIBLE|st,0,0,10,10,W,(HMENU)(INT_PTR)id,HI,0); SendMessageW(h,WM_SETFONT,(WPARAM)F,TRUE); if(id>=100) H[id]=h; return h; }
static HWND lab[6];
static void modeChanged(){ bool s=single(); EnableWindow(H[IB2],!s); SetWindowTextW(lab[1],s?L"b":L"b من"); SetWindowTextW(lab[2],L"b إلى"); }
static void layout(){ RECT r; GetClientRect(W,&r); int w=r.right,h=r.bottom,m=px(14),y=m,x=m; auto put=[](HWND h,int x,int y,int cx,int cy){ MoveWindow(h,x,y,cx,cy,TRUE); };
  put(lab[5],x,y,px(120),px(22)); put(H[IMODE],x+px(124),y-px(3),px(220),px(200)); y+=px(34);
  int ids[]={IA,IB1,IB2,IL},cw=px(96); for(int i=0;i<4;i++){ put(lab[i],x,y,cw,px(22)); put(H[ids[i]],x,y+px(24),cw,px(30)); x+=cw+px(10); }
  put(lab[4],x,y,px(170),px(22)); put(H[ISG],x,y+px(24),px(170),px(200)); x+=px(180); put(H[IGO],x,y+px(20),std::max(px(130),w-x-m),px(38)); y+=px(66);
  put(H[IEST],m,y,w-2*m,px(24)); y+=px(28); put(H[IBAR],m,y,w-2*m,px(14)); y+=px(20); put(H[IST],m,y,w-2*m,px(44)); y+=px(50);
  int bot=px(110),by=h-m-bot; put(H[ILIST],m,y,w-2*m,std::max(px(60),by-y-px(46))); put(H[INAT],m,by-px(38),px(220),px(30)); put(H[ISAVE],w-m-px(150),by-px(39),px(150),px(32)); put(H[IDET],m,by,w-2*m,bot); }
static LRESULT CALLBACK proc(HWND h,UINT u,WPARAM a,LPARAM l){ switch(u){
  case WM_SIZE: if(H[IDET]) layout(); return 0;
  case WM_GETMINMAXINFO: ((MINMAXINFO*)l)->ptMinTrackSize={px(820),px(520)}; return 0;
  case WM_TIMER: tick(); return 0;
  case WM_COMMAND: { int id=LOWORD(a),n=HIWORD(a); if(id==IGO||id==IDOK) go(); else if(id==ISAVE) save(); else if(id==INAT){ if(S) fill(); } else if(id==IMODE&&n==CBN_SELCHANGE){ modeChanged(); if(H[IEST]) estimate(); } else if((n==EN_CHANGE&&id<=IL&&id>=IA)||(id==ISG&&n==CBN_SELCHANGE)) if(H[IEST]) estimate(); return 0; }
  case WM_NOTIFY: { auto n=(NMLISTVIEW*)l; if(n->hdr.idFrom==ILIST&&n->hdr.code==LVN_ITEMCHANGED&&(n->uNewState&LVIS_SELECTED)) detail(n->iItem); return 0; }
  case WM_CTLCOLORSTATIC: SetBkMode((HDC)a,TRANSPARENT); return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
  case WM_DESTROY: if(S) S->stop=true; PostQuitMessage(0); return 0; }
  return DefWindowProcW(h,u,a,l); }

static int cli(int n,wchar_t** v){ if(n<8) return 2; Params p; p.a=_wtoi(v[2]); p.b1=_wtoi(v[3]); p.b2=_wtoi(v[4]); p.L=_wtoi(v[5]); p.sign=_wtoi(v[6]); if(problem(p)) return 2;
  Search s; s.p=p; s.start(); s.join(); if(s.error.size()){ wstring lf=wstring(v[7])+L".log"; writeFile(lf.c_str(),"error: "+s.error+"\n"); return 1; }
  char b[90]; sprintf(b,"# %zu cycles, %.2f s\n",s.found.size(),s.seconds); wstring lf=wstring(v[7])+L".log"; writeFile(lf.c_str(),b); return writeFile(v[7],csv(p,s.rows()))?0:3; }

int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,PWSTR,int show){
  int n; wchar_t** v=CommandLineToArgvW(GetCommandLineW(),&n); if(n>1&&!wcscmp(v[1],L"--cli")) return cli(n,v);
  HI=hi; HDC dc=GetDC(0); dpi=GetDeviceCaps(dc,LOGPIXELSX); ReleaseDC(0,dc);
  INITCOMMONCONTROLSEX ic{sizeof ic,ICC_LISTVIEW_CLASSES|ICC_PROGRESS_CLASS|ICC_STANDARD_CLASSES}; InitCommonControlsEx(&ic);
  F=CreateFontW(-px(16),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
  WNDCLASSW c{}; c.lpfnWndProc=proc; c.hInstance=hi; c.lpszClassName=L"HybridExplorer"; c.hCursor=LoadCursor(0,IDC_ARROW); c.hIcon=LoadIcon(0,IDI_APPLICATION); c.hbrBackground=(HBRUSH)(COLOR_WINDOW+1); RegisterClassW(&c);
  W=CreateWindowExW(WS_EX_LAYOUTRTL|WS_EX_NOINHERITLAYOUT|WS_EX_CONTROLPARENT,c.lpszClassName,L"المستكشف الهجين",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,px(980),px(720),0,0,hi,0);
  const wchar_t* L5[]={L"a",L"b من",L"b إلى",L"أقصى L",L"الإشارة"}; for(int i=0;i<5;i++) lab[i]=mk(0,L"STATIC",L5[i],0);
  lab[5]=mk(0,L"STATIC",L"نوع البحث",0); mk(IMODE,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST);
  for(auto s:{L"نظام واحد an+b",L"مدى من قيم b"}) SendMessageW(H[IMODE],CB_ADDSTRING,0,(LPARAM)s); SendMessageW(H[IMODE],CB_SETCURSEL,0,0);
  const wchar_t* d[]={L"3",L"5",L"5",L"1000"}; for(int i=0;i<4;i++) mk(IA+i,L"EDIT",d[i],WS_TABSTOP|ES_NUMBER|ES_CENTER,WS_EX_CLIENTEDGE);
  mk(ISG,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST); for(auto s:{L"الموجبة والسالبة",L"الموجبة",L"السالبة"}) SendMessageW(H[ISG],CB_ADDSTRING,0,(LPARAM)s); SendMessageW(H[ISG],CB_SETCURSEL,0,0);
  mk(IGO,L"BUTTON",L"ابدأ البحث",WS_TABSTOP|BS_DEFPUSHBUTTON); mk(IEST,L"STATIC",L"",0); mk(IBAR,PROGRESS_CLASSW,L"",0); SendMessageW(H[IBAR],PBM_SETRANGE32,0,1000); mk(IST,L"STATIC",L"اختر نوع البحث، واكتب a وb وأقصى L، ثم اضغط ابدأ البحث.",0);
  mk(ILIST,WC_LISTVIEWW,L"",WS_TABSTOP|LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS,WS_EX_CLIENTEDGE); ListView_SetExtendedListViewStyle(H[ILIST],LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
  const wchar_t* hd[]={L"النظام",L"أصغر عنصر",L"النوع",L"التركيب",L"L",L"t",L"k",L"الكلمة"}; int wd[]={90,130,90,100,50,50,50,330};
  for(int i=0;i<8;i++){ LVCOLUMNW q{}; q.mask=LVCF_TEXT|LVCF_WIDTH; q.cx=px(wd[i]); q.pszText=(LPWSTR)hd[i]; SendMessageW(H[ILIST],LVM_INSERTCOLUMNW,i,(LPARAM)&q); }
  mk(INAT,L"BUTTON",L"الدورات الأصلية فقط",WS_TABSTOP|BS_AUTOCHECKBOX); mk(ISAVE,L"BUTTON",L"احفظ الجدول CSV",WS_TABSTOP|WS_DISABLED);
  mk(IDET,L"EDIT",L"",WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_READONLY,WS_EX_CLIENTEDGE); modeChanged(); layout(); estimate(); ShowWindow(W,show);
  MSG m; while(GetMessageW(&m,0,0,0)>0) if(!IsDialogMessageW(W,&m)){ TranslateMessage(&m); DispatchMessageW(&m); }
  if(S) S->join(); return 0; }
