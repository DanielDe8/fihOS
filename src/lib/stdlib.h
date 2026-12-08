#pragma once

#include "lib/types.h"

#define STDLIB_ITOA_BUFSIZE 16

void itoa(int32_t n, char* out);
void utoa(uint32_t n, char* out);
void utohex(uint32_t n, char* out);