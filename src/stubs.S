/*
 * eu4cn v1.4 - assembly stubs (EU4 1.37.5.0 macOS x86_64)
 *
 * Text encoding used by the 52 Chinese mod (same as EU4dll on Windows):
 *   ESC lo hi    ESC in 0x10..0x13
 *   cp = hi<<8 | lo, then  0x11: -0x0E   0x12: +0x900   0x13: +0x8F2
 *   cp <= 0x98F is replaced by U+2026 (those slots overlap real CBitmapFont members)
 * Glyph table: CBitmapFont + 0xE8 + 8*cp  (font objects are enlarged so cp<=0xFFFF fits)
 *
 * Every stub is entered by a jmp from the game and leaves with jmp [return slot].
 * Only the registers the original instructions wrote are changed.
 */
        .intel_syntax noprefix
        .text

/* ---------------- RenderToScreen, pass 1 (layout, word buffer) ----------------
   site 0x101470cb2: mov rcx,r14 ; mov r14,[r14+8*rdx+0xe8]
   dl=byte, rdi=string, r11=index(64), rsi=pWord, r12d=word index after this byte, r13d=loop index */
        .globl _stub_rts1
_stub_rts1:
        mov     rcx, r14
        cmp     dl, 0x10
        jb      9f
        cmp     dl, 0x13
        ja      9f
        movzx   eax, word ptr [rdi + r11 + 1]
        mov     word ptr [rsi + r12], ax        /* keep raw payload in the word buffer */
        add     r12d, 2
        add     r13d, 2
        cmp     dl, 0x11
        jne     1f
        sub     eax, 0x0E
        jmp     4f
1:      cmp     dl, 0x12
        jne     2f
        add     eax, 0x900
        jmp     4f
2:      cmp     dl, 0x13
        jne     4f
        add     eax, 0x8F2
4:      movzx   eax, ax
        cmp     eax, 0x98F
        ja      5f
        mov     eax, 0x2026
5:      mov     edx, eax
        mov     byte ptr [rip + _g_rts_cjk], 1
        mov     r14, qword ptr [r14 + 8*rdx + 0xe8]
        jmp     qword ptr [rip + _g_ret_rts1]
9:      mov     byte ptr [rip + _g_rts_cjk], 0
        mov     r14, qword ptr [r14 + 8*rdx + 0xe8]
        jmp     qword ptr [rip + _g_ret_rts1]

/* site 0x101470d66: cmp word [r14+6],0 ; je 0x101470ffd   (space -> end of word)
   A CJK character also ends the word, so lines can break between characters. */
        .globl _stub_rts1b
_stub_rts1b:
        cmp     word ptr [r14 + 6], 0
        je      1f
        cmp     byte ptr [rip + _g_rts_cjk], 0
        jne     1f
        jmp     qword ptr [rip + _g_ret_rts1b]
1:      jmp     qword ptr [rip + _g_ret_rts1b_ws]

/* ---------------- RenderToScreen, pass 2 (draw from pText) ----------------
   site 0x101471e44: mov rbx,[r14+8*rax+0xe8] ; al=byte, r12=index, r15d=loop index */
        .globl _stub_rts2
_stub_rts2:
        cmp     al, 0x10
        jb      9f
        cmp     al, 0x13
        ja      9f
        cmp     al, 0x11
        je      1f
        cmp     al, 0x12
        je      2f
        cmp     al, 0x13
        je      3f
        mov     rax, qword ptr [rip + _g_pText]
        movzx   eax, word ptr [rax + r12 + 1]
        jmp     4f
1:      mov     rax, qword ptr [rip + _g_pText]
        movzx   eax, word ptr [rax + r12 + 1]
        sub     eax, 0x0E
        jmp     4f
2:      mov     rax, qword ptr [rip + _g_pText]
        movzx   eax, word ptr [rax + r12 + 1]
        add     eax, 0x900
        jmp     4f
3:      mov     rax, qword ptr [rip + _g_pText]
        movzx   eax, word ptr [rax + r12 + 1]
        add     eax, 0x8F2
4:      movzx   eax, ax
        cmp     eax, 0x98F
        ja      5f
        mov     eax, 0x2026
5:      add     r15d, 2
        inc     qword ptr [rip + _g_cnt_cjk_render]
9:      mov     rbx, qword ptr [r14 + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_rts2]

/* ---------------- GetWidthOfString ----------------
   site 0x101472f7e: mov rbx,[rdi+8*rsi+0xe8] ; sil=byte, r14=string, r12=index, r15d=loop index */
        .globl _stub_width
_stub_width:
        cmp     sil, 0x10
        jb      9f
        cmp     sil, 0x13
        ja      9f
        cmp     sil, 0x11
        je      1f
        cmp     sil, 0x12
        je      2f
        cmp     sil, 0x13
        je      3f
        movzx   esi, word ptr [r14 + r12 + 1]
        jmp     4f
