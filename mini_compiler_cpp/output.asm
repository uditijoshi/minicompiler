section .data
str_fmt_0: db "Hello World!!! %d", 0
var_a: dq 0
section .text
extern printf
extern ExitProcess
global main

main:
    push rbp
    mov rbp, rsp
    sub rsp, 32
mov rax, 10
mov rbx, 2
xor rdx, rdx
idiv rbx
    mov [rel var_a], rax
    lea rcx, [rel str_fmt_0]
    mov rax, [rel var_a]
    mov rdx, rax
    xor eax, eax
    call printf
    xor ecx, ecx
    call ExitProcess

