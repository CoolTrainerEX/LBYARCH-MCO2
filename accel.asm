section .text
global accel
accel:
    ;write your code here
    mov [rsi], 0x1
    xor rax, rax
    ret