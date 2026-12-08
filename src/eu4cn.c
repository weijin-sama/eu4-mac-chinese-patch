/*
 * eu4cn v1.4 - Chinese text patch for EU4 1.37.5.0 on macOS (x86_64 / Rosetta)
 *
 * Loaded with DYLD_INSERT_LIBRARIES. Patches eu4's code in memory only; no game file is changed.
 * All patch sites are checked byte-for-byte first; if any differs, nothing is patched.
 * Log: ~/Documents/Paradox Interactive/Europa Universalis IV/logs/eu4cn.log (or /tmp/eu4cn.log)
 */
typedef unsigned long size_t;
typedef long long off_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef long intptr_t;
typedef unsigned long uintptr_t;

extern int open(const char *, int, ...);
extern long write(int, const void *, size_t);
extern int snprintf(char *, size_t, const char *, ...);
extern int strcmp(const char *, const char *);
extern void *calloc(size_t, size_t);
extern void *dlsym(void *, const char *);
extern char *getenv(const char *);
#define RTLD_DEFAULT ((void *)-2)
extern int toupper(int);
extern int tolower(int);
extern int vm_protect(uint32_t task, uintptr_t addr, size_t size, int set_max, int prot);
extern int vm_allocate(uint32_t task, uintptr_t *addr, size_t size, int flags);
extern uint32_t mach_task_self_;
extern const void *_dyld_get_image_header(uint32_t);
extern intptr_t _dyld_get_image_vmaddr_slide(uint32_t);
extern int pthread_create(void *, const void *, void *(*)(void *), void *);
extern unsigned int sleep(unsigned int);
extern int sysctlbyname(const char *, void *, size_t *, void *, size_t);
extern int getpid(void);

#define O_WRONLY 0x1
#define O_CREAT 0x200
#define O_TRUNC 0x400
#define VM_PROT_READ 1
#define VM_PROT_WRITE 2
#define VM_PROT_EXECUTE 4
#define VM_PROT_COPY 0x10

/* ---- asm stubs and their data (stubs.S) ---- */
extern char stub_rts1[], stub_rts1b[], stub_rts2[], stub_width[], stub_height[],
            stub_reqsize[], stub_realreq[], stub_actreq[], stub_fontid[], cnt_r2tex[], cnt_r3d[],
            stub_r2t_a[], stub_r2t_we[], stub_r2t_b[],
            stub_map_count[], stub_nudge_count[], stub_fvb_a[], stub_fvb_b[], stub_curve[], stub_curve_t[], stub_spaced[], stub_textinput[], stub_setmode[];
extern uint64_t g_ret_rts1, g_ret_rts1b, g_ret_rts1b_ws, g_ret_rts2, g_ret_width, g_ret_height,
                g_ret_reqsize, g_ret_realreq, g_ret_actreq, g_ret_fontid_ok, g_ret_fontid_skip,
                g_ret_fontid_err, g_pText, g_orig_r2tex, g_orig_r3d,
                g_ret_r2t_a, g_ret_r2t_we, g_ret_r2t_we_ws, g_ret_r2t_b,
                g_ret_map_count, g_ret_nudge_count, g_ret_fvb_a, g_ret_fvb_b, g_ret_curve, g_ret_curve_t, g_ret_spaced, g_ret_textinput, g_ret_setmode;
extern volatile uint64_t g_cnt_cjk_render, g_cnt_cjk_width, g_cnt_ext_glyphs, g_cnt_skip_glyphs,
                         g_cnt_r2tex, g_cnt_r3d, g_cnt_cjk_r2t, g_cnt_cjk_map, g_cnt_desktop_mode;

/* ---- logging ---- */
static int g_log = -1;
static void logs(const char *s) {
    size_t n = 0; while (s[n]) n++;
    if (g_log >= 0) write(g_log, s, n);
    write(2, s, n);
}
#define LOG(...) do { char _b[512]; snprintf(_b, sizeof _b, __VA_ARGS__); logs(_b); } while (0)

/* ---- symbols of the main executable ---- */
struct mach_header_64 { uint32_t magic, cputype, cpusubtype, filetype, ncmds, sizeofcmds, flags, reserved; };
struct load_command { uint32_t cmd, cmdsize; };
struct segment_command_64 { uint32_t cmd, cmdsize; char segname[16]; uint64_t vmaddr, vmsize, fileoff, filesize; int32_t maxprot, initprot; uint32_t nsects, flags; };
struct symtab_command { uint32_t cmd, cmdsize, symoff, nsyms, stroff, strsize; };
struct nlist_64 { uint32_t n_strx; uint8_t n_type, n_sect; uint16_t n_desc; uint64_t n_value; };

static intptr_t g_slide;
static const struct nlist_64 *g_syms;
static const char *g_strs;
static uint32_t g_nsyms;

static int init_symtab(void) {
    const struct mach_header_64 *mh = (const struct mach_header_64 *)_dyld_get_image_header(0);
    g_slide = _dyld_get_image_vmaddr_slide(0);
    if (!mh || mh->magic != 0xfeedfacf) return 0;
    const struct segment_command_64 *le = 0; const struct symtab_command *st = 0;
    const uint8_t *p = (const uint8_t *)(mh + 1);
    for (uint32_t i = 0; i < mh->ncmds; i++) {
        const struct load_command *lc = (const struct load_command *)p;
        if (lc->cmd == 0x19 && !strcmp(((const struct segment_command_64 *)lc)->segname, "__LINKEDIT")) le = (const void *)lc;
        if (lc->cmd == 0x2) st = (const void *)lc;
        p += lc->cmdsize;
    }
    if (!le || !st) return 0;
    uintptr_t base = (uintptr_t)g_slide + le->vmaddr - le->fileoff;
    g_syms = (const void *)(base + st->symoff); g_strs = (const char *)(base + st->stroff); g_nsyms = st->nsyms;
    return 1;
}
static uintptr_t find_sym(const char *name) {
    for (uint32_t i = 0; i < g_nsyms; i++) {
        const struct nlist_64 *n = &g_syms[i];
        if ((n->n_type & 0xe0) || (n->n_type & 0x0e) != 0x0e) continue;
        if (!strcmp(g_strs + n->n_strx, name)) return (uintptr_t)(n->n_value + g_slide);
    }
    return 0;
}
#define A(x) ((uintptr_t)(x) + (uintptr_t)g_slide)

