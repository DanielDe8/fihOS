#include "pic.h"

#include "cpu/io.h"

static uint8_t pic1_mask;
static uint8_t pic2_mask;

void pic_init() {
    pic_remap(0x20, 0x28); // 0x20 = first free irq after cpu exceptions
}

void pic_remap(uint32_t offset_master, uint32_t offset_slave) {
    outb_wait(PIC1_CMD_PORT, PIC_ICW1); // ICW1 - init
    outb_wait(PIC2_CMD_PORT, PIC_ICW1);
    outb_wait(PIC1_DATA_PORT, offset_master); // ICW2 - offsets
    outb_wait(PIC2_DATA_PORT, offset_slave);
    outb_wait(PIC1_DATA_PORT, 1 << PIC_CASCADE_IRQ); // ICW3 - master -> slave irq bitmask
    outb_wait(PIC2_DATA_PORT, PIC_CASCADE_IRQ); // slave -> see .h
    outb_wait(PIC1_DATA_PORT, PIC_ICW4); // ICW4 - mode
    outb_wait(PIC2_DATA_PORT, PIC_ICW4);

    outb_wait(PIC1_DATA_PORT, 0xff); // mask all irqs
    outb_wait(PIC2_DATA_PORT, 0xff);

    pic1_mask = 0xff;
    pic2_mask = 0xff;
}

void pic_enable_irq(uint8_t irq) {
    if (irq < 8) {
        pic1_mask &= ~(1 << irq); // unmask irq if on master pic
        outb_wait(PIC1_DATA_PORT, pic1_mask);
    } else {
        pic2_mask &= ~(1 << (irq - 8)); // unmask irq on slave
        pic1_mask &= ~(1 << PIC_CASCADE_IRQ); // unsmask cascade irq on master
        outb_wait(PIC1_DATA_PORT, pic1_mask);
        outb_wait(PIC2_DATA_PORT, pic2_mask);
    }
}

void pic_disable_irq(uint8_t irq) {
    if (irq < 8) {
        pic1_mask |= (1 << irq); // mask irq if on master pic
        outb_wait(PIC1_DATA_PORT, pic1_mask);
    } else {
        pic2_mask |= (1 << (irq - 8)); // mask irq on slave
        outb_wait(PIC2_DATA_PORT, pic2_mask);
    }
}

void pic_send_eoi(uint8_t irq) {
    if (irq >= 8) outb_wait(PIC2_CMD_PORT, PIC_EOI);
    outb_wait(PIC1_CMD_PORT, PIC_EOI);
}