CFLAGS = -ffreestanding -fno-pic -fno-stack-protector -mno-red-zone -mcmodel=kernel -mgeneral-regs-only -Wall -Wextra
LIMINE_URL = https://github.com/Limine-Bootloader/Limine/releases/latest/download/limine-binary.tar.gz

.PHONY: all run clean

all: image.iso

# Compile
draw.o: src/draw.c src/draw.h src/font.h src/limine.h
	gcc $(CFLAGS) -c src/draw.c -o draw.o

main.o: src/main.c src/limine.h src/draw.h
	gcc $(CFLAGS) -c src/main.c -o main.o

# Link
kernel: main.o draw.o linker.lds
	ld -nostdlib -static -z max-page-size=0x1000 -T linker.lds main.o draw.o -o kernel

# Download and build Limine (only happens once)
limine-binary/limine:
	curl -fL $(LIMINE_URL) | tar -xzf -
	$(MAKE) -C limine-binary

# Pack everything into a bootable ISO
image.iso: kernel limine.conf limine-binary/limine
	rm -rf iso_root
	mkdir -p iso_root/boot/limine iso_root/EFI/BOOT
	cp kernel iso_root/boot/
	cp limine.conf limine-binary/limine-bios.sys limine-binary/limine-bios-cd.bin limine-binary/limine-uefi-cd.bin iso_root/boot/limine/
	cp limine-binary/BOOTX64.EFI iso_root/EFI/BOOT/
	xorriso -as mkisofs -R -J -b boot/limine/limine-bios-cd.bin -no-emul-boot -boot-load-size 4 -boot-info-table --efi-boot boot/limine/limine-uefi-cd.bin -efi-boot-part --efi-boot-image --protective-msdos-label iso_root -o image.iso
	./limine-binary/limine bios-install image.iso

run: image.iso
	qemu-system-x86_64 -cdrom image.iso

clean:
	rm -rf main.o draw.o kernel iso_root image.iso