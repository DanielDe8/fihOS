#pragma once

#include "lib/types.h"

typedef struct {
    uint16_t isr_address_low;
    uint16_t code_segment;
    uint8_t zero;
    uint8_t type_attributes;
    uint16_t isr_address_high;
} __attribute__ ((packed)) idt_entry_t;

typedef struct {
    uint16_t idt_size;
    uint32_t idt_address;
} __attribute__ ((packed)) idtr_t;

idt_entry_t idt[256];
idtr_t idtr;