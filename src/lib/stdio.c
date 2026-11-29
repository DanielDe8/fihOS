#include "stdio.h"

#include <stdarg.h>
#include "lib/types.h"
#include "lib/stdlib.h"
#include "lib/string.h"
#include "kernel/console.h"

void puts(char *str) {
    console_puts(str);
}

// %s = string, %d = signed decimal, %u = unsigned decimal, %x = (unsiged) hex
void printf(char *str, ...) {
    va_list args;
    va_start(args, str);

    char result[FORMAT_BUFFER_SIZE];
    uint8_t result_i = 0;

    while (*str && result_i < FORMAT_BUFFER_SIZE-1) {
        if (*str != '%') {
            result[result_i++] = *str++;
        } else {
            switch (*++str) { // increment bc of the %
                case 's':
                    const char* str_arg = va_arg(args, const char*);

                    result[result_i] = 0; // null-terminate for strcat
                    strcat(result, str_arg);

                    result_i += strlen(str_arg);
                    str++;
                    break;
                case 'd':
                    uint32_t int_arg = va_arg(args, uint32_t);
                    char itoa_res[ITOA_BUFFER_SIZE];
                    itoa(int_arg, itoa_res);

                    result[result_i] = 0; // null-terminate for strcat
                    strcat(result, itoa_res);

                    result_i += strlen(itoa_res);
                    str++;
                    break;
                case 'u':
                    uint32_t uint_arg = va_arg(args, uint32_t);
                    char utoa_res[ITOA_BUFFER_SIZE];
                    utoa(uint_arg, utoa_res);

                    result[result_i] = 0; // null-terminate for strcat
                    strcat(result, utoa_res);

                    result_i += strlen(utoa_res);
                    str++;
                    break;
                case 'x':
                    uint32_t hex_arg = va_arg(args, uint32_t);
                    char utohex_res[ITOA_BUFFER_SIZE];
                    utohex(hex_arg, utohex_res);

                    result[result_i] = 0; // null-terminate for strcat
                    strcat(result, utohex_res);

                    result_i += strlen(utohex_res);
                    str++;
                    break;
                default:
                    result[result_i++] = '%';
                    result[result_i++] = *str++;
            } 
        }
    }

    va_end(args);
    result[result_i] = 0;
    puts(result);
}