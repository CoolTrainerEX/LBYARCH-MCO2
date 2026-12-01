nasm -f elf64 accel.asm
gcc -Wall accel.o main.c
./a.out