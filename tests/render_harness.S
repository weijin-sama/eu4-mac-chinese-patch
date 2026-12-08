        .intel_syntax noprefix
        .text
/* long t_fvba(char *p, int *idx_io, void *font) -> r13 ; rax=p, r12d=idx, r15=font, word at [rbp-0x1000] */
        .globl t_fvba
t_fvba:
        push rbp
        mov rbp, rsp
        push rbx
        push r12
        push r13
        push r14
        push r15
        sub rsp, 0x1018
        mov r14, rsi
        mov r12d, dword ptr [rsi]
        mov r15, rdx
        lea rcx, [rbp - 0x1000]
        mov qword ptr [rip + word_addr], rcx
        mov rax, rdi
        lea r11, [rip + 1f]
        mov qword ptr [rip + g_ret_fvb_a], r11
        jmp stub_fvb_a
1:      mov dword ptr [r14], r12d
        mov rax, r13
        add rsp, 0x1018
        pop r15
        pop r14
        pop r13
        pop r12
        pop rbx
        pop rbp
        ret
/* long t_curve(char *p, int *idx_io, void *charset) -> r15 ; rax=p, r14d=idx, r12=charset */
        .globl t_curve
t_curve:
        push rbx
        push r12
        push r14
        push r15
        push rsi
        mov r14d, dword ptr [rsi]
        mov r12, rdx
        mov rax, rdi
        lea r11, [rip + 1f]
        mov qword ptr [rip + g_ret_curve], r11
        jmp stub_curve
1:      pop rsi
        mov dword ptr [rsi], r14d
        mov rax, r15
        pop r15
        pop r14
        pop r12
        pop rbx
        ret
/* float t_curvet(void *cstr, int bi) : r13=cstr, [rbp-0xb0]=bi -> xmm6 */
        .globl t_curvet
t_curvet:
        push rbp
        mov rbp, rsp
        push r13
        sub rsp, 0xb8
        mov r13, rdi
        mov dword ptr [rbp - 0xb0], esi
        lea r11, [rip + 1f]
        mov qword ptr [rip + g_ret_curve_t], r11
        jmp stub_curve_t
1:      movaps xmm0, xmm6
        add rsp, 0xb8
        pop r13
        pop rbp
        ret
        .data
        .globl word_addr
word_addr: .quad 0
