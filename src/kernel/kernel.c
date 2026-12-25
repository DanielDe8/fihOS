#include "lib/types.h"
#include "lib/string.h"
#include "kernel/console.h"
#include "kernel/shell.h"
#include "drivers/vga_attr.h"
#include "drivers/pic.h"
#include "drivers/keyboard.h"
#include "cpu/idt.h"
#include "cpu/io.h"

extern uint8_t __bss_start; // from the default linker script
extern uint8_t _end;

void kmain() {
    memset(&__bss_start, 0, &_end - &__bss_start); // clear .bss (for bufffers n some shit)

    console_set_attr(ATTR_GREENTEXT);
    console_clear();

    idt_init();
    pic_init();
    keyboard_init();
    enable_interrupts();

    shell_loop();

    while (1);
}