/* ---- RenderToTexture: append the 2 payload bytes of a CJK char to the word being built ---- */
typedef void (*cstr_addc_t)(void *self, char c);
static cstr_addc_t g_cstr_addc;
void eu4cn_r2t_append2(void *word, int a, int b) { g_cstr_addc(word, (char)a); g_cstr_addc(word, (char)b); }


/* ---- CString (libc++ string layout, same test the game's own CString::ToUpper uses) ---- */
static inline char *cstr_data(void *s) { unsigned char *p = s; return (p[0] & 1) ? *(char **)(p + 0x10) : (char *)p + 1; }
static inline size_t cstr_len(void *s) { unsigned char *p = s; return (p[0] & 1) ? *(size_t *)(p + 8) : (size_t)(p[0] >> 1); }
static inline int is_esc(unsigned char c) { return c >= 0x10 && c <= 0x13; }

/* CString::ToUpper / ToLower replacements: same as the game's, but leave the 2 bytes after an escape alone */
void eu4cn_ToUpper(void *s) {
    char *d = cstr_data(s); size_t n = cstr_len(s);
    for (size_t i = 0; i < n && d[i]; ) {
        if (is_esc((unsigned char)d[i]) && i + 2 < n) { i += 3; continue; }
        d[i] = (char)toupper((int)(signed char)d[i]); i++;
    }
}
void eu4cn_ToLower(void *s) {
    char *d = cstr_data(s); size_t n = cstr_len(s);
    for (size_t i = 0; i < n && d[i]; ) {
        if (is_esc((unsigned char)d[i]) && i + 2 < n) { i += 3; continue; }
        d[i] = (char)tolower((int)(signed char)d[i]); i++;
    }
}

/* map names: "ABC" + spacer -> "A<sp>B<sp>C", a CJK character (3 bytes) counts as one letter */
typedef void (*cstr_add_cstr_t)(void *self, const char *s);
typedef void (*cstr_add_cstring_t)(void *self, void *other);
static cstr_add_cstr_t g_cstr_add_cstr;
static cstr_add_cstring_t g_cstr_add_cstring;
void eu4cn_build_spaced(void *out, void *name, void *spacer) {
    const char *d = cstr_data(name); size_t n = cstr_len(name);
    for (size_t i = 0; i < n; ) {
        size_t l = (is_esc((unsigned char)d[i]) && i + 2 < n) ? 3 : 1;
        char buf[4] = {0, 0, 0, 0};
        for (size_t k = 0; k < l; k++) buf[k] = d[i + k];
        g_cstr_add_cstr(out, buf);
        i += l;
        if (i < n) g_cstr_add_cstring(out, spacer);
    }
}

/* CurveText: where a letter sits along the name's curve (0 = start, 1 = end).
   Latin names keep the game's own rule: index / (letters - 1).
   Names with Chinese use the spacing rule of the Windows double-byte patch (EU4dll map_justify):
     Chinese char: byte_index / (bytes - 2), other char: byte_index / (bytes - 1), one Chinese char alone: 0.5
   That rule always starts the name at the very beginning of the curve; here the whole name is then
   shifted so both ends get the same margin (centred on the curve). */
static float g_curve_default = 1.0f;
float eu4cn_curve_t(void *s, int bi) {
    const unsigned char *d = (const unsigned char *)cstr_data(s); int n = (int)cstr_len(s);
    int cjk = 0, cur_cjk = 0, last = 0, last_cjk = 0, li = 0, total = 0;
    for (int i = 0; i < n; ) {
        int l = (is_esc(d[i]) && i + 2 < n) ? 3 : 1;
        if (l == 3) cjk = 1;
        if (i == bi) cur_cjk = (l == 3);
        if (i < bi) li++;
        last = i; last_cjk = (l == 3);
        total++; i += l;
    }
    if (!cjk) return total < 2 ? g_curve_default : (float)li / (float)(total - 1);
    if (n <= 3) return 0.5f;
    float t  = cur_cjk  ? (float)bi   / (float)(n - 2) : (float)bi   / (float)(n - 1);
    float tl = last_cjk ? (float)last / (float)(n - 2) : (float)last / (float)(n - 1);
    return t + (1.0f - tl) * 0.5f;
}


static int vtable_set(uintptr_t vt, int index, const void *fn, uintptr_t *orig);
/* ======================= Chinese text input ======================= */

