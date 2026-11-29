#include "vga.h"

#include "lib/types.h"
#include "cpu/io.h"

char* VGA_MEM = (char*) 0xb8000;

int cursor_x = 0;
int cursor_y = 0;
char char_attr = 0x07;

inline void vga_set_attr(char fg, char bg, char blink) {
    char_attr = (blink << 7) + (bg << 4) + fg;
}

void vga_sync_cursor() {
    int cursor_offset = VGA_CURSOR_OFFSET(cursor_x, cursor_y);

    outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8_t) (cursor_offset & 0xFF));
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8_t) ((cursor_offset >> 8) & 0xFF));
}

void vga_putch_attr(char ch, char attr) {
    int cursor_offset = VGA_CURSOR_OFFSET(cursor_x, cursor_y);
    VGA_MEM[(cursor_offset * 2)] = ch;
    VGA_MEM[(cursor_offset * 2) + 1] = attr;
}

inline void vga_putch_unsync(char ch) {
    vga_putch_attr(ch, char_attr);
    cursor_x++;
}

inline void vga_putch(char ch) {
    vga_putch_unsync(ch);
    vga_sync_cursor();
}

inline void vga_newline() {
    cursor_x = 0;
    cursor_y++;
}

inline void vga_backspace() {
    cursor_x--;
    vga_putch_unsync(' ');
    cursor_x--;
}

void vga_puts(char* str) {
    while (*str) {
        if (*str == '\n') {
            vga_newline();
        } else if (*str == '\b') {
            vga_backspace();
        } else {
            vga_putch_unsync(*str);
        }
        str++;
    }
    vga_sync_cursor();
}

void vga_clear() {
    for (char xx = 0; xx < VGA_SCREEN_X; xx++) {
        for (char yy = 0; yy < VGA_SCREEN_Y; yy++) {
            cursor_x = xx;
            cursor_y = yy;
            vga_putch_unsync(' ');
        }
    }
    cursor_x = 0;
    cursor_y = 0;
}