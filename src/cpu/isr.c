#include "isr.h"

#include "lib/stdio.h"
#include "cpu/io.h"
#include "drivers/vga_attr.h"
#include "kernel/console.h"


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

    console_set_attr_char(ATTR_ERROR);
    printf("\nError: DOUBLE FAULT!", error_code);

    halt();
}