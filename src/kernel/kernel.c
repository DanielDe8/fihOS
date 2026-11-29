#include "lib/types.h"
#include "drivers/vga.h"
#include "drivers/vga_attr.h"

void kmain() {
    vga_set_attr(VGA_LIGHT_GREEN, VGA_BLACK, VGA_BLINK_OFF);
    vga_clear();

    vga_set_attr(VGA_LIGHT_CYAN, VGA_BLACK, VGA_BLINK_OFF);
    vga_puts("Welcome to fihOS!\n");
    vga_newline();

    vga_set_attr(VGA_LIGHT_GREEN, VGA_BLACK, VGA_BLINK_OFF);
    vga_puts("fihOS> ");

    // int x = 0/0;

    while (1);
}