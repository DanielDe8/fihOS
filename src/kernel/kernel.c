#include "lib/types.h"
#include "lib/stdio.h"
#include "kernel/console.h"
#include "drivers/vga_attr.h"
#include "drivers/pic.h"
#include "cpu/idt.h"
#include "cpu/io.h"

void kmain() {
    console_set_attr_char(ATTR_GREENTEXT);
    console_clear();

    idt_init();
    pic_init();
    enable_interrups();

    puts("fihOS> ");
    
    while (1);
}