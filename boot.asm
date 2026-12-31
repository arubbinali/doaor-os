section .multiboot
align 4
MAGIC equ 0x1BADB002
dd MAGIC
FLAGS equ 0
dd FLAGS
CHECKSUM equ -(MAGIC + FLAGS)
dd CHECKSUM

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:

section .text
global _start
extern kernel_main

_start:
    mov esp, stack_top
    call kernel_main

.hang:
    hlt
    jmp .hang



