#include "lib/types.h"
#include "lib/string.h"
#include "kernel/console.h"
#include "kernel/shell.h"
#include "drivers/vga_attr.h"
#include "drivers/pic.h"
#include "drivers/keyboard.h"
#include "drivers/ata_pio.h"
#include "cpu/idt.h"
#include "cpu/io.h"

uint8_t buf[512];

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

    uint8_t status = ata_pio_id(&buf, 0);

    printf("status: 0x%x ; %x %x ... %x %x\n", status, buf[0], buf[1], buf[510], buf[511]);
    printf("%d\n", ((uint16_t*) buf)[60]);

    uint16_t* p = &((uint16_t*)buf)[27];
    while (p - &((uint16_t*)buf)[27] < 20) {
        console_putch((*p & 0xff00) >> 8);
        console_putch(*p++ & 0xff);
    }
    console_puts("\n\n");

    shell_loop();

    while (1);
}