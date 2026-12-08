#define constructor unused
#include "../src/eu4cn.c"
uint32_t mach_task_self_;
const void *_dyld_get_image_header(uint32_t i){return 0;}
intptr_t _dyld_get_image_vmaddr_slide(uint32_t i){return 0;}
int sysctlbyname(const char*a,void*b,size_t*c,void*d,size_t e){return -1;}
int vm_protect(uint32_t t, uintptr_t a, size_t s, int m, int p){return 0;}
int vm_allocate(uint32_t t, uintptr_t *a, size_t s, int f){return 1;}
extern int printf(const char*,...); extern char *strcpy(char*,const char*); extern void *malloc(size_t); extern void *memcpy(void*,const void*,size_t); extern int memcmp(const void*,const void*,size_t);
extern void t_textinput(void*,const char*,void*,int);
extern void *t_setmode(void*,void*);
/* --- decode reference (same rule as the rendering stubs) --- */
static unsigned dec3(const unsigned char*p){ unsigned w=p[1]|p[2]<<8; switch(p[0]){case 0x11:w-=0xE;break;case 0x12:w+=0x900;break;case 0x13:w+=0x8F2;break;} return w&0xffff; }
static int utf8(unsigned cp, unsigned char*o){ if(cp<0x80){o[0]=cp;return 1;} if(cp<0x800){o[0]=0xC0|cp>>6;o[1]=0x80|(cp&0x3f);return 2;} o[0]=0xE0|cp>>12;o[1]=0x80|((cp>>6)&0x3f);o[2]=0x80|(cp&0x3f);return 3; }
/* --- fakes for text input --- */
static unsigned char got[512]; static int ngot; static int notified;
static void f_tie(void*s,int c){ *(unsigned char*)s=(unsigned char)c; }
static void f_ie(void*s,const void*t){ memset(s,0,0x58); ((unsigned char*)s)[0x10]=*(const unsigned char*)t; }
static void f_ied(void*s){}
static void f_dispatch(void*h,void*ie){ got[ngot++]=((unsigned char*)ie)[0x10]; }
static void f_notify(void*k,int a,int b,int c){ if(a==0x303) notified++; }
static void *hvt[8], *kvt[8]; static void *handler_obj[2]={hvt}, *kb_obj[2]={kvt};
/* --- fake CTextBuffer --- */
typedef struct { unsigned char b[24]; } FS;
static void fs_set(FS *s, const char *d, size_t n){ memset(s,0,24); char*p=malloc(n+1); memcpy(p,d,n); p[n]=0; s->b[0]=1; *(size_t*)(s->b+8)=n; *(char**)(s->b+16)=p; }
static struct { void **vt; char pad[0x28]; FS str; int cursor; char sel; } TB;
static void *tbvt[0x200/8];
static int f_cursor(void*tb){ return TB.cursor; }
static char f_sel(void*tb){ return TB.sel; }
static void del_at(int i){ size_t n=cstr_len(&TB.str); char*d=cstr_data(&TB.str); memmove(d+i,d+i+1,n-i-1); *(size_t*)(TB.str.b+8)=n-1; }
static int raw_moves;
static void f_ml_raw(void*tb){ if(TB.cursor>0) TB.cursor--; raw_moves++; }
static void f_mr_raw(void*tb){ if(TB.cursor<(int)cstr_len(&TB.str)) TB.cursor++; raw_moves++; }
static void f_bs_raw(void*tb){ if(TB.cursor>0){ del_at(TB.cursor-1); ((void(*)(void*))TB.vt[0xd8/8])(tb); } }  /* like the game: delete, then vtable MoveLeft */
static void f_del_raw(void*tb){ if(TB.cursor<(int)cstr_len(&TB.str)) del_at(TB.cursor); }

