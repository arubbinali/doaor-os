# Doaor OS

A 32-bit x86 operating system I'm writing from scratch in C and assembly.

![Doaor OS welcome screen](image.png)
##### First build, 31 December 2026

## What works
- Boots in QEMU using Multiboot
- Prints coloured text by writing directly to screen memory

## Run it
On Ubuntu:

```
sudo apt install build-essential gcc-multilib nasm qemu-system-x86

make run
```