/* UTF-8 -> game text, using the same escape encoding as the 52 mod / EU4dll */
static int is_special(unsigned b) {
    switch (b) {
    case 0xA4: case 0xA3: case 0xA7: case 0x24: case 0x5B: case 0x00: case 0x5C: case 0x20: case 0x0D:
    case 0x0A: case 0x22: case 0x7B: case 0x7D: case 0x40: case 0x80: case 0x7E: case 0x2F: case 0x5F:
    case 0xBD: case 0x3B: case 0x5D: case 0x3D: case 0x23: case 0x3F: case 0x3A: case 0x3C: case 0x3E:
    case 0x2A: case 0x7C: return 1;
    }
    return 0;
}
static int cp1252_byte(unsigned cp) {
    static const unsigned short map[][2] = {
        {0x20AC,0x80},{0x201A,0x82},{0x0192,0x83},{0x201E,0x84},{0x2026,0x85},{0x2020,0x86},{0x2021,0x87},
        {0x02C6,0x88},{0x2030,0x89},{0x0160,0x8A},{0x2039,0x8B},{0x0152,0x8C},{0x017D,0x8E},{0x2018,0x91},
        {0x2019,0x92},{0x201C,0x93},{0x201D,0x94},{0x2022,0x95},{0x2013,0x96},{0x2014,0x97},{0x02DC,0x98},
        {0x2122,0x99},{0x0161,0x9A},{0x203A,0x9B},{0x0153,0x9C},{0x017E,0x9E},{0x0178,0x9F}};
    for (unsigned i = 0; i < sizeof map / sizeof map[0]; i++) if (map[i][0] == cp) return map[i][1];
    return -1;
}
int eu4cn_encode_utf8(const unsigned char *s, unsigned char *out, int outmax) {
    int n = 0;
    while (*s && n + 3 <= outmax) {
        unsigned cp; int l;
        unsigned c = s[0];
        if (c < 0x80) { cp = c; l = 1; }
        else if ((c & 0xE0) == 0xC0 && (s[1] & 0xC0) == 0x80) { cp = ((c & 0x1F) << 6) | (s[1] & 0x3F); l = 2; }
        else if ((c & 0xF0) == 0xE0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80) {
            cp = ((c & 0x0F) << 12) | ((s[1] & 0x3F) << 6) | (s[2] & 0x3F); l = 3; }
        else if ((c & 0xF8) == 0xF0 && s[1] && s[2] && s[3]) { s += 4; continue; }   /* emoji etc.: not in the font */
        else { s++; continue; }
        s += l;
        if (cp == 0) break;
        int cb = cp1252_byte(cp);
        if (cb >= 0) { out[n++] = (unsigned char)cb; continue; }
        if (cp < 0x100) { out[n++] = (unsigned char)cp; continue; }
        if (cp > 0x100 && cp < 0xA00) cp += 0xE000;
        unsigned hi = (cp >> 8) & 0xFF, lo = cp & 0xFF, esc = 0x10;
        if (is_special(hi)) esc += 2;
        if (is_special(lo)) esc += 1;
        if (esc == 0x11 || esc == 0x13) lo = (lo + 14) & 0xFF;
        if (esc == 0x12 || esc == 0x13) hi = (hi - 9) & 0xFF;
        out[n++] = (unsigned char)esc; out[n++] = (unsigned char)lo; out[n++] = (unsigned char)hi;
    }
    return n;
}

/* SDL_TEXTINPUT: dispatch one CTextInputEvent per byte (the game used only the first byte) */
typedef void (*fn_tie_ctor)(void *self, int c);
typedef void (*fn_ie_ctor)(void *self, const void *tie);
typedef void (*fn_ie_dtor)(void *self);
static fn_tie_ctor g_tie_ctor; static fn_ie_ctor g_ie_ctor; static fn_ie_dtor g_ie_dtor;
static volatile uint64_t g_cnt_input_bytes;
void eu4cn_text_input(void *handler, const unsigned char *text, void *keyboard, int arg) {
    if (keyboard) {
        void (*notify)(void *, int, int, int) = (*(void (***)(void *, int, int, int))keyboard)[0x28 / 8];
        notify(keyboard, 0x303, arg, 0);
    }
    unsigned char buf[3 * 32 + 4];
    int n = eu4cn_encode_utf8(text, buf, (int)sizeof buf);
    for (int i = 0; i < n; i++) {
        _Alignas(16) unsigned char tie[64];
        _Alignas(16) unsigned char ie[256];
        g_tie_ctor(tie, (int)(signed char)buf[i]);
        g_ie_ctor(ie, tie);
        void (*dispatch)(void *, void *) = (*(void (***)(void *, void *))handler)[0x20 / 8];
        dispatch(handler, ie);
        g_ie_dtor(ie);
        g_cnt_input_bytes++;
    }
}

/* CTextBuffer editing: backspace / delete / left / right step over a whole Chinese character */
typedef void (*fn_tb)(void *);
typedef int (*fn_tb_int)(void *);
static fn_tb o_bs, o_del, o_ml, o_mr;
static fn_tb_int g_tb_cursor;
static int g_edit_depth;
static int tb_has_sel(void *tb) { return ((char (*)(void *))((*(void ***)tb)[0x170 / 8]))(tb) != 0; }
static int seq_len(const unsigned char *d, int n, int i) { return (i < n && is_esc(d[i]) && i + 2 < n) ? 3 : 1; }
static int tb_prev_len(void *tb) {
    void *str = (char *)tb + 0x30; const unsigned char *d = (const unsigned char *)cstr_data(str); int n = (int)cstr_len(str);
    int p = g_tb_cursor(tb);
    if (p <= 0 || p > n) return 1;
    int i = 0, last = 0;
    while (i < p) { last = i; i += seq_len(d, n, i); }
    return (i == p) ? p - last : 1;
}
static int tb_next_len(void *tb) {
    void *str = (char *)tb + 0x30; const unsigned char *d = (const unsigned char *)cstr_data(str); int n = (int)cstr_len(str);
    int p = g_tb_cursor(tb);
    if (p < 0 || p >= n) return 1;
    int i = 0;
    while (i < p) i += seq_len(d, n, i);
    return (i == p) ? seq_len(d, n, p) : 1;
}
void eu4cn_tb_backspace(void *tb) {
    int k = (g_edit_depth || tb_has_sel(tb)) ? 1 : tb_prev_len(tb);
    g_edit_depth++; while (k--) o_bs(tb); g_edit_depth--;
}
void eu4cn_tb_delete(void *tb) {
    int k = (g_edit_depth || tb_has_sel(tb)) ? 1 : tb_next_len(tb);
    g_edit_depth++; while (k--) o_del(tb); g_edit_depth--;
}
void eu4cn_tb_left(void *tb) {
    int k = g_edit_depth ? 1 : tb_prev_len(tb);
    g_edit_depth++; while (k--) o_ml(tb); g_edit_depth--;
}
void eu4cn_tb_right(void *tb) {
    int k = g_edit_depth ? 1 : tb_next_len(tb);
    g_edit_depth++; while (k--) o_mr(tb); g_edit_depth--;
}

/* IME: while pinyin is being composed, Backspace/Enter/Esc/arrows belong to the input method, not the game */
typedef int (*fn_sdl_filter)(void *ud, void *ev);
typedef void (*fn_set_filter)(fn_sdl_filter f, void *ud);
typedef int (*fn_get_filter)(fn_sdl_filter *f, void **ud);
static fn_set_filter g_sdl_set_filter_real, g_sdl_set_filter;
static fn_get_filter g_sdl_get_filter_real, g_sdl_get_filter;
static fn_sdl_filter g_prev_filter; static void *g_prev_ud;
typedef struct { int x, y, w, h; } sdl_rect;
static void *(*g_sdl_kbd_focus)(void);
static void (*g_sdl_win_size)(void *, int *, int *);
static void (*g_sdl_drawable)(void *, int *, int *);
static void (*g_sdl_set_rect)(const sdl_rect *);
static volatile int g_composing;

