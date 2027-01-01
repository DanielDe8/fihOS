#pragma once

#include <types.h>

#define MIN(x, y) ((x) < (y) ? (x) : (y))
#define MAX(x, y) ((x) > (y) ? (x) : (y))

#define STDLIB_ITOA_BUFSIZE 16

void itoa(int32_t n, char* out);
void utoa(uint32_t n, char* out);
void utohex(uint32_t n, char* out);