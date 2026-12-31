#include "lib/types.h"
#include "lib/string.h"
#include "drivers/tty.h"
#include "drivers/vga_attr.h"
#include "drivers/pic.h"
#include "drivers/disk.h"
#include "drivers/keyboard.h"
#include "drivers/pit.h"
#include "drivers/ata_pio.h"
#include "fs/fs.h"
#include "cpu/gdt.h"
#include "cpu/idt.h"
#include "cpu/io.h"
#include "programs/shell.h"

extern uint8_t __bss_start; // from the default linker script
extern uint8_t _end;

void kmain() {
    memset(&__bss_start, 0, &_end - &__bss_start); // clear .bss (bufffers n some shit)

    tty_set_attr(ATTR_GREENTEXT);
    tty_clear();

    gdt_init();
    idt_init();
    pic_init();
    keyboard_init();
    pit_init();
    disk_init();
    enable_interrupts();

    fs_init();

    tty_newline();

    shell_loop();

    while (1);
}