/* In SDL's exclusive fullscreen the game window sits at the "shielding" window level, above the
   input method's candidate window, so the candidates are invisible. While pinyin is being composed
   the window is moved down to the normal level and put back as soon as the text is committed.
   Not done when a display is captured (changed resolution): there the window must stay on top. */
static void *(*g_objc_msgSend)(void);
static void *(*g_sel_register)(const char *);
static void *(*g_objc_get_class)(const char *);
static int (*g_cg_is_captured)(uint32_t);
static uint32_t (*g_cg_main_display)(void);
static int (*g_sdl_wminfo)(void *, void *);
static void *g_lowered_win; static long g_saved_level;
static volatile uint64_t g_cnt_ime_lower;
static void *game_nswindow(void) {
    if (g_sdl_kbd_focus && g_sdl_wminfo) {
        void *w = g_sdl_kbd_focus();
        if (w) {
            _Alignas(8) unsigned char info[256] = {0};
            info[0] = 2; info[1] = 0; info[2] = 14;                       /* SDL_version 2.0.14 */
            if (g_sdl_wminfo(w, info) && *(int *)(info + 4) == 4 /* SDL_SYSWM_COCOA */) return *(void **)(info + 8);
        }
    }
    if (g_objc_get_class) {
        void *app = ((void *(*)(void *, void *))g_objc_msgSend)(g_objc_get_class("NSApplication"), g_sel_register("sharedApplication"));
        if (app) return ((void *(*)(void *, void *))g_objc_msgSend)(app, g_sel_register("keyWindow"));
    }
    return 0;
}
/* The game calls SDL_StartTextInput once, before its window exists, so SDL's hidden text-input view
   (the one the input method talks to) never gets put into the game window. Typing still works, but the
   input method cannot tell where the text is and shows no candidate list. SDL_StartTextInput again,
   once the window has keyboard focus, puts the view into the window (SDL does nothing if it already is). */
static void (*g_sdl_start_ti)(void);
static void *(*g_sdl_video_device)(void);
static volatile uint64_t g_cnt_attach; static int g_ime_logs;
static void *msg0(void *o, const char *s) { return ((void *(*)(void *, void *))g_objc_msgSend)(o, g_sel_register(s)); }
static void *field_edit(void) {                                        /* SDL_VideoData->fieldEdit (offsets from Cocoa_StartTextInput) */
    if (!g_sdl_video_device) return 0;
    char *dev = (char *)g_sdl_video_device(); if (!dev) return 0;
    char *vd = *(char **)(dev + 0x558); if (!vd) return 0;
    return *(void **)(vd + 0x10);
}
static int input_view_ok(void *win) {
    if (!g_objc_msgSend || !g_sel_register || !win) return -1;
    void *fe = field_edit(); if (!fe) return 0;
    return msg0(fe, "window") == win && msg0(win, "firstResponder") == fe;
}
static void ensure_input_view(void) {
    if (!g_sdl_start_ti || !g_sdl_kbd_focus || !g_sdl_kbd_focus()) return;
    void *win = game_nswindow();
    if (input_view_ok(win) == 1) return;
    g_sdl_start_ti();
    void *fe = field_edit();
    if (fe && win && input_view_ok(win) == 0 && msg0(fe, "window") == win)  /* in the window but not focused */
        ((void (*)(void *, void *, void *))g_objc_msgSend)(win, g_sel_register("makeFirstResponder:"), fe);
    g_cnt_attach++;
    if (g_cnt_attach <= 5) LOG("input: text view put into game window (#%llu), ok=%d\n", (unsigned long long)g_cnt_attach, input_view_ok(win));
}
static void ime_begin(void) {
    if (!g_objc_msgSend || !g_sel_register || g_lowered_win) return;
    int cap = g_cg_is_captured && g_cg_main_display && g_cg_is_captured(g_cg_main_display());
    void *win = game_nswindow();
    long lvl = win ? ((long (*)(void *, void *))g_objc_msgSend)(win, g_sel_register("level")) : -1;
    if (g_ime_logs < 8) { g_ime_logs++; LOG("ime: composing, window=%p level=%ld captured=%d text-view-ok=%d\n", win, lvl, cap, input_view_ok(win)); }
    if (cap || !win) return;
    if (lvl <= 0) return;                                                 /* already normal: windowed mode */
    g_saved_level = lvl; g_lowered_win = win;
    ((void (*)(void *, void *, long))g_objc_msgSend)(win, g_sel_register("setLevel:"), 0L);
    g_cnt_ime_lower++;
}
static void ime_end(void) {
    if (!g_lowered_win) return;
    ((void (*)(void *, void *, long))g_objc_msgSend)(g_lowered_win, g_sel_register("setLevel:"), g_saved_level);
    g_lowered_win = 0;
}
static int eu4cn_sdl_filter(void *ud, void *ev) {
    uint32_t type = *(uint32_t *)ev;
    if (type == 0x302) {                                                  /* SDL_TEXTEDITING */
        int now = ((const char *)ev)[12] != 0;
        if (now && !g_composing) ime_begin();
        if (!now && g_composing) ime_end();
        g_composing = now;
    } else if (type == 0x303) {                                           /* SDL_TEXTINPUT */
        if (g_composing) ime_end();
        g_composing = 0;
    } else if (type == 0x300 && !g_composing) {                           /* SDL_KEYDOWN, before the IME sees the key */
        ensure_input_view();
    } else if ((type == 0x300 || type == 0x301) && g_composing) {        /* SDL_KEYDOWN/UP */
        int32_t sym = *(int32_t *)((char *)ev + 20);
        if (sym == 8 || sym == 9 || sym == 13 || sym == 27 || sym == 127 ||
            (sym >= 0x4000004F && sym <= 0x40000052) || sym == 0x40000058) return 0;
    }
    return g_prev_filter ? g_prev_filter(g_prev_ud, ev) : 1;
}
static void install_filter(fn_get_filter get, fn_set_filter set) {
    fn_sdl_filter cur = 0; void *ud = 0;
    if (get && get(&cur, &ud) && cur == eu4cn_sdl_filter) return;
    if (cur != eu4cn_sdl_filter) { g_prev_filter = cur; g_prev_ud = ud; }
    if (set) set(eu4cn_sdl_filter, 0);
}

