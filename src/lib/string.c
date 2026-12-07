#include "string.h"

#include "lib/types.h"

size_t strlen(const char* str) {
    size_t len = 0;
    while (*str++) len++;
    return len;
}

void strcat(char* dest, const char* src) {
    dest += strlen(dest); // go to the end of the string
    while (*src) {
        *dest++ = *src++;
    }
}

const char* strchr(const char* str, char ch) {
    do { 
        if (*str == ch) return str;
    } while (*str++);

    return NULL;
}

void strrev(char* str) {
    if (!*str) return;
    for (size_t i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        char c = str[i];
        str[i] = str[j];
        str[j] = c;
    }
}

int16_t strcmp(const char* str1, const char* str2) {
    while (*str1 && (*str1 == *str2)) { str1++; str2++; }
    return (uint8_t) *str1 - (uint8_t) *str2;
}

size_t strsplit(char* str, const char* delimiters, char** tokens, size_t max_tokens) {
    size_t token_i = 0;

    while (*str && strchr(delimiters, *str) != NULL) *str++ = 0; // skip leading delimiters + set to \0

    while (*str && token_i < max_tokens) {
        tokens[token_i++] = str;

        while (*str && strchr(delimiters, *str) == NULL) str++; // skip to next delimiter

        while (*str && strchr(delimiters, *str) != NULL) *str++ = 0; // skip delimiters + set to \0
    }

    return token_i;
}