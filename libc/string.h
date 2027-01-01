#pragma once

#include <types.h>

size_t strlen(const char* str);
void strcat(char* dest, const char* src);
void strncat(char* dest, const char* src, size_t n);
const char* strchr(const char* str, char ch);
const char* strnchr(const char* str, char ch, size_t n);
void strrev(char* str);
int strcmp(const char* str1, const char* str2);
int strncmp(const char* str1, const char* str2, size_t n);
char* strcpy(char* dest, const char* src);
char* strncpy(char* dest, const char* src, size_t n);
char* strupr(char* str);
size_t strsplit(char* str, const char* delimiters, char** tokens, size_t max_tokens);
void strinsert(char* str, size_t at, char ch, size_t max_len);
void strremove(char* str, size_t at);
void strtrimend(char* str, char ch);
void* memcpy(void* dest, const void* src, size_t n);
void* memmove(void* dest, const void* src, size_t n);
void* memset(void* dest, uint8_t val, size_t n);
int memcmp(void* p1, void* p2, size_t n);