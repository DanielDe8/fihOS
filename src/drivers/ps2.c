#include "ps2.h"

#include "lib/types.h"
#include "drivers/pic.h"
#include "cpu/idt.h"

void ps2_init(uint8_t irq, void* isr) {
    idt_set_entry(0x20 + irq, isr, 0x8e);
    pic_enable_irq(irq);
}