#pragma once

#include "lib/types.h"

#define IDT_MAX_ENTRIES 256

typedef struct {
    uint16_t isr_address_low;
    uint16_t kernel_code_segment;
    uint8_t zero;
    uint8_t flags;
    uint16_t isr_address_high;
} __attribute__ ((packed)) idt_entry_t;

typedef struct {
    uint16_t idt_size;
    uint32_t idt_address;
} __attribute__ ((packed)) idtr_t;

void idt_init();
void idt_set_entry(uint8_t vector, void* isr, uint8_t flags);