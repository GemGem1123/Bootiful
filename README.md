# Bootiful

A hobbyist 64-bit operating system built from scratch in C

## Features (Planned & Implemented)
- [x] 64-bit Limine bootloader integration & linear framebuffer setup
- [x] Custom pixel graphics & bitmap font rendering
- [ ] GDT, IDT, and PS/2 keyboard input
- [ ] Physical & virtual memory manager (paging)
- [ ] Preemptive multitasking & mini scripting shell

## Building & Running
Requires `gcc`, `make`, `curl`, `xorriso`, and `qemu-system-x86_64`.
The first build needs an internet connection to download Limine.

```bash
make
make run
```