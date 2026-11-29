#include "string.h"

#include "lib/types.h"

uint16_t strlen(const char* str) {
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

void strrev(char* str) {
    if (!*str) return;
    for (uint8_t i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        char c = str[i];
        str[i] = str[j];
        str[j] = c;
    }
}