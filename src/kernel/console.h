#pragma once

#include "lib/types.h"

void console_set_attr_custom(char fg, char bg, char blink);
void console_set_attr(char attr);
void console_putch(char ch);
ssize_t console_write(const char* buf, size_t size);
void console_puts(const char* str);
void console_clear();
void console_newline();
void console_backspace();
char console_getch();
void console_gets(char* str, size_t str_size);