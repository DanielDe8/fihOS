#pragma once

#include "lib/types.h"

#define PS2_DATA_PORT 0x60
#define PS2_STATUS_PORT 0x64
#define PS2_KEYBOARD_IRQ 1

void ps2_init(uint8_t irq, void* isr);