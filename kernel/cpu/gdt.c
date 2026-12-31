#include "gdt.h"

#include "lib/types.h"

typedef struct {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_mid;
    uint8_t access;
    uint8_t flags_limit; // 0bffffllll - f = flags, l = high limit
    uint8_t base_high;
} __attribute__ ((packed)) gdt_entry_t;

typedef struct {
    uint16_t limit; // gdt size - 1
    uint32_t ptr; // gdt pointer
} __attribute__ ((packed)) gdtr_t;

typedef struct {
    gdt_entry_t null_desc;
    gdt_entry_t kernel_code;
    gdt_entry_t kernel_data;
} gdt_t;

gdt_t gdt;
gdtr_t gdtr;
uint16_t gdt_kernel_cs;
uint16_t gdt_kernel_ds;

gdt_entry_t gdt_entry(uint32_t base, uint32_t limit, uint8_t access, uint8_t flags) {
    return (gdt_entry_t) { 
        .limit_low = limit & 0xffff,
        .base_low = base & 0xffff,
        .base_mid = (base & 0xff0000) >> 16,
        .access = access,
        .flags_limit = (flags & 0xf0) | ((limit & 0x0f0000) >> 16),
        .base_high = (base & 0xff000000) >> 24
    };
}

void gdt_init() {
    gdt = (gdt_t) {
        .null_desc = (gdt_entry_t) { 0 },
        .kernel_code = gdt_entry(0, 0xfffff, 0b10011010, 0b11000000),
        .kernel_data = gdt_entry(0, 0xfffff, 0b10010010, 0b11000000)
    };
    gdtr = (gdtr_t) {
        .limit = sizeof(gdt) - 1,
        .ptr = (uint32_t) &gdt
    };

    gdt_kernel_cs = ((uint32_t) &gdt.kernel_code) - ((uint32_t) &gdt);
    gdt_kernel_ds = ((uint32_t) &gdt.kernel_data) - ((uint32_t) &gdt);

    __asm__ volatile("lgdt %0" : : "m"(gdtr) : "memory");
}