#include "tty.h"

#include "lib/types.h"
#include "lib/string.h" 
#include "drivers/vga.h"
#include "drivers/keyboard.h"

static char tty_read_buf[TTY_READ_BUFSIZE + 1]; // + 1 for \0 at the end; tty_read removes \0 inside the buffer
static size_t tty_read_pos;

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

ssize_t tty_read(void* buf, size_t size) {
    if (size == 0) return 0;

    char* read_buf_offset = &tty_read_buf[tty_read_pos];

    if (tty_read_pos == 0) { // no chars buffered -> gets and block
        tty_gets(tty_read_buf, TTY_READ_BUFSIZE);
        tty_read_buf[strlen(tty_read_buf)] = '\n'; // ends with \n instead of \0
    }

    size_t remaining = strchr(read_buf_offset, '\n') - read_buf_offset + 1; // + 1 to include the \n itself
    size_t copy_size = size > remaining ? remaining : size; // TODO: implement and use MIN (2:40 am rn and im too lazy)

    memcpy(buf, read_buf_offset, copy_size);

    if (copy_size == remaining) tty_read_pos = 0; // no chars buffered (empty buffer) -> can reset pos
    else tty_read_pos += copy_size; // chars still buffered -> move pos

    return copy_size;
}