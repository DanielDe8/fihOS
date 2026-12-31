#include "pit.h"

#include "lib/types.h"
#include "drivers/pic.h"
#include "cpu/io.h"
#include "cpu/isr.h"
#include "cpu/irq.h"

volatile uint32_t pit_milis;

void pit_init() {
    outb(PIT_CMD_PORT, 0b00110110); // init

    uint16_t divisor = PIT_FREQUENCY / PIT_HZ;

    outb(PIT_CHANNEL0_PORT, divisor & 0x00ff);
    outb(PIT_CHANNEL0_PORT, (divisor & 0xff00) >> 8);

    irq_install(PIT_IRQ, pit_isr);
}

void __attribute__ ((interrupt)) pit_isr(int_frame_t* int_frame) {
    (void) int_frame;

    pit_milis++;

    pic_send_eoi(PIT_IRQ);
}