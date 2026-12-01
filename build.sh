nasm -f elf64 accel.asm
gcc accel.o main.c
./a.out