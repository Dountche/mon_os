#include "shell.h"
#include "vga.h"
#include "string.h"

static char cmd_buffer[MAX_CMD_LEN];
static int cmd_len = 0;

static char history[MAX_HISTORY][MAX_CMD_LEN];
static int history_count = 0;
static int history_index = 0;

static void shell_prompt() {
    vga_write("> ");
}

static void shell_execute() {
    if (cmd_len == 0)
        return;

    int idx = history_count % MAX_HISTORY;
    strcpy(history[idx], cmd_buffer);
    history_count++;
    history_index = history_count;

    if (!strcmp(cmd_buffer, "help")) {
        vga_write("help : show this command list\n");
        vga_write("clear : clear the shell\n");
        vga_write("echo <text> : print the text\n");
    } else if (!strcmp(cmd_buffer, "clear")) {
        vga_clear();
    } else if (strncmp(cmd_buffer, "echo ", 5) == 0) {
        vga_write(cmd_buffer + 5);
        vga_newline();
    } else {
        vga_write("Unknown command\n");
    }
}

void shell_handle_enter() {
    vga_put_char('\n');
    cmd_buffer[cmd_len] = 0;
    shell_execute();
    cmd_len = 0;
    shell_prompt();
}

void shell_handle_backspace() {
    if (cmd_len > 0) {
        cmd_len--;
        vga_backspace();
    }
}

void shell_handle_char(char c) {
    if (cmd_len >= MAX_CMD_LEN - 1)
        return;

    cmd_buffer[cmd_len++] = c;
    vga_put_char(c);
}

void shell_history_up() {
    if (history_count == 0)
        return;

    if (history_index > 0)
        history_index--;

    strcpy(cmd_buffer, history[history_index % MAX_HISTORY]);
    cmd_len = strlen(cmd_buffer);

    vga_set_cursor(0, vga_get_cursor_y());
    vga_clear_line(vga_get_cursor_y());
    shell_prompt();
    vga_write(cmd_buffer);
}

void shell_history_down() {
    if (history_index < history_count) {
        history_index++;
        if (history_index == history_count) {
            cmd_len = 0;
            vga_set_cursor(0, vga_get_cursor_y());
            vga_clear_line(vga_get_cursor_y());
            shell_prompt();
            return;
        }
        strcpy(cmd_buffer, history[history_index % MAX_HISTORY]);
        cmd_len = strlen(cmd_buffer);
        vga_set_cursor(0, vga_get_cursor_y());
        vga_clear_line(vga_get_cursor_y());
        shell_prompt();
        vga_write(cmd_buffer);
    }
}

void shell_init() {
    shell_prompt();
}
