#ifndef VGA_H
#define VGA_H

#include <stdint.h>

#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

void vga_init(void);
void vga_clear(void);
void vga_put_char(char c);
void vga_write(const char* str);
void vga_newline(void);
void vga_backspace(void);
void vga_scroll(void);
void vga_move_cursor(void);
void vga_clear_line(uint8_t y);
void vga_set_cursor(uint8_t x, uint8_t y);
uint8_t vga_get_cursor_y(void);

#endif