/* IME candidate window next to the focused edit box */
static fn_tb o_givefocus;
void eu4cn_editbox_givefocus(void *eb) {
    o_givefocus(eb);
    install_filter(g_sdl_get_filter, g_sdl_set_filter);
    ensure_input_view();
    if (!g_sdl_kbd_focus || !g_sdl_win_size || !g_sdl_drawable || !g_sdl_set_rect) return;
    uint64_t pos = ((uint64_t (*)(void *))((*(void ***)eb)[0xe0 / 8]))(eb);
    uint64_t siz = ((uint64_t (*)(void *))((*(void ***)eb)[0xe8 / 8]))(eb);
    void *win = g_sdl_kbd_focus();
    if (!win) return;
    int ww = 0, wh = 0, dw = 0, dh = 0;
    g_sdl_win_size(win, &ww, &wh); g_sdl_drawable(win, &dw, &dh);
    float sx = (dw > 0 && ww > 0) ? (float)ww / dw : 1.0f, sy = (dh > 0 && wh > 0) ? (float)wh / dh : 1.0f;
    sdl_rect r = { (int)((int32_t)(uint32_t)pos * sx), (int)((int32_t)(pos >> 32) * sy),
                   (int)((int32_t)(uint32_t)siz * sx), (int)((int32_t)(siz >> 32) * sy) };
    if (r.w <= 0) r.w = 1;
    if (r.h <= 0) r.h = 1;
    if (ww > 0 && wh > 0) {
        if (r.x < 0 || r.x >= ww) r.x = ww / 3;
        if (r.y < 0 || r.y >= wh) r.y = wh / 2;
        if (r.x + r.w > ww) r.w = ww - r.x;
        if (r.y + r.h > wh) r.h = wh - r.y;
    }
    g_sdl_set_rect(&r);
    static int logged; if (logged < 5) { logged++; LOG("input: edit box focus, IME rect %d,%d %dx%d (window %dx%d, drawable %dx%d)\n", r.x, r.y, r.w, r.h, ww, wh, dw, dh); }
}

/* vtable slots (EU4 1.37.5.0): pointer address, expected original function, replacement */
struct vslot { uintptr_t slot; uintptr_t orig; void *repl; fn_tb *save; };
static int setup_input(void) {
    g_tie_ctor = (fn_tie_ctor)find_sym("__ZN15CTextInputEventC1Ec");
    g_ie_ctor  = (fn_ie_ctor)find_sym("__ZN11CInputEventC1ERK15CTextInputEvent");
    g_ie_dtor  = (fn_ie_dtor)find_sym("__ZN11CInputEventD1Ev");
    g_tb_cursor = (fn_tb_int)find_sym("__ZN11CTextBuffer25GetCursorPositionInStringEv");
    g_sdl_set_filter_real = (fn_set_filter)find_sym("_SDL_SetEventFilter_REAL");
    g_sdl_get_filter_real = (fn_get_filter)find_sym("_SDL_GetEventFilter_REAL");
    g_sdl_set_filter = (fn_set_filter)find_sym("_SDL_SetEventFilter");
    g_sdl_get_filter = (fn_get_filter)find_sym("_SDL_GetEventFilter");
    g_sdl_kbd_focus = (void *(*)(void))find_sym("_SDL_GetKeyboardFocus");
    g_sdl_win_size = (void (*)(void *, int *, int *))find_sym("_SDL_GetWindowSize");
    g_sdl_drawable = (void (*)(void *, int *, int *))find_sym("_SDL_GL_GetDrawableSize");
    g_sdl_set_rect = (void (*)(const sdl_rect *))find_sym("_SDL_SetTextInputRect");
    g_sdl_wminfo = (int (*)(void *, void *))find_sym("_SDL_GetWindowWMInfo");
    g_sdl_start_ti = (void (*)(void))find_sym("_SDL_StartTextInput_REAL");
    g_sdl_video_device = (void *(*)(void))find_sym("_SDL_GetVideoDevice");
    g_objc_msgSend = (void *(*)(void))dlsym(RTLD_DEFAULT, "objc_msgSend");
    g_sel_register = (void *(*)(const char *))dlsym(RTLD_DEFAULT, "sel_registerName");
    g_objc_get_class = (void *(*)(const char *))dlsym(RTLD_DEFAULT, "objc_getClass");
    g_cg_is_captured = (int (*)(uint32_t))dlsym(RTLD_DEFAULT, "CGDisplayIsCaptured");
    g_cg_main_display = (uint32_t (*)(void))dlsym(RTLD_DEFAULT, "CGMainDisplayID");
    LOG("input: objc=%s CG=%s wminfo=%s start=%s\n", (g_objc_msgSend && g_sel_register) ? "ok" : "missing",
        (g_cg_is_captured && g_cg_main_display) ? "ok" : "missing", g_sdl_wminfo ? "ok" : "missing", g_sdl_start_ti ? "ok" : "missing");
    if (!g_tie_ctor || !g_ie_ctor || !g_ie_dtor || !g_tb_cursor) { LOG("input: game functions missing, input not patched\n"); return 0; }

    o_bs = (fn_tb)A(0x1015022ce); o_del = (fn_tb)A(0x101502624); o_ml = (fn_tb)A(0x10150193a); o_mr = (fn_tb)A(0x1015019e2);
    o_givefocus = (fn_tb)A(0x10148a9ca);
    struct vslot V[] = {
        /* CTextBuffer */
        {0x101d8d6c0, 0x10150193a, (void *)eu4cn_tb_left, 0},  {0x101d8d6d0, 0x1015019e2, (void *)eu4cn_tb_right, 0},
        {0x101d8d728, 0x1015022ce, (void *)eu4cn_tb_backspace, 0}, {0x101d8d730, 0x101502624, (void *)eu4cn_tb_delete, 0},
        /* CTextBuffer inside CEditBox */
        {0x101d84128, 0x10150193a, (void *)eu4cn_tb_left, 0},  {0x101d84138, 0x1015019e2, (void *)eu4cn_tb_right, 0},
        {0x101d84190, 0x1015022ce, (void *)eu4cn_tb_backspace, 0}, {0x101d84198, 0x101502624, (void *)eu4cn_tb_delete, 0},
        /* CEditBox::GiveFocus */
        {0x101d83e70, 0x10148a9ca, (void *)eu4cn_editbox_givefocus, 0},
    };
    int nv = (int)(sizeof V / sizeof V[0]);
    for (int i = 0; i < nv; i++)
        if (*(uintptr_t *)A(V[i].slot) != A(V[i].orig)) { LOG("input: vtable slot %p differs, input not patched\n", (void *)A(V[i].slot)); return 0; }
    for (int i = 0; i < nv; i++) vtable_set(A(V[i].slot) - 16, 0, V[i].repl, 0);
    install_filter(g_sdl_get_filter_real, g_sdl_set_filter_real);
    return 1;
}

