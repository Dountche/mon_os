#include "vga.h"
#include "idt.h"
#include "shell.h"

void kernel_main(void) {
    vga_clear();
    idt_init();
    __asm__ volatile ("sti");

    vga_write("Duntch OS Kernel\n");
    vga_write("Hello, World!\n");
    vga_write("Welcome to my OS kernel.\n");

    shell_init();

    while (1) {
        __asm__("hlt");
    }
}
