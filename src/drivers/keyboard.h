#pragma once

#include "drivers/keymap.h"
#include "cpu/isr.h"

typedef struct {
    key_t key;
    char key_char;
} key_event_t;

void keyboard_init();
void __attribute__ ((interrupt)) keyboard_isr(int_frame_t* int_frame);
key_event_t keyboard_get_event_wait();
char keyboard_getch_wait();