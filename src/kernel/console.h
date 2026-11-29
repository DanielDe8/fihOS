#pragma once

void console_set_attr(char fg, char bg, char blink);
void console_putch(char ch);
void console_puts(char* str);
void vga_newline();
void vga_backspace();