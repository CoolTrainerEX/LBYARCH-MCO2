nasm -f win64 .\accel.asm
gcc -Wall .\accel.obj .\main.c
.\a.exe