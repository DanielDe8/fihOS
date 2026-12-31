#include "tty.h"

#include "lib/types.h"
#include "lib/string.h" 
#include "drivers/vga.h"
#include "drivers/keyboard.h"

void tty_set_attr_custom(char fg, char bg, char blink) {
    vga_set_attr_custom(fg, bg, blink);
}

void tty_set_attr(char attr)  {
    vga_set_attr(attr);
}

void tty_putch(char ch) {
    vga_putch(ch);
}

ssize_t tty_write(const void* buf, size_t size) {
    return vga_write(buf, size);
}

void tty_puts(const char* str) {
    vga_puts(str);
}

void tty_clear() {
    vga_clear();
}

void tty_newline() {
    vga_newline();
}

void tty_backspace() {
    vga_backspace();
}

char tty_getch() {
    return keyboard_getch_wait();
}

void tty_gets(char* str, size_t str_size) {
    if (str_size == 0) return;

    key_event_t key_event;
    size_t cursor = 0;
    
    str[cursor] = 0;

    do {
        key_event = keyboard_get_event_wait();
        size_t len = strlen(str);

        if (key_event.key_char == '\b') {
            if (cursor > 0) { // length > 0
                strremove(str, --cursor);

                vga_move_cursor(-1, 0);

                vga_puts(&str[cursor]); // reprint string after the cursor
                vga_putch(' '); // clear last char
                
                vga_move_cursor(-(len - cursor), 0); // restore cursor position
            }
        } else if (key_event.key == KEY_LEFT_ARROW && cursor > 0) {
            cursor--;
            vga_move_cursor(-1, 0);
        } else if (key_event.key == KEY_RIGHT_ARROW && cursor < len) {
            cursor++;
            vga_move_cursor(1, 0);
        } else if (key_event.key_char && len != str_size - 1) { // str_size - 1 to make room for \0
            if (key_event.key_char != '\n') {
                strinsert(str, cursor++, key_event.key_char, str_size);

                vga_puts(&str[cursor - 1]); // -1 to print the new char too

                vga_move_cursor(-(len - cursor + 1), 0);
            }
        }
    } while (key_event.key_char != '\n');
    tty_newline();

    str[strlen(str)] = 0;
}