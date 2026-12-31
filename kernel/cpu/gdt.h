#pragma once

#include <types.h>

extern uint16_t gdt_kernel_cs;
extern uint16_t gdt_kernel_ds;

void gdt_init();