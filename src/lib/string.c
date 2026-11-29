#include "string.h"

#include "lib/types.h"

uint16_t strlen(char* str) {
    uint16_t len = 0;
    while (*str++) len++;
    return len;
}

void strcat(char* dest, const char* src) {
    dest += strlen(dest); // go to the end of the string
    while (*src) {
        *dest++ = *src++;
    }
}