/* --- fakes for the window-level logic --- */
typedef struct { long level; int sets; } FakeWin;
static FakeWin W; static int captured, wminfo_ok, keywin_calls;
static struct { int inwin; } FE; static void *W_first; static int mfr_calls, start_calls, start_attaches;
static char vdata[0x40]; static char vdev[0x600];
static void *f_videodev(void){ return vdev; }
static void f_start(void){ start_calls++; if(start_attaches){ FE.inwin=1; W_first=&FE; } }
static void *f_selreg(const char *s){ return (void*)s; }
static void *f_getclass(const char *s){ return (void*)"NSApplication"; }
static void *f_msg(void *obj, void *sel, long arg){
  const char *s=(const char*)sel;
  if(!strcmp(s,"level")) return (void*)((FakeWin*)obj)->level;
  if(!strcmp(s,"setLevel:")){ ((FakeWin*)obj)->level=arg; ((FakeWin*)obj)->sets++; return 0; }
  if(!strcmp(s,"sharedApplication")) return (void*)1;
  if(!strcmp(s,"keyWindow")){ keywin_calls++; return &W; }
  if(!strcmp(s,"window")) return FE.inwin? (void*)&W : 0;
  if(!strcmp(s,"firstResponder")) return W_first;
  if(!strcmp(s,"makeFirstResponder:")){ W_first=(void*)arg; mfr_calls++; return (void*)1; }
  return 0; }
