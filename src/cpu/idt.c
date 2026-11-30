#include "idt.h"

#include "lib/types.h"
#include "lib/stdio.h"
#include "cpu/isr.h"

static idt_entry_t idt[IDT_MAX_ENTRIES];
static idtr_t idtr;

void idt_init() {
    idtr.idt_address = (uint32_t) &idt;
    idtr.idt_size = (sizeof(idt_entry_t) * IDT_MAX_ENTRIES) - 1;

    for (uint8_t entry_i = 0; entry_i < 32; entry_i++) {
        if (entry_i == 8  || entry_i == 10 || entry_i == 11 || entry_i == 12 || 
            entry_i == 13 || entry_i == 14 || entry_i == 17 || entry_i == 21) {
            idt_set_entry(entry_i, &excep_handler_err_code, 0x8f);
        } else {
            // Exception does not take an error code
            idt_set_entry(entry_i, &excep_handler_no_err_code, 0x8f);
        }
    }

    printf("Loading IDT...\n");
    printf("Address: 0x%x, Size: %u\n", idtr.idt_address, idtr.idt_size);

    __asm__ volatile ("lidt %0" : :  "m"(idtr));
    __asm__ volatile ("sti");
}

void idt_set_entry(uint8_t index, void* isr, uint8_t flags) {
    idt_entry_t* idt_entry = &idt[index];

    idt_entry->isr_address_low = (uint32_t) isr & 0xffff;
    idt_entry->kernel_code_segment = 0x8;
    idt_entry->zero = 0;
    idt_entry->flags = flags;
    idt_entry->isr_address_high = ((uint32_t) isr >> 16) & 0xffff;
}