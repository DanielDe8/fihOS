#pragma once

#include "cpu/isr.h"

void keyboard_init();
void __attribute__ ((interrupt)) keyboard_isr(int_frame_t* int_frame);
char keyboard_getch_wait();