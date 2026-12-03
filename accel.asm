section .data
km2m dd 1000.0
h2s dd 3600.0

section .text
global accel
accel:
    ;write your code here
    movss xmm3, [rel km2m]
    movss xmm4, [rel h2s] 

l:
    movss xmm0, [rcx]
    movss xmm1, [rcx + 4]
    movss xmm2, [rcx + 8]

    subss xmm1, xmm0
    mulss xmm1, xmm3
    divss xmm1, xmm4
    divss xmm1, xmm2

    cvtss2si eax, xmm1
    mov [rdx], eax

    add rcx, 12
    add rdx, 4
    dec r8
    jnz l

    xor rax, rax
    ret
