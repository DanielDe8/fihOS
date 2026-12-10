#include "keyboard.h"

#include "lib/types.h"
#include "lib/stdio.h"
#include "drivers/pic.h"
#include "drivers/ps2.h"
#include "drivers/keymap.h"
#include "cpu/io.h"
#include "cpu/idt.h"
#include "cpu/isr.h"

static bool_t is_shift_pressed, is_caps_pressed = 0;
static volatile bool_t key_available = 0;
static volatile key_event_t last_key_event;

void keyboard_init() {
    ps2_init(PS2_KEYBOARD_IRQ, keyboard_isr);
}

void __attribute__ ((interrupt)) keyboard_isr(int_frame_t* int_frame) {
    (void) int_frame;

    uint8_t scancode = inb(PS2_DATA_PORT);
    uint8_t is_make = !((scancode & 0x80) == 0x80); // most significant bit = 0 -> make else break
    key_t key = keymap_scancode_set1[scancode & 0x7f];
    const char* current_keymap = is_shift_pressed ? keymap_chars_shift : keymap_chars_base; // use shifted keymap if shift is pressed
    char key_char = current_keymap[key];
    if (is_caps_pressed && key_char >= 'a' && key_char <= 'z') key_char += ('A' - 'a'); // caps only changes the letters

    if (key == KEY_LEFT_SHIFT || key == KEY_RIGHT_SHIFT) {
        is_shift_pressed = is_make;
    } else if (key == KEY_CAPS_LOCK && is_make) {
        is_caps_pressed = !is_caps_pressed;
    }

    if (is_make && key_char) {
        key_available = 1;
        last_key_event.key = key;
        last_key_event.key_char = key_char;
    }

    pic_send_eoi(1);
}

key_event_t keyboard_get_event_wait() {
    key_available = 0;
    while (!key_available) hlt();
    return last_key_event;
}

char keyboard_getch_wait() {
    return keyboard_get_event_wait().key_char;
}