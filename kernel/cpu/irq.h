#pragma once

#include "lib/types.h"

void irq_install(uint8_t irq, void* isr);