static int f_captured(uint32_t d){ return captured; }
static uint32_t f_maindisp(void){ return 1; }
static void *f_kbdfocus(void){ return (void*)0x1234; }
static int f_wminfo(void *w, void *info){ if(!wminfo_ok) return 0; *(int*)((char*)info+4)=4; *(void**)((char*)info+8)=&W; return 1; }
static void ev_edit(const char *t){ unsigned char ev[64]={0}; *(uint32_t*)ev=0x302; strcpy((char*)ev+12,t); eu4cn_sdl_filter(0,ev); }
static void ev_input(void){ unsigned char ev[64]={0}; *(uint32_t*)ev=0x303; strcpy((char*)ev+12,"x"); eu4cn_sdl_filter(0,ev); }
int main(void){
  int fails=0,tests=0;
  /* 1. encoder round trip over all BMP code points the font could show */
  unsigned char u[8], e[16];
  for(unsigned cp=0x990; cp<0x10000; cp++){ if(cp>=0xD800&&cp<0xE000) continue; if(cp1252_byte(cp)>=0) continue;
    int l=utf8(cp,u); u[l]=0; int n=eu4cn_encode_utf8(u,e,16); tests++;
    unsigned want = (cp<0xA00)? cp+0xE000 : cp;
    if(n!=3||e[0]<0x10||e[0]>0x13||dec3(e)!=want){fails++; if(fails<12)printf("enc fail U+%04X n=%d %02x %02x %02x\n",cp,n,e[0],e[1],e[2]);}
    for(int q=1;q<3&&n==3;q++){ unsigned b=e[q]; if(b==0||b==0x22||b==0xA7||b==0xA4||b==0xA3||b==0x40||b==0x7B||b==0x7D||b==0x2F||b==0x5C){fails++; if(fails<8)printf("forbidden byte in payload U+%04X\n",cp);} } }
  { const char *s="a\xc3\xa9\xe2\x80\xa6"; int n=eu4cn_encode_utf8((const unsigned char*)s,e,16); tests++;   /* a é … */
    if(n!=3||e[0]!='a'||e[1]!=0xE9||e[2]!=0x85){fails++;printf("latin fail %d %02x %02x %02x\n",n,e[0],e[1],e[2]);} }
  { const char *s="\xf0\x9f\x98\x80x"; int n=eu4cn_encode_utf8((const unsigned char*)s,e,16); tests++; if(n!=1||e[0]!='x'){fails++;printf("emoji fail\n");} }
  /* 2. textinput stub */
  g_tie_ctor=f_tie; g_ie_ctor=f_ie; g_ie_dtor=f_ied; hvt[4]=(void*)f_dispatch; kvt[5]=(void*)f_notify;
  { ngot=0; notified=0; t_textinput(handler_obj,"\xe4\xb8\xad\xe6\x96\x87",kb_obj,7); tests++;   /* 中文 */
    if(ngot!=6||notified!=1||dec3(got)!=0x4E2D||dec3(got+3)!=0x6587){fails++;printf("textinput cjk fail ngot=%d\n",ngot);}
    ngot=0; t_textinput(handler_obj,"ab",kb_obj,7); tests++; if(ngot!=2||got[0]!='a'||got[1]!='b'){fails++;printf("textinput ascii fail\n");}
    ngot=0; t_textinput(handler_obj,"\xef\xbc\x8c",kb_obj,7); tests++; if(ngot!=3||dec3(got)!=0xFF0C){fails++;printf("textinput comma fail\n");} }
  /* 3. edit wrappers */
  TB.vt=tbvt; tbvt[0x170/8]=(void*)f_sel; tbvt[0xd8/8]=(void*)eu4cn_tb_left; tbvt[0xe8/8]=(void*)eu4cn_tb_right;
  g_tb_cursor=f_cursor; o_bs=f_bs_raw; o_del=f_del_raw; o_ml=f_ml_raw; o_mr=f_mr_raw;
  unsigned char zh[3]; eu4cn_encode_utf8((const unsigned char*)"\xe4\xb8\xad",zh,3);
  char txt[16]; int k=0; txt[k++]='A'; memcpy(txt+k,zh,3); k+=3; txt[k++]='B'; memcpy(txt+k,zh,3); k+=3;   /* A中B中 */
  fs_set(&TB.str,txt,k); TB.cursor=k; TB.sel=0;
  eu4cn_tb_backspace(&TB); tests++; if(cstr_len(&TB.str)!=5||TB.cursor!=5){fails++;printf("bs cjk fail len=%zu cur=%d\n",cstr_len(&TB.str),TB.cursor);}
  eu4cn_tb_backspace(&TB); tests++; if(cstr_len(&TB.str)!=4||TB.cursor!=4){fails++;printf("bs ascii fail\n");}
  raw_moves=0; eu4cn_tb_left(&TB); tests++; if(TB.cursor!=1||raw_moves!=3){fails++;printf("left cjk fail cur=%d\n",TB.cursor);}
  eu4cn_tb_left(&TB); tests++; if(TB.cursor!=0){fails++;printf("left ascii fail\n");}
  eu4cn_tb_right(&TB); eu4cn_tb_right(&TB); tests++; if(TB.cursor!=4){fails++;printf("right fail cur=%d\n",TB.cursor);}
  TB.cursor=1; eu4cn_tb_delete(&TB); tests++; if(cstr_len(&TB.str)!=1||cstr_data(&TB.str)[0]!='A'){fails++;printf("delete cjk fail len=%zu\n",cstr_len(&TB.str));}
  fs_set(&TB.str,txt,k); TB.cursor=k; TB.sel=1; eu4cn_tb_backspace(&TB); tests++; if(cstr_len(&TB.str)!=(size_t)k-1){fails++;printf("selection fail\n");}
  /* 4. IME filter */
  { unsigned char ev[64]={0}; tests+=4;
    *(uint32_t*)ev=0x302; ev[12]='z'; eu4cn_sdl_filter(0,ev);
    *(uint32_t*)ev=0x300; *(int32_t*)(ev+20)=8; if(eu4cn_sdl_filter(0,ev)!=0){fails++;printf("filter bs not dropped\n");}
    *(int32_t*)(ev+20)='a'; if(eu4cn_sdl_filter(0,ev)!=1){fails++;printf("filter letter dropped\n");}
    *(uint32_t*)ev=0x302; ev[12]=0; eu4cn_sdl_filter(0,ev);
    *(uint32_t*)ev=0x300; *(int32_t*)(ev+20)=13; if(eu4cn_sdl_filter(0,ev)!=1){fails++;printf("filter enter dropped after compose\n");}
    *(uint32_t*)ev=0x302; ev[12]='n'; eu4cn_sdl_filter(0,ev); *(uint32_t*)ev=0x303; eu4cn_sdl_filter(0,ev);
    *(uint32_t*)ev=0x300; *(int32_t*)(ev+20)=27; if(eu4cn_sdl_filter(0,ev)!=1){fails++;printf("filter esc dropped after commit\n");} }
  /* 5. window level while composing (fullscreen = shielding level 2147483628) */
  g_objc_msgSend=(void*(*)(void))f_msg; g_sel_register=f_selreg; g_objc_get_class=f_getclass;
  g_cg_is_captured=f_captured; g_cg_main_display=f_maindisp; g_sdl_kbd_focus=f_kbdfocus; g_sdl_wminfo=f_wminfo;
  { const long SH=2147483628L; wminfo_ok=1; captured=0;
    W.level=SH; W.sets=0; ev_edit("n"); tests++; if(W.level!=0||W.sets!=1){fails++;printf("lower fail lvl=%ld\n",W.level);}
    ev_edit("na"); ev_edit("nan"); tests++; if(W.level!=0||W.sets!=1){fails++;printf("lowered more than once\n");}
    ev_input(); tests++; if(W.level!=SH||W.sets!=2){fails++;printf("restore on commit fail lvl=%ld\n",W.level);}
    ev_edit("n"); ev_edit(""); tests++; if(W.level!=SH||W.sets!=4){fails++;printf("restore on cancel fail lvl=%ld sets=%d\n",W.level,W.sets);}
    W.level=0; W.sets=0; ev_edit("n"); ev_input(); tests++; if(W.level!=0||W.sets!=0){fails++;printf("windowed touched\n");}
    W.level=SH; W.sets=0; captured=1; ev_edit("n"); ev_input(); tests++; if(W.level!=SH||W.sets!=0){fails++;printf("captured touched\n");}
    captured=0; wminfo_ok=0; keywin_calls=0; W.sets=0; ev_edit("n"); tests++; if(W.level!=0||keywin_calls!=1){fails++;printf("keyWindow fallback fail\n");}
    ev_input(); tests++; if(W.level!=SH){fails++;printf("fallback restore fail\n");}
    g_objc_msgSend=0; W.sets=0; ev_edit("n"); ev_input(); tests++; if(W.sets!=0){fails++;printf("no objc but touched\n");} }
  /* 6. text view attach */
  g_objc_msgSend=(void*(*)(void))f_msg; wminfo_ok=1; captured=0; g_composing=0; g_lowered_win=0;
  *(void**)(vdev+0x558)=vdata; *(void**)(vdata+0x10)=&FE; g_sdl_video_device=f_videodev; g_sdl_start_ti=f_start;
  { unsigned char ev[64]={0}; *(uint32_t*)ev=0x300; *(int32_t*)(ev+20)='n';
    FE.inwin=0; W_first=0; start_attaches=1; start_calls=0; eu4cn_sdl_filter(0,ev); tests++;
    if(start_calls!=1||!FE.inwin||W_first!=&FE){fails++;printf("attach on keydown fail\n");}
    eu4cn_sdl_filter(0,ev); tests++; if(start_calls!=1){fails++;printf("re-attached although ok\n");}
    W_first=0; start_attaches=0; mfr_calls=0; eu4cn_sdl_filter(0,ev); tests++;
    if(start_calls!=2||mfr_calls!=1||W_first!=&FE){fails++;printf("makeFirstResponder fallback fail\n");}
    ev_edit("n"); start_calls=0; *(uint32_t*)ev=0x300; *(int32_t*)(ev+20)=8; FE.inwin=0;
    if(eu4cn_sdl_filter(0,ev)!=0||start_calls!=0){fails++;printf("attach during composition\n");} tests++;
    ev_input(); }
  /* 7. fullscreen mode with the desktop size -> desktop mode (no capture) */
  { static char disp[0x80]; static char mode[0x18]; static int dd_desk, dd_other;
    *(int*)(disp+0x1c)=1470; *(int*)(disp+0x20)=956; *(void**)(disp+0x28)=&dd_desk;
    *(int*)(mode+4)=1470; *(int*)(mode+8)=956; *(void**)(mode+0x10)=&dd_other; g_cnt_desktop_mode=0;
    tests++; if(t_setmode(disp,mode)!=&dd_desk||g_cnt_desktop_mode!=1){fails++;printf("setmode desktop-size not substituted\n");}
    *(int*)(mode+4)=2560; *(int*)(mode+8)=1664;
    tests++; if(t_setmode(disp,mode)!=&dd_other||g_cnt_desktop_mode!=1){fails++;printf("setmode other size substituted\n");}
    *(int*)(mode+4)=1470; *(int*)(mode+8)=956; *(void**)(mode+0x10)=&dd_desk;
    tests++; if(t_setmode(disp,mode)!=&dd_desk||g_cnt_desktop_mode!=1){fails++;printf("setmode desktop counted\n");}
    *(void**)(mode+0x10)=&dd_other; *(void**)(disp+0x28)=0;
    tests++; if(t_setmode(disp,mode)!=&dd_other){fails++;printf("setmode null desktop substituted\n");} }
  printf("%d tests, %d failures\n",tests,fails);
  return fails!=0;
}
