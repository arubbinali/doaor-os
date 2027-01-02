# Doaor OS

A 32-bit x86 operating system I'm writing from scratch in C and assembly. It's a work in progress.

**[Start it in your browser](https://doaor.com/os)**: the real kernel, running on an emulated PC in the page.

![Doaor OS welcome screen](image.png)
##### First build, 31 December 2026

## What works
- Boots in QEMU using Multiboot
- Prints coloured text by writing directly to screen memory
- Reads the keyboard, and moves the cursor with Enter, Tab and Backspace

## Run it
On Ubuntu:

```
sudo apt install build-essential gcc-multilib nasm qemu-system-x86

make run
```
