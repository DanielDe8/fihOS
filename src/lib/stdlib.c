#include "stdlib.h"

#include "lib/types.h"
#include "lib/string.h"

void itoa(int32_t n, char* out) {
    int8_t sign = 1;

    if (n < 0) {
        sign = -1;
        n = -n; // -> positive n
    }
    utoa(n, out);

    if (sign < 0) { // ugly solution
        strrev(out);
        uint8_t out_len = strlen(out);
        out[out_len] = '-';
        out[out_len + 1] = 0;
        strrev(out);
    }
}

void utoa(uint32_t n, char* out) {
    uint8_t out_i = 0;

    do {
        out[out_i++] = '0' + n % 10;
        n /= 10;
    } while (n > 0);

    out[out_i] = 0;
    strrev(out);
}

void utohex(uint32_t n, char* out) {
    uint8_t out_i = 0;

    do {
        out[out_i++] = "0123456789abcdef"[n & 0xf];
        n >>= 4;
    } while (n > 0);

    out[out_i] = 0;
    strrev(out);
}