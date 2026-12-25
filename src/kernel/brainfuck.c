#include "brainfuck.h"

#include "lib/types.h"
#include "lib/stdio.h"
#include "lib/string.h"
#include "kernel/console.h"

uint8_t bf_array[BF_ARRAY_SIZE];
size_t bf_array_ptr = 0;

void bf_reset() {
    memset(&bf_array, 0, BF_ARRAY_SIZE);
    bf_array_ptr = 0;
}

uint8_t bf_exec_str(const char* str) {
    size_t bf_src_ptr = 0;

    while (str[bf_src_ptr]) {
        switch (str[bf_src_ptr]) { // doesnt include loops
            case '+': {
                bf_array[bf_array_ptr]++;
                break;
            }
            case '-': {
                bf_array[bf_array_ptr]--;
                break;
            }
            case '<': {
                if (bf_array_ptr == 0) bf_array_ptr = BF_ARRAY_SIZE; // gets decremented immediately
                bf_array_ptr--;
                break;
            }
            case '>': {
                bf_array_ptr++;
                if (bf_array_ptr == BF_ARRAY_SIZE) bf_array_ptr = 0;
                break;
            }
            case ',': {
                bf_array[bf_array_ptr] = console_getch();
                break;
            }
            case '.': {
                putch(bf_array[bf_array_ptr]);
                break;
            }
            case '[': {
                if (bf_array[bf_array_ptr] == 0) {
                    size_t depth = 1;
                    bf_src_ptr++; // skip this char

                    while (depth > 0) {
                        if (str[bf_src_ptr] == '[') depth++;
                        else if (str[bf_src_ptr] == ']') depth--;
                        bf_src_ptr++;
                    }
                    bf_src_ptr--; // loop skips one

                    continue; // dont increment at the end
                }
                break;
            }
            case ']': {
                if (bf_array[bf_array_ptr] != 0) {
                    size_t depth = 1;
                    bf_src_ptr--; // skip this char

                    while (depth > 0) {
                        if (str[bf_src_ptr] == '[') depth--;
                        else if (str[bf_src_ptr] == ']') depth++;
                        bf_src_ptr--;
                    }
                    bf_src_ptr++; // loop skips one

                    continue; // dont increment at the end
                }
                break;
            }
        }
        
        bf_src_ptr++;
    }

    return 0;
}