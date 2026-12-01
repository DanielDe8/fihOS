#pragma once

void console_set_attr(char fg, char bg, char blink);
void console_set_attr_char(char attr);
void console_putch(char ch);
void console_puts(char* str);
void console_clear();
void console_newline();
void console_backspace();