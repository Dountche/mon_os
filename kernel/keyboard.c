#include "keyboard.h"
#include "shell.h"
#include "ports.h"
#include <stdint.h>

static const char keymap[128] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0,'a','s','d','f','g','h','j','k','l',';','\'','`',
    0,'\\','z','x','c','v','b','n','m',',','.','/',
    0,'*',0,' '
};

void keyboard_handler_c() {
    uint8_t sc = inb(0x60);

    if (sc == 0x48) { shell_history_up(); return; }
    if (sc == 0x50) { shell_history_down(); return; }

    if (sc & 0x80)
        return;

    char c = keymap[sc];
    if (!c) return;

    if (c == '\b') {
        shell_handle_backspace();
    } else if (c == '\n') {
        shell_handle_enter();
    } else {
        shell_handle_char(c);
    }
}

void keyboard_init() {}