1:      movzx   esi, word ptr [r14 + r12 + 1]
        sub     esi, 0x0E
        jmp     4f
2:      movzx   esi, word ptr [r14 + r12 + 1]
        add     esi, 0x900
        jmp     4f
3:      movzx   esi, word ptr [r14 + r12 + 1]
        add     esi, 0x8F2
4:      movzx   esi, si
        cmp     esi, 0x98F
        ja      5f
        mov     esi, 0x2026
5:      add     r15d, 2
        inc     qword ptr [rip + _g_cnt_cjk_width]
9:      mov     rbx, qword ptr [rdi + 8*rsi + 0xe8]
        jmp     qword ptr [rip + _g_ret_width]

/* ---------------- functions that read the char through CString::operator[] ----------------
   rax = pointer to the current char on entry.  DECODE_PTR leaves the code point in eax. */
.macro DECODE_PTR advance, counter
        cmp     byte ptr [rax], 0x10
        jb      9f
        cmp     byte ptr [rax], 0x13
        ja      9f
        cmp     byte ptr [rax], 0x11
        je      1f
        cmp     byte ptr [rax], 0x12
        je      2f
        cmp     byte ptr [rax], 0x13
        je      3f
        movzx   eax, word ptr [rax + 1]
        jmp     4f
1:      movzx   eax, word ptr [rax + 1]
        sub     eax, 0x0E
        jmp     4f
2:      movzx   eax, word ptr [rax + 1]
        add     eax, 0x900
        jmp     4f
3:      movzx   eax, word ptr [rax + 1]
        add     eax, 0x8F2
4:      movzx   eax, ax
        cmp     eax, 0x98F
        ja      5f
        mov     eax, 0x2026
5:      add     \advance, 2
        .ifnb \counter
        inc     qword ptr [rip + \counter]
        .endif
        jmp     8f
9:      movzx   eax, byte ptr [rax]
8:
.endm

/* GetHeightOfString  site 0x101472bf4: movzx eax,[rax] ; mov rax,[rbx+8*rax+0xe8] ; index r13d */
        .globl _stub_height
_stub_height:
        DECODE_PTR r13d
        mov     rax, qword ptr [rbx + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_height]

/* GetRequiredSize  site 0x101475957: movzx eax,[rax] ; mov rbx,[r12+8*rax+0xe8] ; index [rbp-0xb4] */
        .globl _stub_reqsize
_stub_reqsize:
        DECODE_PTR "dword ptr [rbp - 0xb4]"
        mov     rbx, qword ptr [r12 + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_reqsize]

/* GetActualRealRequiredSizeActually  site 0x101476267: movzx eax,[rax] ; mov rbx,[r13+8*rax+0xe8] ; index [rbp-0xb4] */
        .globl _stub_realreq
_stub_realreq:
        DECODE_PTR "dword ptr [rbp - 0xb4]"
        mov     rbx, qword ptr [r13 + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_realreq]

/* GetActualRequiredSize  site 0x101475179: movzx eax,[rax] ; mov rcx,[rbp-0x1128] ; mov r12,[rcx+8*rax+0xe8] ; index r13d */
        .globl _stub_actreq
_stub_actreq:
        DECODE_PTR r13d
        mov     rcx, qword ptr [rbp - 0x1128]
        mov     r12, qword ptr [rcx + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_actreq]


/* ---------------- RenderToTexture (tooltips, many buttons) ----------------
   pass 1 site 0x10146da2b: movzx eax,[rax] ; mov rbx,[r15+8*rax+0xe8]
   rax = char ptr, r12d = loop index, word being built = CString at [rbp-0x2740].
   The loop already appended the ESC byte to the word; append the 2 payload bytes too.
   Only rax and callee-saved registers are live here (a call precedes the site). */
        .globl _stub_r2t_a
_stub_r2t_a:
        cmp     byte ptr [rax], 0x10
        jb      7f
        cmp     byte ptr [rax], 0x13
        ja      7f
        push    rax
        sub     rsp, 8
        lea     rdi, [rbp - 0x2740]
        movzx   esi, byte ptr [rax + 1]
        movzx   edx, byte ptr [rax + 2]
        call    _eu4cn_r2t_append2
        add     rsp, 8
        pop     rax
        mov     byte ptr [rip + _g_r2t_cjk], 1
        DECODE_PTR r12d
        mov     rbx, qword ptr [r15 + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_r2t_a]
7:      mov     byte ptr [rip + _g_r2t_cjk], 0
        movzx   eax, byte ptr [rax]
        mov     rbx, qword ptr [r15 + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_r2t_a]