/* ---- operator new replacement for font objects: zeroed memory ---- */
void *eu4cn_font_new(size_t n) { return calloc(1, n); }

/* ---- near thunks: jmp [rip+0]; .quad target  (within +-2GB of the game code) ---- */
static uint8_t *g_near; static size_t g_near_used;
#define NEAR_SIZE 0x1000
static int alloc_near(void) {
    for (uintptr_t a = 0x102800000ul; a < 0x140000000ul; a += 0x100000) {
        uintptr_t addr = a + (uintptr_t)g_slide;
        if (vm_allocate(mach_task_self_, &addr, NEAR_SIZE, 0 /* fixed */) == 0) { g_near = (uint8_t *)addr; return 1; }
    }
    return 0;
}
static uintptr_t make_thunk(const void *target) {
    uint8_t *p = g_near + g_near_used;
    p[0] = 0xFF; p[1] = 0x25; p[2] = p[3] = p[4] = p[5] = 0;
    uint64_t t = (uint64_t)(uintptr_t)target;
    for (int i = 0; i < 8; i++) p[6 + i] = (uint8_t)(t >> (8 * i));
    g_near_used += 16;
    return (uintptr_t)p;
}

/* ---- patch table ---- */
enum { K_JMP, K_CALL, K_BYTES };
struct patch {
    const char *name;
    uintptr_t addr;
    uint8_t len;
    uint8_t orig[20];
    int kind;
    const void *target;      /* K_JMP / K_CALL */
    uint8_t repl[20];        /* K_BYTES */
};

static struct patch P[] = {
    /* font objects: +512KB, zero-filled, so glyph slots for code points up to 0xFFFF exist */
    {"CEU3BitmapFont size", 0x100ede03f, 5, {0xbf,0x38,0x35,0x00,0x00}, K_BYTES, 0, {0xbf,0x38,0x35,0x08,0x00}},
    {"CEU3BitmapFont new",  0x100ede044, 5, {0xe8,0x23,0xe8,0x9e,0x00}, K_CALL, (void *)eu4cn_font_new, {0}},
    {"CBitmapFont size",    0x1014a0d25, 5, {0xbf,0x00,0x35,0x00,0x00}, K_BYTES, 0, {0xbf,0x00,0x35,0x08,0x00}},
    {"CBitmapFont new",     0x1014a0d2a, 5, {0xe8,0x3d,0xbb,0x42,0x00}, K_CALL, (void *)eu4cn_font_new, {0}},
    /* .fnt char ids up to 0xFFFF */
    {"ParseFontFile id",    0x10146cde7, 13, {0x41,0x81,0xfe,0xff,0x00,0x00,0x00,0x0f,0x87,0xf8,0x01,0x00,0x00}, K_JMP, stub_fontid, {0}},
    /* texture files up to 64MB (map font is ~49MB) */
    {"LoadTexture limit 1", 0x1015d9521, 6, {0x81,0xfb,0xff,0xff,0xff,0x00}, K_BYTES, 0, {0x81,0xfb,0xff,0xff,0xff,0x03}},
    {"LoadTexture limit 2", 0x1015d9717, 7, {0x41,0x81,0xfc,0xff,0xff,0xff,0x00}, K_BYTES, 0, {0x41,0x81,0xfc,0xff,0xff,0xff,0x03}},
    {"ReloadTexture limit", 0x1015dabf9, 7, {0x41,0x81,0xfe,0xff,0xff,0xff,0x00}, K_BYTES, 0, {0x41,0x81,0xfe,0xff,0xff,0xff,0x03}},
    /* glyph lookups */
    {"RenderToScreen layout", 0x101470cb2, 11, {0x4c,0x89,0xf1,0x4d,0x8b,0xb4,0xd6,0xe8,0x00,0x00,0x00}, K_JMP, stub_rts1, {0}},
    {"RenderToScreen wordend", 0x101470d66, 12, {0x66,0x41,0x83,0x7e,0x06,0x00,0x0f,0x84,0x8b,0x02,0x00,0x00}, K_JMP, stub_rts1b, {0}},
    {"RenderToScreen draw",   0x101471e44, 8, {0x49,0x8b,0x9c,0xc6,0xe8,0x00,0x00,0x00}, K_JMP, stub_rts2, {0}},
    {"GetWidthOfString",      0x101472f7e, 8, {0x48,0x8b,0x9c,0xf7,0xe8,0x00,0x00,0x00}, K_JMP, stub_width, {0}},
    {"GetHeightOfString",     0x101472bf4, 11, {0x0f,0xb6,0x00,0x48,0x8b,0x84,0xc3,0xe8,0x00,0x00,0x00}, K_JMP, stub_height, {0}},
    {"GetRequiredSize",       0x101475957, 11, {0x0f,0xb6,0x00,0x49,0x8b,0x9c,0xc4,0xe8,0x00,0x00,0x00}, K_JMP, stub_reqsize, {0}},
    {"GetActualRealRequiredSizeActually", 0x101476267, 11, {0x0f,0xb6,0x00,0x49,0x8b,0x9c,0xc5,0xe8,0x00,0x00,0x00}, K_JMP, stub_realreq, {0}},
    {"RenderToTexture layout", 0x10146da2b, 11, {0x0f,0xb6,0x00,0x49,0x8b,0x9c,0xc7,0xe8,0x00,0x00,0x00}, K_JMP, stub_r2t_a, {0}},
    {"RenderToTexture wordend", 0x10146dc80, 7, {0x66,0x83,0x7b,0x06,0x00,0x74,0x08}, K_JMP, stub_r2t_we, {0}},
    {"RenderToTexture draw",   0x10146f8f3, 11, {0x0f,0xb6,0x00,0x4d,0x8b,0x94,0xc6,0xe8,0x00,0x00,0x00}, K_JMP, stub_r2t_b, {0}},
    /* map names */
    {"CString::ToUpper",        0x101866f48, 6, {0x55,0x48,0x89,0xe5,0x41,0x57}, K_JMP, (void *)eu4cn_ToUpper, {0}},
    {"CString::ToLower",        0x101866ee2, 6, {0x55,0x48,0x89,0xe5,0x41,0x57}, K_JMP, (void *)eu4cn_ToLower, {0}},
    {"AddNameArea spacing",     0x100e0d4bd, 7, {0x48,0x8d,0xbd,0x70,0xff,0xff,0xff}, K_JMP, stub_spaced, {0}},
    {"AddNameArea count",       0x100e0d88e, 11, {0x0f,0xb6,0x00,0x49,0x8b,0x84,0xc6,0xe8,0x00,0x00,0x00}, K_JMP, stub_map_count, {0}},
    {"AddNudgedNames count",    0x100e0f438, 11, {0x0f,0xb6,0x00,0x49,0x8b,0x84,0xc6,0xe8,0x00,0x00,0x00}, K_JMP, stub_nudge_count, {0}},
    {"FillVertexBuffer layout", 0x1014745ae, 11, {0x0f,0xb6,0x00,0x4d,0x8b,0xac,0xc7,0xe8,0x00,0x00,0x00}, K_JMP, stub_fvb_a, {0}},
    {"FillVertexBuffer draw",   0x101474a2d, 11, {0x0f,0xb6,0x00,0x49,0x8b,0x84,0xc7,0xe8,0x00,0x00,0x00}, K_JMP, stub_fvb_b, {0}},
    {"CurveText glyph",         0x100e0e875, 7, {0x0f,0xb6,0x00,0x4d,0x8b,0x3c,0xc4}, K_JMP, stub_curve, {0}},
    {"CurveText position",      0x100e0e95f, 16, {0xf3,0x0f,0x2a,0xb5,0x50,0xff,0xff,0xff,0xf3,0x0f,0x5e,0xb5,0xd4,0xfe,0xff,0xff}, K_JMP, stub_curve_t, {0}},
    /* text input */
    {"SDL_TEXTINPUT handler",   0x101407de1, 11, {0x8a,0x5d,0xa4,0x84,0xdb,0x0f,0x89,0xd1,0x02,0x00,0x00}, K_JMP, stub_textinput, {0}},
    /* fullscreen at the desktop size without capturing the display (so the IME candidate list can show) */
    {"Cocoa_SetDisplayMode",    0x10138fa45, 11, {0x4c,0x8b,0x6a,0x10,0xc7,0x45,0xd4,0x00,0x00,0x00,0x00}, K_JMP, stub_setmode, {0}},
    {"GetActualRequiredSize", 0x101475179, 18, {0x0f,0xb6,0x00,0x48,0x8b,0x8d,0xd8,0xee,0xff,0xff,0x4c,0x8b,0xa4,0xc1,0xe8,0x00,0x00,0x00}, K_JMP, stub_actreq, {0}},
};
#define NP (int)(sizeof P / sizeof P[0])

