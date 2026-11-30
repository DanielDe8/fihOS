#pragma once

#include "lib/types.h"

typedef struct {
    // uint32_t ds;
    // // pusha reverse
    // uint32_t int_n;
    // uint32_t error_code;
    uint32_t eip, cs, eflags, esp, ss;
} __attribute__ ((packed)) int_frame_t;

__attribute__ ((interrupt)) void excep_handler_err_code(int_frame_t *int_frame, uint32_t error_code);
__attribute__ ((interrupt)) void excep_handler_no_err_code(int_frame_t *int_frame);