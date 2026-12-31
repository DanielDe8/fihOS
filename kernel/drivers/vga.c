#include "vga.h"

#include "lib/types.h"
#include "cpu/io.h"

static volatile uint16_t* VGA_MEM = (uint16_t*) 0xb8000;

static uint16_t cursor_x = 0;
static uint16_t cursor_y = 0;
uint8_t char_attr = 0x07;

void vga_set_attr_custom(uint8_t fg, uint8_t bg, uint8_t blink) {
    char_attr = (blink << 7) + (bg << 4) + fg;
}

inline void vga_set_attr(uint8_t attr) {
    char_attr = attr;
}

void vga_get_cursor(uint16_t* x, uint16_t* y) {
    *x = cursor_x;
    *y = cursor_y;
}

void vga_set_cursor(uint16_t x, uint16_t y) {
    cursor_x = x;
    cursor_y = y;
    vga_sync_cursor();
}

void vga_move_cursor(int16_t dx, int16_t dy) {
    cursor_x += dx;
    cursor_y += dy;
    vga_sync_cursor();
}

void vga_sync_cursor() {
    uint16_t cursor_offset = VGA_CURSOR_OFFSET(cursor_x, cursor_y);

    outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8_t) (cursor_offset & 0xFF));
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8_t) ((cursor_offset >> 8) & 0xFF));
}

void vga_setchar_at(char ch, uint16_t x, uint16_t y) {
    VGA_MEM[VGA_CURSOR_OFFSET(x, y)] = (char_attr << 8) | ch;
}

inline void vga_setchar(char ch) {
    vga_setchar_at(ch, cursor_x, cursor_y);
}

void vga_putch_unsync(char ch) {
    if (ch == '\n') {
        vga_newline();
    } else if (ch == '\b') {
        vga_backspace();
    } else if (ch) { // dont print \0
        vga_setchar(ch);
        cursor_x++;

        if (cursor_x >= VGA_SCREEN_X) {
            cursor_x = 0;
            cursor_y++;
        }
        if (cursor_y >= VGA_SCREEN_Y) {
            vga_scroll_up();
        }
    }
}

void vga_putch(char ch) {
    vga_putch_unsync(ch);
    vga_sync_cursor();
}

void vga_newline() {
    cursor_x = 0;
    cursor_y++;
    if (cursor_y >= VGA_SCREEN_Y) {
        vga_scroll_up();
    }
    vga_sync_cursor();
}

void vga_backspace() {
    if (cursor_x == 0) {
        if (cursor_y == 0) return;
        cursor_y--;
        cursor_x = VGA_SCREEN_X - 1;
    } else {
        cursor_x--;
    }
    vga_setchar(' ');
    vga_sync_cursor();
}

ssize_t vga_write(const char* buf, size_t size) {
    size_t ret = size;

    while (size--) vga_putch_unsync(*buf++);
    vga_sync_cursor();
    
    return ret;
}

void vga_puts(const char* str) {
    while (*str) vga_putch_unsync(*str++);
    vga_sync_cursor();
}

void vga_clear() {
    for (uint8_t xx = 0; xx < VGA_SCREEN_X; xx++) {
        for (uint8_t yy = 0; yy < VGA_SCREEN_Y; yy++) {
            cursor_x = xx;
            cursor_y = yy;
            vga_setchar(' ');
        }
    }
    cursor_x = 0;
    cursor_y = 0;
    vga_sync_cursor();
}

void vga_scroll_up() {
    for (uint8_t yy = 0; yy < VGA_SCREEN_Y - 1; yy++) {
        for (uint8_t xx = 0; xx < VGA_SCREEN_X; xx++) {
            VGA_MEM[VGA_CURSOR_OFFSET(xx, yy)] = VGA_MEM[VGA_CURSOR_OFFSET(xx, yy + 1)]; // move the lines
        }
    }

    for (uint8_t xx = 0; xx < VGA_SCREEN_X; xx++) { 
        vga_setchar_at(' ', xx, VGA_SCREEN_Y - 1); // clear the last one
    } 

    cursor_y = VGA_SCREEN_Y - 1;
    vga_sync_cursor();
}