static int write_text(uintptr_t addr, const uint8_t *bytes, size_t n) {
    uintptr_t pg = addr & ~0xFFFul;
    size_t sz = ((addr + n + 0xFFF) & ~0xFFFul) - pg;
    int kr = vm_protect(mach_task_self_, pg, sz, 0, VM_PROT_READ | VM_PROT_WRITE | VM_PROT_COPY);
    if (kr) return kr;
    for (size_t i = 0; i < n; i++) ((volatile uint8_t *)addr)[i] = bytes[i];
    return vm_protect(mach_task_self_, pg, sz, 0, VM_PROT_READ | VM_PROT_EXECUTE);
}

static int vtable_set(uintptr_t vt, int index, const void *fn, uintptr_t *orig) {
    uintptr_t *slot = (uintptr_t *)(vt + 16 + 8 * (uintptr_t)index);
    if (orig) *orig = *slot;
    int kr = vm_protect(mach_task_self_, (uintptr_t)slot & ~0xFFFul, 0x1000, 0, VM_PROT_READ | VM_PROT_WRITE);
    if (kr) return kr;
    *slot = (uintptr_t)fn;
    return 0;
}

static void *reporter(void *arg) {
    (void)arg;
    for (int t = 10;; t += (t < 120 ? 10 : 60)) {
        sleep(t < 120 ? 10 : 60);
        LOG("[t=%4ds] font: CJK glyphs loaded=%llu skipped(<=0x98F)=%llu | CJK chars drawn=%llu measured=%llu | RenderToTexture calls=%llu CJK=%llu | map CJK=%llu | typed bytes=%llu ime-lower=%llu view-attach=%llu fullscreen-no-capture=%llu\n",
            t, (unsigned long long)g_cnt_ext_glyphs, (unsigned long long)g_cnt_skip_glyphs,
            (unsigned long long)g_cnt_cjk_render, (unsigned long long)g_cnt_cjk_width,
            (unsigned long long)g_cnt_r2tex, (unsigned long long)g_cnt_cjk_r2t, (unsigned long long)g_cnt_cjk_map, (unsigned long long)g_cnt_input_bytes, (unsigned long long)g_cnt_ime_lower, (unsigned long long)g_cnt_attach, (unsigned long long)g_cnt_desktop_mode);
    }
    return 0;
}

