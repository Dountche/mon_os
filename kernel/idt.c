#include "idt.h"
#include "ports.h"
#include <stdint.h>

struct idt_entry {
    uint16_t base_low;
    uint16_t selector;
    uint8_t  zero;
    uint8_t  flags;
    uint16_t base_high;
} __attribute__((packed));

struct idt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

extern void keyboard_handler();

static struct idt_entry idt[256];
static struct idt_ptr idtp;

void pic_remap(void) {
    outb(0x20, 0x11);
    outb(0xA0, 0x11);
    outb(0x21, 0x20);
    outb(0xA1, 0x28);
    outb(0x21, 0x04);
    outb(0xA1, 0x02);
    outb(0x21, 0x01);
    outb(0xA1, 0x01);
    outb(0x21, 0xFD);  // mask all IRQs except keyboard (IRQ1)
    outb(0xA1, 0xFF);  // mask all slave IRQs
}

void idt_set_gate(int n, uint32_t handler) {
    idt[n].base_low  = handler & 0xFFFF;
    idt[n].selector  = 0x08;   // code segment
    idt[n].zero      = 0;
    idt[n].flags     = 0x8E;   // interrupt gate
    idt[n].base_high = (handler >> 16) & 0xFFFF;
}

extern void idt_load(uint32_t);

void idt_init(void) {
    pic_remap();

    idtp.limit = sizeof(idt) - 1;
    idtp.base  = (uint32_t)&idt;

    idt_set_gate(0x21, (uint32_t)keyboard_handler);

    idt_load((uint32_t)&idtp);
}
