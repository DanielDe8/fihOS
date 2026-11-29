#pragma once

#include "lib/types.h"

#define ITOA_BUFFER_SIZE 16

void itoa(int32_t n, char* out);
void utoa(uint32_t n, char* out);
void utohex(uint32_t n, char* out);