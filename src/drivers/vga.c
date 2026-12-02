#include "vga.h"

#include "lib/types.h"
#include "cpu/io.h"

static uint16_t* VGA_MEM = (uint16_t*) 0xb8000;

static uint16_t cursor_x = 0;
static uint16_t cursor_y = 0;
static uint8_t char_attr = 0x07;

inline void vga_set_attr(uint8_t fg, uint8_t bg, uint8_t blink) {
    char_attr = (blink << 7) + (bg << 4) + fg;
}

inline void vga_set_attr_char(uint8_t attr) {
    char_attr = attr;
}

void vga_sync_cursor() {
    uint16_t cursor_offset = VGA_CURSOR_OFFSET(cursor_x, cursor_y);

    outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8_t) (cursor_offset & 0xFF));
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8_t) ((cursor_offset >> 8) & 0xFF));
}

void vga_putch_attr(char ch, uint8_t attr) {
    VGA_MEM[VGA_CURSOR_OFFSET(cursor_x, cursor_y)] = (attr << 8) | ch;
}

inline void vga_putch_unsync(char ch) {
    vga_putch_attr(ch, char_attr);
    cursor_x++;
    if (cursor_x >= VGA_SCREEN_X) {
        cursor_x = 0;
        cursor_y++;
    }
    if (cursor_y >= VGA_SCREEN_Y) {
        vga_scroll_up();
    }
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
    for (uint8_t xx = 0; xx < VGA_SCREEN_X; xx++) {
        for (uint8_t yy = 0; yy < VGA_SCREEN_Y; yy++) {
            cursor_x = xx;
            cursor_y = yy;
            vga_putch_unsync(' ');
        }
    }
    cursor_x = 0;
    cursor_y = 0;
}

void vga_scroll_up() {
    uint8_t cursor_x_res = cursor_x;
    uint8_t cursor_y_res = cursor_y - 1;

    for (uint8_t yy = 0; yy < VGA_SCREEN_Y; yy++) {
        for (uint8_t xx = 0; xx < VGA_SCREEN_X; xx++) {
            if (yy == VGA_SCREEN_Y - 1) { // last row
                cursor_x = xx;
                cursor_y = yy;
                vga_putch_attr(0, char_attr);
            } else {
                VGA_MEM[VGA_CURSOR_OFFSET(xx, yy)] = VGA_MEM[VGA_CURSOR_OFFSET(xx, yy + 1)];
            }
        }
    }

    cursor_x = cursor_x_res;
    cursor_y = cursor_y_res;
    vga_sync_cursor();
}