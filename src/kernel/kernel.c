#include "lib/types.h"
#include "lib/stdio.h"
#include "kernel/console.h"
#include "kernel/shell.h"
#include "drivers/vga_attr.h"
#include "drivers/pic.h"
#include "drivers/keyboard.h"
#include "cpu/idt.h"
#include "cpu/io.h"

void kmain() {
    console_set_attr(ATTR_GREENTEXT);
    console_clear();

    idt_init();
    pic_init();
    keyboard_init();
    enable_interrupts();

    shell_loop();

    while (1);
}