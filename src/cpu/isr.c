#include "isr.h"

#include "lib/stdio.h"
#include "cpu/io.h"
#include "cpu/idt.h"
#include "drivers/vga_attr.h"
#include "kernel/console.h"

void isr_init() {
    for (uint8_t entry_i = 0; entry_i < 32; entry_i++) {
        if (entry_i == 8 || entry_i == 10 || entry_i == 11 || entry_i == 12 || entry_i == 13 || entry_i == 14 || entry_i == 17 || entry_i == 21) {
            idt_set_entry(entry_i, &isr_default_exception_err, 0x8e);
        } else {
            idt_set_entry(entry_i, &isr_default_exception_noerr, 0x8e);
        }
    }

    idt_set_entry(0, isr_div_by_zero, 0x8e);
    idt_set_entry(3, isr_breakpoint, 0x8e);
    idt_set_entry(8, isr_double_fault, 0x8e);
    idt_set_entry(13, isr_general_protection, 0x8e);
}

void __attribute__ ((interrupt)) isr_default_exception_err(int_frame_t *int_frame, uint32_t error_code) {
    (void) int_frame;

    console_set_attr_char(ATTR_ERROR);
    printf("\nError 0x%x: unhandled", error_code);

    halt();
}
void __attribute__ ((interrupt)) isr_default_exception_noerr(int_frame_t *int_frame) {
    (void) int_frame;

    console_set_attr_char(ATTR_ERROR);
    printf("\nError: unhandled (no error code)");

    halt();
}
void __attribute__ ((interrupt)) isr_div_by_zero(int_frame_t *int_frame) {
    (void) int_frame;

    console_set_attr_char(ATTR_ERROR);
    printf("\nError: division by zero");

    halt();
}
void __attribute__ ((interrupt)) isr_breakpoint(int_frame_t *int_frame) {
    (void) int_frame;

    console_set_attr_char(ATTR_ERROR);
    printf("\nError: BREAKPOINT!");

    halt();
}
void __attribute__ ((interrupt)) isr_double_fault(int_frame_t *int_frame, uint32_t error_code) {
    (void) int_frame;
    (void) error_code;

    console_set_attr_char(ATTR_ERROR);
    printf("\nError: DOUBLE FAULT!");

    halt();
}
void __attribute__ ((interrupt)) isr_general_protection(int_frame_t *int_frame, uint32_t error_code) {
    (void) int_frame;

    console_set_attr_char(ATTR_ERROR);
    printf("\nError: general protection fault (0x%x)\n", error_code);

    halt();
}