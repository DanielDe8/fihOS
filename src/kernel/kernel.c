#include "lib/types.h"
#include "lib/stdio.h"
#include "kernel/console.h"
#include "drivers/vga_attr.h"
#include "cpu/idt.h"

void kmain() {
    console_set_attr(VGA_LIGHT_GREEN, VGA_BLACK, VGA_BLINK_OFF);
    console_clear();

    idt_init();

    puts("fihOS> ");
    
    while (1);
}