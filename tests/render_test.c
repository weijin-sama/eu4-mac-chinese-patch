#define constructor unused
#include "../src/eu4cn.c"
/* fakes for mac-only calls */
uint32_t mach_task_self_;
const void *_dyld_get_image_header(uint32_t i){return 0;}
intptr_t _dyld_get_image_vmaddr_slide(uint32_t i){return 0;}
int sysctlbyname(const char*a,void*b,size_t*c,void*d,size_t e){return -1;}
int vm_protect(uint32_t t, uintptr_t a, size_t s, int m, int p){return 0;}
int vm_allocate(uint32_t t, uintptr_t *a, size_t s, int f){return 1;}
extern int printf(const char*,...); extern void *malloc(size_t); extern void *memcpy(void*,const void*,size_t); extern int memcmp(const void*,const void*,size_t);
extern long t_fvba(char*,int*,void*); extern long t_curve(char*,int*,void*); extern float t_curvet(void*,int);
extern uint64_t word_addr;
/* fake CString = libc++ layout */
typedef struct { unsigned char b[24]; } FS;
static void fs_set(FS *s, const char *d, size_t n){ memset(s,0,24); if(n<23){ s->b[0]=(unsigned char)(n<<1); memcpy(s->b+1,d,n);} else { char*p=malloc(n+1); memcpy(p,d,n); p[n]=0; s->b[0]=1; *(size_t*)(s->b+8)=n; *(char**)(s->b+16)=p; } }
static void fs_append(FS *s, const char *d, size_t n){ size_t m=cstr_len(s); char *o=cstr_data(s); char *p=malloc(m+n+1); memcpy(p,o,m); memcpy(p+m,d,n); p[m+n]=0; memset(s,0,24); s->b[0]=1; *(size_t*)(s->b+8)=m+n; *(char**)(s->b+16)=p; }
static void f_add_cstr(void *s, const char *c){ size_t n=0; while(c[n]) n++; fs_append(s,c,n); }
static void f_add_cstring(void *s, void *o){ fs_append(s,cstr_data(o),cstr_len(o)); }
static void f_addc(void *s, char c){ fs_append(s,&c,1); }
static int nappend; void eu4cn_r2t_append2_spy(void){}
int main(void){
  int fails=0,tests=0;
  g_cstr_add_cstr=f_add_cstr; g_cstr_add_cstring=f_add_cstring; g_cstr_addc=f_addc;
  /* ToUpper / ToLower */
  { const char src[]="ming\x10\x61\x7a \x12ab-x"; FS s; fs_set(&s,src,sizeof src-1); eu4cn_ToUpper(&s);
    const char exp[]="MING\x10\x61\x7a \x12ab-X"; tests++; if(memcmp(cstr_data(&s),exp,sizeof exp-1)){fails++;printf("ToUpper fail\n");}
    const char src2[]="ABC\x11\x41\x5a"; fs_set(&s,src2,6); eu4cn_ToLower(&s); tests++; if(memcmp(cstr_data(&s),"abc\x11\x41\x5a",6)){fails++;printf("ToLower fail\n");}
    char longs[64]; for(int i=0;i<60;i++) longs[i]= (i%4==0)?0x10:'q'; fs_set(&s,longs,60); eu4cn_ToUpper(&s); tests++;
    for(int i=0;i<60;i++){ char e=(i%4==0)?0x10:((i%4==3)?'Q':'q'); if(cstr_data(&s)[i]!=e){fails++;printf("long ToUpper fail at %d\n",i);break;} } }
  /* spaced */
  { FS name,sp,out; fs_set(&name,"ab\x10\xf1\x82" "c",6); fs_set(&sp," ",1); fs_set(&out,"",0); eu4cn_build_spaced(&out,&name,&sp);
    const char exp[]="a b \x10\xf1\x82 c"; tests++; if(cstr_len(&out)!=sizeof exp-1||memcmp(cstr_data(&out),exp,sizeof exp-1)){fails++;printf("spaced fail len %zu\n",cstr_len(&out));}
    fs_set(&name,"\x10\xf1\x82\x12\xb7\x56",6); fs_set(&out,"",0); fs_set(&sp,"  ",2); eu4cn_build_spaced(&out,&name,&sp);
    tests++; if(cstr_len(&out)!=8||memcmp(cstr_data(&out),"\x10\xf1\x82  \x12\xb7\x56",8)){fails++;printf("spaced2 fail\n");}
    fs_set(&name,"x",1); fs_set(&out,"",0); eu4cn_build_spaced(&out,&name,&sp); tests++; if(cstr_len(&out)!=1){fails++;printf("spaced3 fail\n");} }
  /* curve t via the asm stub */
  { FS s; float a,b,c;
    fs_set(&s,"\x10\xf1\x82\x12\xb7\x56",6); a=t_curvet(&s,0); b=t_curvet(&s,3); tests++;
    if(a!=0.125f||b!=0.875f){fails++;printf("cjk2 %f %f\n",a,b);}
    fs_set(&s,"\x10\xf1\x82 \x12\xb7\x56",7); a=t_curvet(&s,0); b=t_curvet(&s,4); tests++;
    if(a<0.0999f||a>0.1001f||b<0.8999f||b>0.9001f){fails++;printf("spaced %f %f\n",a,b);}
    fs_set(&s,"\x10\xf1\x82\x12\xb7\x56\x10\xd5\x6c",9); a=t_curvet(&s,0); b=t_curvet(&s,3); c=t_curvet(&s,6); tests++;
    if(!(a>0.07f&&a<0.072f&&b>0.499f&&b<0.501f&&c>0.928f&&c<0.93f)){fails++;printf("cjk3 %f %f %f\n",a,b,c);}
    fs_set(&s,"abcd",4); float d=t_curvet(&s,2); tests++; if(d<0.6666f||d>0.6667f){fails++;printf("ascii %f\n",d);}
    fs_set(&s,"\x10\xf1\x82",3); tests++; if(t_curvet(&s,0)!=0.5f){fails++;printf("single %f\n",t_curvet(&s,0));} }
  /* glyph stubs on all real sequences */
  uint8_t *font=calloc(1,0x83538); for(unsigned c=0;c<0x10000;c++) *(uint64_t*)(font+0xe8+8*(uint64_t)c)=0xAB00000000ull|c;
  /* every CJK unified ideograph (U+4E00..U+9FFF), encoded the way the 52 mod stores it */
  static uint8_t buf[3*0x5200]; size_t n=0;
  for(unsigned cp=0x4E00; cp<=0x9FFF; cp++){ unsigned char u[4]={(unsigned char)(0xE0|cp>>12),(unsigned char)(0x80|((cp>>6)&0x3f)),(unsigned char)(0x80|(cp&0x3f)),0};
    if(eu4cn_encode_utf8(u,buf+n,3)==3) n+=3; }
  for(size_t i=0;i+3<=n;i+=3){
    uint8_t s[4]={buf[i],buf[i+1],buf[i+2],'z'}; unsigned w=s[1]|s[2]<<8; switch(s[0]){case 0x11:w-=0xE;break;case 0x12:w+=0x900;break;case 0x13:w+=0x8F2;break;} w&=0xffff; if(w<=0x98F)w=0x2026;
    FS word; fs_set(&word,"\x10",1);
    int idx=5; long r=t_fvba((char*)s,&idx,font); tests++;
    if(r!=(long)(0xAB00000000ull|w)||idx!=7){fails++; if(fails<5)printf("fvba fail %lx %d\n",r,idx);}
    idx=5; r=t_curve((char*)s,&idx,font+0xe8); tests++;
    if(r!=(long)(0xAB00000000ull|w)||idx!=7){fails++; if(fails<5)printf("curve fail %lx %d\n",r,idx);}
  }
  { char s[]="K"; int idx=0; long r=t_curve(s,&idx,font+0xe8); tests++; if(r!=(long)(0xAB00000000ull|'K')||idx!=0){fails++;printf("ascii curve fail\n");} }
  printf("%d tests, %d failures, map CJK counter=%llu\n",tests,fails,(unsigned long long)g_cnt_cjk_map);
  return fails!=0;
}
