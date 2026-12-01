#pragma once

#include "lib/types.h"

#define VGA_SCREEN_X 80
#define VGA_SCREEN_Y 25

#define VGA_CURSOR_OFFSET(x,y) ((y) * VGA_SCREEN_X) + (x)

static char* VGA_MEM = (char*) 0xb8000;

static uint16_t cursor_x = 0;
static uint16_t cursor_y = 0;
static char char_attr = 0x07;

extern void vga_set_attr(char fg, char bg, char blink);
extern void vga_set_attr_char(char attr); 
void vga_sync_cursor();
void vga_putch_attr(char ch, char attr);
extern void vga_putch_unsync(char ch);
extern void vga_putch(char ch);
extern void vga_newline();
extern void vga_backspace();
void vga_puts(char* str);
void vga_clear();