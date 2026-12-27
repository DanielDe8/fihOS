#include "keyboard.h"

#include "lib/types.h"
#include "lib/stdio.h"
#include "drivers/pic.h"
#include "drivers/ps2.h"
#include "drivers/keymap.h"
#include "cpu/io.h"
#include "cpu/isr.h"
#include "cpu/irq.h"

static volatile bool_t shift_pressed = 0, caps_lock_on = 0;
static volatile bool_t extended_scancode = 0;
static volatile bool_t key_available = 0;
static volatile key_event_t last_key_event;

void keyboard_init() {
    irq_install(PS2_KEYBOARD_IRQ, keyboard_isr);
}

void __attribute__ ((interrupt)) keyboard_isr(int_frame_t* int_frame) {
    (void) int_frame;

    uint8_t scancode = inb(PS2_DATA_PORT);
    if (scancode == 0xe0) {
        extended_scancode = 1;
        pic_send_eoi(PS2_KEYBOARD_IRQ);
        return;
    }

    uint8_t is_make = !((scancode & 0x80) == 0x80); // most significant bit = 0 -> make else break

    const key_t* current_scancode_set = extended_scancode ? keymap_scancode_set1_extended : keymap_scancode_set1;
    key_t key = current_scancode_set[scancode & 0x7f];

    const char* current_keymap = shift_pressed ? keymap_chars_shift : keymap_chars_base; // use shifted keymap if shift is pressed
    char key_char = current_keymap[key];

    if (caps_lock_on && key_char >= 'a' && key_char <= 'z') key_char += ('A' - 'a'); // caps only changes the letters

    if (key == KEY_LEFT_SHIFT || key == KEY_RIGHT_SHIFT) {
        shift_pressed = is_make;
    } else if (key == KEY_CAPS_LOCK && is_make) {
        caps_lock_on = !caps_lock_on;
    }

    if (extended_scancode) extended_scancode = 0; // extended only for one scancode

    if (is_make) {
        key_available = 1;
        last_key_event.key = key;
        last_key_event.key_char = key_char;
    }

    pic_send_eoi(PS2_KEYBOARD_IRQ);
}

key_event_t keyboard_get_event_wait() {
    key_available = 0;
    while (!key_available) hlt();
    return last_key_event;
}

char keyboard_getch_wait() {
    while (1) {
        char key_char = keyboard_get_event_wait().key_char;
        if (key_char) return key_char;
    }
}