/* pass 1 site 0x10146dc80: cmp word [rbx+6],0 ; je 0x10146dc8f   (CJK char ends the word too) */
        .globl _stub_r2t_we
_stub_r2t_we:
        cmp     word ptr [rbx + 6], 0
        je      1f
        cmp     byte ptr [rip + _g_r2t_cjk], 0
        jne     1f
        jmp     qword ptr [rip + _g_ret_r2t_we]
1:      jmp     qword ptr [rip + _g_ret_r2t_we_ws]

/* pass 2 site 0x10146f8f3: movzx eax,[rax] ; mov r10,[r14+8*rax+0xe8] ; index r12d */
        .globl _stub_r2t_b
_stub_r2t_b:
        DECODE_PTR r12d, _g_cnt_cjk_r2t
        mov     r10, qword ptr [r14 + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_r2t_b]


/* ================= map names (may run on worker threads: registers/stack only) ================= */

/* CGenerateNamesWork::AddNameArea glyph count  site 0x100e0d88e: movzx eax,[rax] ; mov rax,[r14+8*rax+0xe8] ; index ebx */
        .globl _stub_map_count
_stub_map_count:
        DECODE_PTR ebx
        mov     rax, qword ptr [r14 + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_map_count]

/* CCountryNameCollection::AddNudgedNames glyph count  site 0x100e0f438 ; index r13d */
        .globl _stub_nudge_count
_stub_nudge_count:
        DECODE_PTR r13d
        mov     rax, qword ptr [r14 + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_nudge_count]

/* CBitmapFont::FillVertexBuffer pass 1  site 0x1014745ae: movzx eax,[rax] ; mov r13,[r15+8*rax+0xe8]
   index r12d ; word CString [rbp-0x1000] (ESC already appended; append the payload) */
        .globl _stub_fvb_a
_stub_fvb_a:
        cmp     byte ptr [rax], 0x10
        jb      7f
        cmp     byte ptr [rax], 0x13
        ja      7f
        push    rax
        sub     rsp, 8
        lea     rdi, [rbp - 0x1000]
        movzx   esi, byte ptr [rax + 1]
        movzx   edx, byte ptr [rax + 2]
        call    _eu4cn_r2t_append2
        add     rsp, 8
        pop     rax
        DECODE_PTR r12d, _g_cnt_cjk_map
        mov     r13, qword ptr [r15 + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_fvb_a]
7:      movzx   eax, byte ptr [rax]
        mov     r13, qword ptr [r15 + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_fvb_a]

/* FillVertexBuffer pass 2  site 0x101474a2d: movzx eax,[rax] ; mov rax,[r15+8*rax+0xe8] ; index ebx */
        .globl _stub_fvb_b
_stub_fvb_b:
        DECODE_PTR ebx
        mov     rax, qword ptr [r15 + 8*rax + 0xe8]
        jmp     qword ptr [rip + _g_ret_fvb_b]

/* CurveText  site 0x100e0e875: movzx eax,[rax] ; mov r15,[r12+8*rax]  (r12 = font+0xe8) ; index r14d */
        .globl _stub_curve
_stub_curve:
        DECODE_PTR r14d
        mov     r15, qword ptr [r12 + 8*rax]
        jmp     qword ptr [rip + _g_ret_curve]

/* CurveText  site 0x100e0e95f: xmm6 = index / (len-1)  ->  computed per character, not per byte
   Only callee-saved registers are live here (GetSize was just called). r13 = the CString. */
        .globl _stub_curve_t
_stub_curve_t:
        mov     rdi, r13
        mov     esi, dword ptr [rbp - 0xb0]
        call    _eu4cn_curve_t
        movaps  xmm6, xmm0
        jmp     qword ptr [rip + _g_ret_curve_t]

/* AddNameArea letter spacing  site 0x100e0d4bd .. 0x100e0d566 replaced:
   build "A<sp>B<sp>C" keeping each CJK character (3 bytes) together. r12 = spacer CString */
        .globl _stub_spaced
_stub_spaced:
        mov     dword ptr [rbp - 0x70], r14d
        lea     rdi, [rbp - 0x128]
        lea     rsi, [rbp - 0x90]
        mov     rdx, r12
        call    _eu4cn_build_spaced
        lea     rbx, [rbp - 0x128]
        jmp     qword ptr [rip + _g_ret_spaced]


/* ================= text input ================= */
/* CSdlEvents::HandlePdxEvents, SDL_TEXTINPUT case  site 0x101407de1:
   mov bl,[rbp-0x5c] ; test bl,bl ; jns ...   -> the whole UTF-8 text is handled in C, then poll the next event */
        .globl _stub_textinput
