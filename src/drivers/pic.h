#pragma once

#include "lib/types.h"

#define PIC1 0x20
#define PIC2 0xA0
#define PIC1_CMD PIC1
#define PIC2_CMD PIC2
#define PIC1_DATA (PIC1+1)
#define PIC2_DATA (PIC2+1)

#define PIC_ICW1 0x11 // init, edge-triggered, 8086 - zero, cascaded, ICW4 present
#define PIC_CASCADE_IRQ 2 // master pic irq to which the slave is connected
#define PIC_ICW4 0x01 // 8086 mode, no extra modes
#define PIC_EOI 0x20 // end of interrupt

void pic_init();
void pic_remap(uint32_t offset_master, uint32_t offset_slave);
void pic_enable_irq(uint8_t irq);
void pic_disable_irq(uint8_t irq);
void pic_send_eoi(uint8_t irq);