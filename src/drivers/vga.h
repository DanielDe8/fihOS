#pragma once

#define VGA_SCREEN_X 80
#define VGA_SCREEN_Y 25

#define VGA_CURSOR_OFFSET(x,y) ((y) * VGA_SCREEN_X) + (x)

extern char* VGA_MEM;

extern int cursor_x;
extern int cursor_y;
extern char attr;

extern void vga_set_attr(char fg, char bg, char blink);
void vga_sync_cursor();
void vga_putch_attr(char ch, char attr);
extern void vga_putch_unsync(char ch);
extern void vga_putch(char ch);
extern void vga_newline();
extern void vga_backspace();
void vga_puts(char* str);
void vga_clear();