#include "console.h"

#include "drivers/vga.h"

void console_set_attr_custom(char fg, char bg, char blink) {
    vga_set_attr_custom(fg, bg, blink);
}

void console_set_attr(char attr)  {
    vga_set_attr(attr);
}

void console_putch(char ch) {
    vga_putch(ch);
}

void console_puts(char* str) {
    vga_puts(str);
}

void console_clear() {
    vga_clear();
}

void console_newline() {
    vga_newline();
}

void console_backspace() {
    vga_backspace();
}