#pragma once

#include "lib/types.h"

#define IDT_MAX_ENTRIES 256

void idt_init();
void idt_set_entry(uint8_t vector, void* isr, uint8_t flags);