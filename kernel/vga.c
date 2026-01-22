#include "vga.h"

static uint16_t* const buffer = (uint16_t*) VGA_MEMORY;
static uint8_t cursor_x = 0;
static uint8_t cursor_y = 0;
static uint8_t color = 0x07;

static inline uint16_t vga_entry(char c) {
    return (uint16_t)c | (uint16_t)color << 8;
}

void vga_move_cursor() {
    uint16_t pos = cursor_y * VGA_WIDTH + cursor_x;
    __asm__ volatile("outb %%al, %%dx" : : "a"(0x0F), "d"(0x3D4));
    __asm__ volatile("outb %%al, %%dx" : : "a"(pos & 0xFF), "d"(0x3D5));
    __asm__ volatile("outb %%al, %%dx" : : "a"(0x0E), "d"(0x3D4));
    __asm__ volatile("outb %%al, %%dx" : : "a"(pos >> 8), "d"(0x3D5));
}

void vga_scroll() {
    if (cursor_y < VGA_HEIGHT)
        return;

    for (int y = 1; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            buffer[(y - 1) * VGA_WIDTH + x] =
                buffer[y * VGA_WIDTH + x];
        }
    }

    vga_clear_line(VGA_HEIGHT - 1);
    cursor_y = VGA_HEIGHT - 1;
}

void vga_clear_line(uint8_t y) {
    for (int x = 0; x < VGA_WIDTH; x++) {
        buffer[y * VGA_WIDTH + x] = vga_entry(' ');
    }
}

void vga_set_cursor(uint8_t x, uint8_t y) {
    cursor_x = x;
    cursor_y = y;
    vga_move_cursor();
}

uint8_t vga_get_cursor_y(void) {
    return cursor_y;
}

void vga_put_char(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            buffer[cursor_y * VGA_WIDTH + cursor_x] = vga_entry(' ');
        }
    } else {
        buffer[cursor_y * VGA_WIDTH + cursor_x] = vga_entry(c);
        cursor_x++;
    }

    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }

    vga_scroll();
    vga_move_cursor();
}

void vga_write(const char* str) {
    for (int i = 0; str[i]; i++) {
        vga_put_char(str[i]);
    }
}

void vga_newline(void) {
    vga_put_char('\n');
}

void vga_backspace(void) {
    vga_put_char('\b');
}

void vga_clear() {
    for (int y = 0; y < VGA_HEIGHT; y++)
        vga_clear_line(y);

    cursor_x = 0;
    cursor_y = 0;
    vga_move_cursor();
}

void vga_init() {
    vga_clear();
}
