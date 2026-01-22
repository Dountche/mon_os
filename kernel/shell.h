#ifndef SHELL_H
#define SHELL_H

#define MAX_CMD_LEN 128
#define MAX_HISTORY 16

void shell_init(void);
void shell_handle_char(char c);
void shell_handle_enter(void);
void shell_handle_backspace(void);
void shell_history_up(void);
void shell_history_down(void);

#endif