_stub_textinput:
        mov     rdi, qword ptr [rbp - 0x70]
        lea     rsi, [rbp - 0x5c]
        mov     rdx, r15
        mov     ecx, dword ptr [rbp - 0x54]
        call    _eu4cn_text_input
        jmp     qword ptr [rip + _g_ret_textinput]

/* ================= fullscreen without display capture ================= */
/* Cocoa_SetDisplayMode  site 0x10138fa45: mov r13,[rdx+0x10] ; mov dword ptr [rbp-0x2c],0
   SDL 2.0.14 captures the display for every exclusive-fullscreen mode, even one the size of the desktop.
   A captured display puts a shield window above everything, including the input method's candidate list.
   A mode with the desktop's size is therefore set as the desktop mode itself (no capture, no mode switch).
   rsi = SDL_VideoDisplay (desktop_mode at +0x18: w +0x1c, h +0x20, driverdata +0x28), rdx = SDL_DisplayMode */
        .globl _stub_setmode
_stub_setmode:
        mov     eax, dword ptr [rdx + 4]
        cmp     eax, dword ptr [rsi + 0x1c]
        jne     1f
        mov     eax, dword ptr [rdx + 8]
        cmp     eax, dword ptr [rsi + 0x20]
        jne     1f
        cmp     qword ptr [rsi + 0x28], 0
        je      1f
        mov     rax, qword ptr [rdx + 0x10]
        cmp     rax, qword ptr [rsi + 0x28]
        je      1f
        lea     rdx, [rsi + 0x18]
        inc     qword ptr [rip + _g_cnt_desktop_mode]
1:      mov     r13, qword ptr [rdx + 0x10]
        mov     dword ptr [rbp - 0x2c], 0
        jmp     qword ptr [rip + _g_ret_setmode]

/* ---------------- ParseFontFile: accept char ids up to 0xFFFF ----------------
   site 0x10146cde7: cmp r14d,0xff ; ja error */
        .globl _stub_fontid
_stub_fontid:
        cmp     r14d, 0xff
        jbe     1f
        cmp     r14d, 0x98F
        jbe     2f
        cmp     r14d, 0xffff
        ja      3f
        inc     qword ptr [rip + _g_cnt_ext_glyphs]
1:      jmp     qword ptr [rip + _g_ret_fontid_ok]
2:      inc     qword ptr [rip + _g_cnt_skip_glyphs]
        jmp     qword ptr [rip + _g_ret_fontid_skip]
3:      jmp     qword ptr [rip + _g_ret_fontid_err]

/* ---------------- diagnostics: count calls of functions not patched yet ---------------- */
        .globl _cnt_r2tex
_cnt_r2tex:
        inc     qword ptr [rip + _g_cnt_r2tex]
        jmp     qword ptr [rip + _g_orig_r2tex]
        .globl _cnt_r3d
_cnt_r3d:
        inc     qword ptr [rip + _g_cnt_r3d]
        jmp     qword ptr [rip + _g_orig_r3d]

/* ---------------- data (RW, separate from code) ---------------- */
        .data
        .p2align 3
.macro QSLOT name
        .globl \name
\name:  .quad 0
.endm
QSLOT _g_ret_rts1
QSLOT _g_ret_rts1b
QSLOT _g_ret_rts1b_ws
QSLOT _g_ret_rts2
QSLOT _g_ret_width
QSLOT _g_ret_height
QSLOT _g_ret_reqsize
QSLOT _g_ret_realreq
QSLOT _g_ret_actreq
QSLOT _g_ret_fontid_ok
QSLOT _g_ret_fontid_skip
QSLOT _g_ret_fontid_err
QSLOT _g_pText
QSLOT _g_orig_r2tex
QSLOT _g_orig_r3d
QSLOT _g_cnt_cjk_render
QSLOT _g_cnt_cjk_width
QSLOT _g_cnt_ext_glyphs
QSLOT _g_cnt_skip_glyphs
QSLOT _g_cnt_r2tex
QSLOT _g_cnt_r3d
QSLOT _g_ret_r2t_a
QSLOT _g_ret_r2t_we
QSLOT _g_ret_r2t_we_ws
QSLOT _g_ret_r2t_b
QSLOT _g_cnt_cjk_r2t
QSLOT _g_ret_map_count
QSLOT _g_ret_nudge_count
QSLOT _g_ret_fvb_a
QSLOT _g_ret_fvb_b
QSLOT _g_ret_curve
QSLOT _g_ret_curve_t
QSLOT _g_ret_spaced
QSLOT _g_cnt_cjk_map
QSLOT _g_ret_textinput
QSLOT _g_ret_setmode
QSLOT _g_cnt_desktop_mode
        .globl _g_rts_cjk
_g_rts_cjk:     .byte 0
        .globl _g_r2t_cjk
_g_r2t_cjk:     .byte 0
