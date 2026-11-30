#include "isr.h"

#include "lib/stdio.h"

__attribute__ ((interrupt)) void excep_handler_err_code(int_frame_t *int_frame, uint32_t error_code) {
    printf("ERR CODE: %d = 0x%x\n", error_code, error_code);
    __asm__ volatile ("cli;hlt");
}

__attribute__ ((interrupt)) void excep_handler_no_err_code(int_frame_t *int_frame) {
    printf("NO ERR CODE\n");
    __asm__ volatile ("cli;hlt");
}