myos.elf: boot.o kernel.o linker.ld
	ld -m elf_i386 -T linker.ld boot.o kernel.o -o myos.elf

boot.o: boot.asm
	nasm -f elf32 boot.asm -o boot.o

kernel.o: kernel.c
	gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -Wall -Wextra -c kernel.c -o kernel.o

run: myos.elf
	qemu-system-i386 -kernel myos.elf
