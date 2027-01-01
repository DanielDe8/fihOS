#include "string.h"

#include <types.h>

size_t strlen(const char* str) {
    size_t len = 0;
    while (*str++) len++;

    return len;
}

void strcat(char* dest, const char* src) {
    dest += strlen(dest); // go to the end of the string
    while (*src) *dest++ = *src++;
    
    *dest = 0;
}

void strncat(char* dest, const char* src, size_t n) {
    dest += strlen(dest); // go to the end of the string
    while (n-- > 0 && *src) *dest++ = *src++;
    
    *dest = 0;
}

const char* strchr(const char* str, char ch) {
    do { 
        if (*str == ch) return str;
    } while (*str++);

    return NULL;
}

const char* strnchr(const char* str, char ch, size_t n) {
    if (n == 0) return NULL;

    n--; // bc its a do-while
    do { 
        if (*str == ch) return str;
    } while (n-- > 0 && *str++);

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

int strcmp(const char* str1, const char* str2) {
    while (*str1 && (*str1 == *str2)) { str1++; str2++; }
    return (uint8_t) *str1 - (uint8_t) *str2;
}

int strncmp(const char* str1, const char* str2, size_t n) {
    while (n > 0 && *str1 && (*str1 == *str2)) { str1++; str2++; n--; }
    return n == 0 ? 0 : (uint8_t) *str1 - (uint8_t) *str2; // n == 0 (checked n chars) -> return 0
}

char* strcpy(char* dest, const char* src) {
    char* ret = dest;
    while (*src) *dest++ = *src++;
    return ret;
}

char* strncpy(char* dest, const char* src, size_t n) {
    char* ret = dest;
    while (n-- > 0 && *src) *dest++ = *src++;
    return ret;
}

char* strupr(char* str) {
    char* ret = str;
    while (*str) {
        if (*str >= 'a' && *str <= 'z') {
            *str += 'A' - 'a';
        }
        str++;
    }
    return ret;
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

void strinsert(char* str, size_t at, char ch, size_t max_len) {
    size_t len = strlen(str);
    if (at > len || max_len == 0 || len >= max_len - 1) return; // can append at last index

    for (size_t i = len; i > at; i--) {
        str[i] = str[i - 1]; // a b c d e 0
    }

    str[at] = ch;
    str[len + 1] = 0;
}

void strremove(char* str, size_t at) {
    size_t len = strlen(str);
    if (at >= len) return; // cant remove last index

    for (size_t i = at; i < len; i++) {
        str[i] = str[i + 1];
    }
}

void strtrimend(char* str, char ch) {
    size_t len = strlen(str);

    for (uint8_t i = len; i > 0; i--) {
        if (str[i] != ch && i != len) { 
            str[i + 1] = 0; // null-terminate to cut trailing chars
            break;
        }
    }
}

void* memcpy(void* dest, const void* src, size_t n) {
    uint8_t* d = (uint8_t*) dest;
    const uint8_t* s = (const uint8_t*) src;

    while (n--) *d++ = *s++;

    return dest;
}

void* memmove(void* dest, const void* src, size_t n) {
    uint8_t* d = (uint8_t*) dest;
    const uint8_t* s = (const uint8_t*) src;

    if (d == s || n == 0) return dest;

    if (s > d) { // source in front of destination = copy forward
        while (n--) *d++ = *s++;
    } else {
        d += n - 1; // if n = 1 (copy one byte) d += 0
        s += n - 1; // same for s

        while (n--) *d-- = *s--;
    }

    return dest;
}

void* memset(void *dest, uint8_t val, size_t n) {
    uint8_t* d = (uint8_t*) dest;
    while (n--) *d++ = val;

    return dest;
}

int memcmp(void* p1, void* p2, size_t n) {
    uint8_t* b1 = (uint8_t*) p1;
    uint8_t* b2 = (uint8_t*) p2;

    while (n > 0 && (*b1 == *b2)) { b1++; b2++; n--; }
    if (n == 0) return 0;

    return *b1 - *b2;
}