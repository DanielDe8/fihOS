#pragma once

#include "lib/types.h"

typedef struct {
    uint32_t eip, cs, eflags, esp, ss;
} __attribute__ ((packed)) int_frame_t;

void isr_init();

void __attribute__ ((interrupt)) isr_default_exception_err(int_frame_t *int_frame, uint32_t error_code);
void __attribute__ ((interrupt)) isr_default_exception_noerr(int_frame_t *int_frame);
void __attribute__ ((interrupt)) isr_div_by_zero(int_frame_t *int_frame);
void __attribute__ ((interrupt)) isr_breakpoint(int_frame_t *int_frame);
void __attribute__ ((interrupt)) isr_double_fault(int_frame_t *int_frame, uint32_t error_code);
void __attribute__ ((interrupt)) isr_general_protection(int_frame_t *int_frame, uint32_t error_code);
