#include "lib/types.h"
#include "lib/stdio.h"
#include "kernel/console.h"
#include "drivers/vga_attr.h"

void kmain() {
    console_set_attr(VGA_LIGHT_GREEN, VGA_BLACK, VGA_BLINK_OFF);
    console_clear();

    console_set_attr(VGA_LIGHT_CYAN, VGA_BLACK, VGA_BLINK_OFF);
    puts("Welcome to fihOS!\n");
    console_newline();

    console_set_attr(VGA_LIGHT_GREEN, VGA_BLACK, VGA_BLINK_OFF);
    puts("fihOS> ");
    
    while (1);
}