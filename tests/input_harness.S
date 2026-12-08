        .intel_syntax noprefix
        .text
/* void t_textinput(void *handler, const char *text, void *keyboard, int arg) : emulate the game's frame */
        .globl t_textinput
t_textinput:
        push rbp
        mov rbp, rsp
        push r15
        push rbx
        sub rsp, 0x80
        mov qword ptr [rbp - 0x70], rdi
        mov r15, rdx
        mov dword ptr [rbp - 0x54], ecx
        /* copy up to 12 bytes of text to [rbp-0x5c] (text field ends where [rbp-0x54] starts in this fake) */
        xor eax, eax
1:      mov cl, byte ptr [rsi + rax]
        mov byte ptr [rbp - 0x5c + rax], cl
        test cl, cl
        je 2f
        inc eax
        cmp eax, 7
        jb 1b
        mov byte ptr [rbp - 0x5c + rax], 0
2:      lea r11, [rip + 3f]
        mov qword ptr [rip + g_ret_textinput], r11
        jmp stub_textinput
3:      add rsp, 0x80
        pop rbx
        pop r15
        pop rbp
        ret

/* void *t_setmode(void *display, void *mode) : frame like Cocoa_SetDisplayMode, returns r13 */
        .globl t_setmode
t_setmode:
        push rbp
        mov rbp, rsp
        push r13
        sub rsp, 0x38
        mov dword ptr [rbp - 0x2c], 0x55
        mov rdx, rsi
        mov rsi, rdi
        lea r11, [rip + 4f]
        mov qword ptr [rip + g_ret_setmode], r11
        jmp stub_setmode
4:      cmp dword ptr [rbp - 0x2c], 0
        jne 5f
        mov rax, r13
        jmp 6f
5:      xor eax, eax
6:      add rsp, 0x38
        pop r13
        pop rbp
        ret
