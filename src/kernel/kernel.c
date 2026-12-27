#include "lib/types.h"
#include "lib/string.h"
#include "kernel/console.h"
#include "kernel/shell.h"
#include "drivers/vga_attr.h"
#include "drivers/pic.h"
#include "drivers/disk.h"
#include "drivers/keyboard.h"
#include "drivers/pit.h"
#include "drivers/ata_pio.h"
#include "cpu/gdt.h"
#include "cpu/idt.h"
#include "cpu/io.h"

extern uint8_t __bss_start; // from the default linker script
extern uint8_t _end;

void kmain() {
    memset(&__bss_start, 0, &_end - &__bss_start); // clear .bss (bufffers n some shit)

    console_set_attr(ATTR_GREENTEXT);
    console_clear();

    gdt_init();
    idt_init();
    pic_init();
    keyboard_init();
    pit_init();
    disk_init();
    enable_interrupts();

    console_newline();

    shell_loop();

    while (1);
}