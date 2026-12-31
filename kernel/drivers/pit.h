#pragma once

#include "cpu/isr.h"

#define PIT_IRQ 0

#define PIT_CMD_PORT      0x43
#define PIT_CHANNEL0_PORT 0x40

#define PIT_FREQUENCY 1193182
#define PIT_HZ 1000

extern volatile uint32_t pit_milis;

void pit_init();
void __attribute__ ((interrupt)) pit_isr(int_frame_t* int_frame);