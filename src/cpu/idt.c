#include "idt.h"

#include "lib/types.h"
#include "lib/stdio.h"
#include "cpu/isr.h"

static idt_entry_t idt[IDT_MAX_ENTRIES];
static idtr_t idtr;

void idt_init() {
    idtr.idt_address = (uint32_t) &idt;
    idtr.idt_size = (sizeof(idt_entry_t) * IDT_MAX_ENTRIES) - 1;

    isr_init();

    printf("Loading IDT...\n");

    __asm__ volatile ("lidt %0" : :  "m"(idtr));
}

void idt_set_entry(uint8_t index, void* isr, uint8_t flags) {
    idt_entry_t* idt_entry = &idt[index];

    idt_entry->isr_address_low = (uint32_t) isr & 0xffff;
    idt_entry->kernel_code_segment = 0x8;
    idt_entry->zero = 0;
    idt_entry->flags = flags;
    idt_entry->isr_address_high = ((uint32_t) isr >> 16) & 0xffff;
}