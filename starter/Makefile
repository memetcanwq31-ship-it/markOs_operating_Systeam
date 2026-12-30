AS = nasm
CC = gcc
LD = ld
OBJCOPY = objcopy
QEMU = qemu-system-i386

CFLAGS = -m32 -ffreestanding -fno-pie -fno-stack-protector -O2 -Wall -Wextra -I. -Winvalid-pch
LDFLAGS = -m elf_i386 -T linker.ld -nostdlib

all: os.img

boot.bin: boot.asm
	$(AS) -f bin -o $@ $<

entry.o: entry.asm
	$(AS) -f elf32 -o $@ $<

interrupts.o: interrupts.asm
	$(AS) -f elf32 -o $@ $<

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c -o $@ $<

kernel/memory.o: kernel/memory.c kernel/memory.h
	$(CC) $(CFLAGS) -I. -I./kernel -c -o $@ $<

kernel.elf: entry.o interrupts.o kernel.o kernel/memory.o
	$(LD) $(LDFLAGS) -o $@ $^

kernel.bin: kernel.elf
	$(OBJCOPY) -O binary $< $@

os.img: boot.bin kernel.bin
	@cat boot.bin > os.img
	@dd if=kernel.bin of=os.img bs=512 seek=1 conv=notrunc status=none

run: os.img
	$(QEMU) -drive format=raw,file=os.img

test: os.img
	python3 ../tools/validate_markos_image.py os.img

clean:
	rm -f *.bin *.o *.elf os.img kernel/*.o
