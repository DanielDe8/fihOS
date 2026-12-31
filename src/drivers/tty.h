#pragma once

#include "lib/types.h"

#define TTY_READ_BUFSIZE 256 

void tty_set_attr_custom(char fg, char bg, char blink);
void tty_set_attr(char attr);
void tty_putch(char ch);
ssize_t tty_write(const void* buf, size_t size);
void tty_puts(const char* str);
void tty_clear();
void tty_newline();
void tty_backspace();
char tty_getch();
void tty_gets(char* str, size_t str_size);
ssize_t tty_read(void* buf, size_t size);