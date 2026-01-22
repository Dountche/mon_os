CC=gcc
LD=ld
CFLAGS=-m32 -ffreestanding -fno-pie -fno-pic -O2 -Wall -Wextra
LDFLAGS=-m elf_i386 -T linker.ld

kernel.bin:
	nasm -f elf32 boot/multiboot.asm -o multiboot.o
	nasm -f elf32 boot/boot.asm -o boot.o
	nasm -f elf32 kernel/isr.asm -o isr.o
	nasm -f elf32 kernel/idt_load.asm -o idt_load.o
	$(CC) $(CFLAGS) -c kernel/*.c
	$(LD) $(LDFLAGS) *.o -o kernel.bin

clean:
	rm -f *.o *.bin

run:
	qemu-system-i386 -kernel kernel.bin
