#include "keyboard.h"

#include "lib/types.h"
#include "lib/stdio.h"
#include "drivers/pic.h"
#include "drivers/ps2.h"
#include "cpu/io.h"
#include "cpu/idt.h"
#include "cpu/isr.h"

void keyboard_init() {
    ps2_init(PS2_KEYBOARD_IRQ, keyboard_isr);
}

void __attribute__ ((interrupt)) keyboard_isr(int_frame_t* int_frame) {
    (void) int_frame;

    uint8_t scancode = inb(PS2_DATA_PORT);
    printf("0x%x ", scancode);

    pic_send_eoi(1);
}