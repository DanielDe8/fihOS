#include "keyboard.h"

#include "lib/types.h"
#include "lib/stdio.h"
#include "drivers/pic.h"
#include "cpu/io.h"
#include "cpu/idt.h"
#include "cpu/isr.h"

void keyboard_init() {
    idt_set_entry(0x21, keyboard_isr, 0x8e);
    pic_enable_irq(1);
}

void __attribute__ ((interrupt)) keyboard_isr(int_frame_t* int_frame) {
    (void) int_frame;

    uint8_t scancode = inb(0x60);
    printf("KB 0x%x\n", scancode);

    pic_send_eoi(1);
}