__attribute__((constructor)) static void eu4cn_init(void) {
    const char *home = getenv("HOME");
    if (home) { char p[1024]; snprintf(p, sizeof p, "%s/Documents/Paradox Interactive/Europa Universalis IV/logs/eu4cn.log", home);
                g_log = open(p, O_WRONLY | O_CREAT | O_TRUNC, 0644); }
    if (g_log < 0) g_log = open("/tmp/eu4cn.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    LOG("eu4cn v1.4 loaded, pid=%d\n", getpid());
    int tr = -1; size_t sz = sizeof tr;
    sysctlbyname("sysctl.proc_translated", &tr, &sz, 0, 0);
    LOG("Rosetta: %s\n", tr == 1 ? "yes" : tr == 0 ? "no" : "unknown");

    if (!init_symtab()) { LOG("FAIL: cannot read eu4 symbol table, nothing patched\n"); return; }
    uintptr_t pText = find_sym("__ZN12_GLOBAL__N_15pTextE");
    uintptr_t vtE = find_sym("__ZTV14CEU3BitmapFont");
    uintptr_t vtB = find_sym("__ZTV11CBitmapFont");
    g_cstr_addc = (cstr_addc_t)find_sym("__ZN7CStringpLEc");
    g_cstr_add_cstr = (cstr_add_cstr_t)find_sym("__ZN7CStringpLEPKc");
    g_cstr_add_cstring = (cstr_add_cstring_t)find_sym("__ZN7CStringpLERKS_");
    if (!g_cstr_addc || !g_cstr_add_cstr || !g_cstr_add_cstring) { LOG("FAIL: CString functions not found, nothing patched\n"); return; }
    g_curve_default = *(const float *)A(0x101a2a090);
    LOG("slide=0x%lx pText=%p vtables=%p,%p\n", (long)g_slide, (void *)pText, (void *)vtE, (void *)vtB);
    if (!pText || !vtE || !vtB) { LOG("FAIL: symbols missing, nothing patched\n"); return; }

    /* 1. verify every site before touching anything */
    int bad = 0;
    for (int i = 0; i < NP; i++) {
        const uint8_t *m = (const uint8_t *)A(P[i].addr);
        for (int j = 0; j < P[i].len; j++) if (m[j] != P[i].orig[j]) { LOG("MISMATCH at %s (%p)\n", P[i].name, (void *)m); bad = 1; break; }
    }
    if (bad) { LOG("FAIL: game code differs from EU4 1.37.5.0 (Mac). Nothing patched.\n"); return; }

    if (!alloc_near()) { LOG("FAIL: no memory near game code, nothing patched\n"); return; }
    LOG("near thunks at %p\n", (void *)g_near);

    /* 2. return addresses for the stubs */
    g_ret_rts1 = A(0x101470cbd);  g_ret_rts1b = A(0x101470d72); g_ret_rts1b_ws = A(0x101470ffd);
    g_ret_rts2 = A(0x101471e4c);  g_ret_width = A(0x101472f86); g_ret_height = A(0x101472bff);
    g_ret_reqsize = A(0x101475962); g_ret_realreq = A(0x101476272); g_ret_actreq = A(0x10147518b);
    g_ret_fontid_ok = A(0x10146cdf4); g_ret_fontid_skip = A(0x10146cb8a); g_ret_fontid_err = A(0x10146cfec);
    g_pText = pText;
    g_ret_textinput = A(0x101408128);
    g_ret_setmode = A(0x10138fa50);
    g_ret_map_count = A(0x100e0d899); g_ret_nudge_count = A(0x100e0f443); g_ret_fvb_a = A(0x1014745b9);
    g_ret_fvb_b = A(0x101474a38); g_ret_curve = A(0x100e0e87c); g_ret_curve_t = A(0x100e0e96f); g_ret_spaced = A(0x100e0d566);
    g_ret_r2t_a = A(0x10146da36); g_ret_r2t_we = A(0x10146dc87); g_ret_r2t_we_ws = A(0x10146dc8f); g_ret_r2t_b = A(0x10146f8fe);

    /* 3. build replacement bytes */
    uint8_t buf[NP][20];
    for (int i = 0; i < NP; i++) {
        uintptr_t site = A(P[i].addr);
        if (P[i].kind == K_BYTES) { for (int j = 0; j < P[i].len; j++) buf[i][j] = P[i].repl[j]; continue; }
        uintptr_t th = make_thunk(P[i].target);
        long rel = (long)th - (long)(site + 5);
        if (rel > 0x7fffffffL || rel < -0x80000000L) { LOG("FAIL: thunk too far for %s\n", P[i].name); return; }
        buf[i][0] = P[i].kind == K_CALL ? 0xE8 : 0xE9;
        for (int b = 0; b < 4; b++) buf[i][1 + b] = (uint8_t)((uint32_t)rel >> (8 * b));
        for (int j = 5; j < P[i].len; j++) buf[i][j] = 0x90;
    }
    if (vm_protect(mach_task_self_, (uintptr_t)g_near, NEAR_SIZE, 0, VM_PROT_READ | VM_PROT_EXECUTE))
        { LOG("FAIL: protect thunks\n"); return; }

    /* 4. apply */
    int ok = 0;
    for (int i = 0; i < NP; i++) {
        int kr = write_text(A(P[i].addr), buf[i], P[i].len);
        if (kr) LOG("  [%s] write failed kr=%d\n", P[i].name, kr); else ok++;
    }
    LOG("patched %d/%d sites\n", ok, NP);

    /* 5. diagnostics only: count RenderToTexture / Render3d (map text) calls */
    g_orig_r2tex = *(uintptr_t *)(vtE + 16 + 8 * 9);
    g_orig_r3d   = *(uintptr_t *)(vtE + 16 + 8 * 10);
    if (*(uintptr_t *)(vtB + 16 + 8 * 9) == g_orig_r2tex && *(uintptr_t *)(vtB + 16 + 8 * 10) == g_orig_r3d) {
        vtable_set(vtE, 9, cnt_r2tex, 0); vtable_set(vtB, 9, cnt_r2tex, 0);
        vtable_set(vtE, 10, cnt_r3d, 0);  vtable_set(vtB, 10, cnt_r3d, 0);
    } else LOG("note: vtables differ, call counters disabled\n");

    LOG("Chinese input: %s\n", setup_input() ? "on" : "off");

    unsigned long th[2];
    pthread_create(th, 0, reporter, 0);
}
