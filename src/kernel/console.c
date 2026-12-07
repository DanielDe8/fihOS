#include "console.h"

#include "lib/types.h"
#include "lib/string.h" 
#include "drivers/vga.h"
#include "drivers/keyboard.h"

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

char console_getch() {
    return keyboard_getch_wait();
}

void console_gets(char* str, size_t str_size) {
    if (str_size == 0) return;

    *str = 0;

    char* dst = str;
    char ch;
    
    do {
        ch = console_getch();
        if (ch == '\b') {
            if (dst != str) { // length > 0
                *--dst = 0;
                console_backspace();
            }
        } else if (strlen(str) != str_size - 1) { // str_size - 1 to make room for \0
            if (ch != '\n') {
                *dst++ = ch;
                console_putch(ch);
            }
            *dst = 0;
        }
    } while (ch != '\n');
    console_newline();

    str[strlen(str)] = 0;
}