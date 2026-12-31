# My OS (name TBD)

A small operating system written from scratch, by me.

**Version 1 is done when:** it boots in QEMU into my own shell, takes keyboard input, and runs `help`, `clear`, `echo`, `uptime`, `meminfo` and `reboot`.

**Not in version 1:** GUI, networking, USB, sound, multiple cores, running on real hardware.

## How we work

- I write all the code. Claude explains concepts, gives hints, reviews what I wrote and helps me debug.
- When I'm stuck, help comes in this order: a question, a hint, pseudocode. Real code only if I ask for it.
- A milestone is finished when its check passes **and** I can explain why it works.
- One git commit per working step.

## Technical choices

| Choice | Pick | Why |
|---|---|---|
| CPU | 32-bit x86 (i386) | Most tutorials cover it, and setup is simpler than 64-bit |
| Language | C, plus a little NASM assembly | C for nearly everything, assembly where C can't reach |
| Booting | Multiboot | QEMU can load the kernel directly, so I start on the kernel, not a bootloader |
| Building | Ubuntu in WSL, with `make` | Standard Linux tools produce the right file format |
| Testing | QEMU | A crash only closes a window; my PC is never at risk |

## Releases

Publish early, then expand. Every release has to boot, and gets a git tag and a screenshot or GIF in the README.

| Release | Contains | Where it goes |
|---|---|---|
| **v0.1, prototype** | Milestones 0 to 2: boots and prints a coloured welcome screen | Public GitHub repo |
| **v0.5, interactive** | Milestones 3 and 4: keyboard and working shell | Website, as a demo that boots in the browser (planned with the v86 emulator) |
| **v1.0** | Milestone 5: memory management | Website, as the featured project |
| **Later** | Multitasking, graphics, a game | One release per feature |

## Milestones

### 0. Tools
- [x] Install the compiler, assembler, emulator and debugger in Ubuntu
- [ ] Run `git init` in this folder

**Check:** `gcc`, `nasm`, `make`, `gdb` and `qemu-system-i386` all print a version.

### 1. It boots
- [ ] `boot.asm`: Multiboot header, set up a stack, call `kernel_main`
- [ ] `linker.ld`: place the kernel at 1 MiB
- [ ] `kernel.c`: write one letter to the screen
- [ ] `Makefile`: `make` builds, `make run` starts QEMU

**Learn:** what happens before `main`, what a linker does, why there is no `printf`.
**Check:** my letter shows up in the QEMU window.

### 2. Printing
- [ ] Print strings with newlines, colours and scrolling
- [ ] Write my own small `kprintf` (`%s`, `%d`, `%x`)
- [ ] Also print to the serial port, for debug logs

**Learn:** memory-mapped hardware, `volatile`, port I/O.
**Check:** printing 30 numbered lines scrolls correctly.

### 3. Interrupts
- [ ] Set up my own GDT
- [ ] Set up the IDT and handlers for CPU exceptions
- [ ] Remap the PIC and handle the timer

**Learn:** how the CPU stops what it's doing to run my code.
**Check:** a deliberate divide by zero prints my error message instead of rebooting, and a tick counter goes up.

This is the hardest milestone. Expect silent reboots, and use GDB and QEMU's interrupt log.

### 4. Keyboard and shell
- [ ] Read scancodes and turn them into characters, including Shift
- [ ] Line input with Backspace
- [ ] Shell with `help`, `clear`, `echo`, `uptime`, `reboot`

**Learn:** drivers, buffers, parsing.
**Check:** I can type a command, fix a typo and run it.

### 5. Memory
- [ ] Read the memory map supplied at boot
- [ ] Hand out and free 4 KiB pages
- [ ] Turn on paging
- [ ] Write `kmalloc` and `kfree`, and add the `meminfo` command

**Learn:** physical and virtual memory, how `malloc` really works.
**Check:** thousands of allocations and frees finish with no memory lost.

**Version 1 is complete here.**

### Later: pick what sounds fun
- Multitasking: two programs taking turns
- A simple filesystem
- User mode and system calls
- Graphics mode, a mouse and windows
- A small game, such as Snake
- A bootable ISO made with GRUB

## References

- OSDev Wiki (wiki.osdev.org): the main reference; start with "Bare Bones"
- Intel Software Developer's Manual, volume 3: the final word on CPU behaviour
- *Operating Systems: Three Easy Pieces*: free book for the theory

## Log

| Date | What I did | What I learned |
|---|---|---|
| | | |
