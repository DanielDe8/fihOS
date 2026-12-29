#pragma once

#include "lib/types.h"

#define VGA_SCREEN_X 80
#define VGA_SCREEN_Y 25

#define VGA_CURSOR_OFFSET(x,y) ((y) * VGA_SCREEN_X) + (x)

void vga_set_attr_custom(uint8_t fg, uint8_t bg, uint8_t blink);
extern void vga_set_attr(uint8_t attr);
void vga_get_cursor(uint16_t* x, uint16_t* y);
void vga_set_cursor(uint16_t x, uint16_t y);
void vga_move_cursor(int16_t dx, int16_t dy);
void vga_sync_cursor();
void vga_setchar_at(char ch, uint16_t x, uint16_t y);
extern void vga_setchar(char ch);
void vga_putch_unsync(char ch);
void vga_putch(char ch);
void vga_newline();
void vga_backspace();
ssize_t vga_write(const char* buf, size_t size);
void vga_puts(const char* str);
void vga_clear();
void vga_scroll_up();