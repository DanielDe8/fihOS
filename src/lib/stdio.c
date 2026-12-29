#include "stdio.h"

#include <stdarg.h>
#include "lib/types.h"
#include "lib/stdlib.h"
#include "lib/string.h"
#include "kernel/console.h"

void putch(char ch) {
    console_putch(ch);
}

void puts(const char *str) {
    console_puts(str);
}

// %s = string, %c = char, %d = signed decimal, %u = unsigned decimal, %x = (unsiged) hex
void printf(const char *str, ...) {
    va_list args;
    va_start(args, str);

    char result[STDIO_FMT_BUFSIZE];
    size_t result_i = 0;

    while (*str && result_i < STDIO_FMT_BUFSIZE - 1) {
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
                case 'c':
                    char chr_arg = (char) va_arg(args, uint32_t);

                    result[result_i++] = chr_arg;
                    str++;
                    break;
                case 'd':
                case 'u':
                case 'x':
                    uint32_t num_arg = va_arg(args, uint32_t);
                    char convert_res[STDIO_FMT_BUFSIZE];
                    if (*str == 'd') {
                        itoa((int32_t) num_arg, convert_res);
                    } else if (*str == 'u') {
                        utoa(num_arg, convert_res);
                    } else {
                        utohex(num_arg, convert_res);
                    }

                    result[result_i] = 0; // null-terminate for strcat
                    strcat(result, convert_res);

                    result_i += strlen(convert_res);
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