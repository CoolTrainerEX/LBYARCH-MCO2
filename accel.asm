section .text
global accel
accel:
    ;write your code here
l:
    movss xmm0, [rcx]
    movss xmm1, [rcx + 4]
    movss xmm2, [rcx + 8]

    subss xmm1, xmm0
    divss xmm1, xmm2

    cvtss2si eax, xmm1
    mov [rdx], eax

    add rcx, 12
    add rdx, 4
    dec r8
    jnz l

    xor rax, rax
    ret